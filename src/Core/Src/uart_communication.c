#include "uart_communication.h"
#include <stdio.h>
#include <string.h>

// Hai struct điều khiển phần cứng ADC1 và USART2
extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

static uint8_t comm_state = COMM_WAIT_RST;  // Trạng thái giao tiếp hiện tại (COMM_WAIT_RST, COMM_WAIT_OK)
static uint32_t timeout_timer = 0;          // Lưu mốc thời gian tại lần gửi gói !ADC=...# gần nhất để tính khoảng chờ 3000ms
static char tx_msg[32];                     // Mảng ký tự lưu chuỗi gói tin đã đóng gói

void uart_communication_fsm(void) {
    switch (comm_state) {
        case COMM_WAIT_RST:
            if (command_flag == 1 && command_data == CMD_RST) {
                command_flag = 0; // Đã xử lý lệnh

                // Đọc giá trị ADC
                ADC_value = HAL_ADC_GetValue(&hadc1);

                // Đóng gói gói tin theo định dạng: !ADC=xxxx#\r\n
                snprintf(tx_msg, sizeof(tx_msg), "!ADC=%lu#\r\n", (unsigned long)ADC_value);

                // Gửi phản hồi đến Virtual Terminal
                HAL_UART_Transmit(&huart2, (uint8_t *)tx_msg, strlen(tx_msg), 1000);

                // Khởi động bộ đếm timeout 3 giây
                timeout_timer = HAL_GetTick();

                // Chuyển sang trạng thái chờ xác nhận (!OK#)
                comm_state = COMM_WAIT_OK;
            }
            break;

        case COMM_WAIT_OK:
            // TH1: Nhận được xác nhận !OK# -> Hoàn thành phiên truyền thành công
            if (command_flag == 1 && command_data == CMD_OK) {
                command_flag = 0;
                comm_state = COMM_WAIT_RST; // Về trạng thái chờ RST tiếp theo
            }
            // TH2: Terminal gửi tiếp !RST# -> Cập nhật giá trị ADC mới và gửi lại
            else if (command_flag == 1 && command_data == CMD_RST) {
                command_flag = 0;
                ADC_value = HAL_ADC_GetValue(&hadc1);
                snprintf(tx_msg, sizeof(tx_msg), "!ADC=%lu#\r\n", (unsigned long)ADC_value);
                HAL_UART_Transmit(&huart2, (uint8_t *)tx_msg, strlen(tx_msg), 1000);
                timeout_timer = HAL_GetTick();
            }
            // TH3: Quá 3 giây (3000ms) mà chưa nhận được !OK# -> Gửi lại dữ liệu cũ
            else if (HAL_GetTick() - timeout_timer >= 3000) {
                HAL_UART_Transmit(&huart2, (uint8_t *)tx_msg, strlen(tx_msg), 1000); // gui lai du lieu cu
                timeout_timer = HAL_GetTick(); // Bắt đầu chu kỳ 3s tiếp theo
            }
            break;

        default:
            comm_state = COMM_WAIT_RST;
            break;
    }
}
