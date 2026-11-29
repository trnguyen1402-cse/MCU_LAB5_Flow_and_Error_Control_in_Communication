#include "command_parser.h"
#include <string.h>

static uint8_t cmd_state = CMD_WAIT_START;   // state hien tai cua  bo parser
static char cmd_buf[MAX_BUFFER_SIZE];        // chuỗi tạm dùng để gom các ký tự nằm giữa ! và #
static uint8_t cmd_idx = 0;                  // vị trí ký tự tiếp theo sẽ ghi vào cmd_buf
static uint8_t read_index = 0;               // Con trỏ đọc (read index) trên mảng buffer[]

void command_parser_fsm(void) {
    while (read_index != index_buffer) {
        uint8_t c = buffer[read_index++];    // lay tung ky tu ra
        if (read_index >= MAX_BUFFER_SIZE) {
            read_index = 0;
        }

        switch (cmd_state) {
            case CMD_WAIT_START:
                if (c == '!') {
                    cmd_state = CMD_READING;
                    cmd_idx = 0;
                    memset(cmd_buf, 0, sizeof(cmd_buf));
                }
                break;

            case CMD_READING:
                if (c == '#') {
                    cmd_buf[cmd_idx] = '\0';
                    if (strcmp(cmd_buf, "RST") == 0) {
                        command_data = CMD_RST;
                        command_flag = 1;
                    } else if (strcmp(cmd_buf, "OK") == 0) {
                        command_data = CMD_OK;
                        command_flag = 1;
                    }
                    cmd_state = CMD_WAIT_START;
                } else if (c == '!') {
                    // Nếu nhận lại '!' giữa chừng, reset và bắt đầu lệnh mới
                    cmd_idx = 0;
                    memset(cmd_buf, 0, sizeof(cmd_buf));
                } else {
                    if (cmd_idx < MAX_BUFFER_SIZE - 1) {
                        cmd_buf[cmd_idx++] = (char)c;
                    } else {
                        // Vượt quá độ dài cho phép, hủy bỏ lệnh
                        cmd_state = CMD_WAIT_START;
                    }
                }
                break;

            default:
                cmd_state = CMD_WAIT_START;
                break;
        }
    }
}
