#include "global.h"

// Biến nhận từng byte từ UART ngắt
uint8_t temp = 0;

// Bộ đệm vòng (ring buffer) lưu dữ liệu nhận
uint8_t buffer[MAX_BUFFER_SIZE] = {0};
uint8_t index_buffer = 0;
uint8_t buffer_flag = 0;

// Cờ và mã lệnh sau khi command_parser_fsm bóc tách
uint8_t command_flag = 0;
uint8_t command_data = CMD_NONE;

// Giá trị ADC đọc từ PA0
uint32_t ADC_value = 0;
