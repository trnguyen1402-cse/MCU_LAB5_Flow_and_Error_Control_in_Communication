#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"

// ==========================================
// CẤU HÌNH BUFFER VÀ MÃ LỆNH
// ==========================================
#define MAX_BUFFER_SIZE     30

#define CMD_NONE            0   // khong co lenh
#define CMD_RST             1
#define CMD_OK              2

// ==========================================
// TRẠNG THÁI CHO FSM COMMAND PARSER
// ==========================================
#define CMD_WAIT_START      0   // cho ky tu !
#define CMD_READING         1   // dang thu thap du lieu cho den #

// ==========================================
// TRẠNG THÁI CHO FSM UART COMMUNICATION
// ==========================================
#define COMM_WAIT_RST       0   // cho yeu cau !RST#
#define COMM_WAIT_OK        1   // da gui ADC, dang cho !OK#

// ==========================================
// CÁC BIẾN TOÀN CỤC (EXTERN)
// ==========================================
extern uint8_t temp;
extern uint8_t buffer[MAX_BUFFER_SIZE];
extern uint8_t index_buffer;   // con tro write cua buffer[], +1 sau moi byte nhan, ve 0 khi cham max_size
extern uint8_t buffer_flag;    // bao cho main() biet vua co data duoc ghi vao buffer

extern uint8_t command_flag;   // co bao da boc tach thanh cong mot lenh hop le
extern uint8_t command_data;   // luu loai lenh vua nhan (CMD_RST, CMD_OK, CMD_NONE)

extern uint32_t ADC_value;     // 12 bit

#endif /* INC_GLOBAL_H_ */
