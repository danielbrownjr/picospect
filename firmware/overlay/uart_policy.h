#ifndef PICOSPECTRE_UART_POLICY_H
#define PICOSPECTRE_UART_POLICY_H
#include <stdbool.h>
#include <stdint.h>
#define PS_UART_MIN_BAUD 1200u
#define PS_UART_MAX_BAUD 115200u
#define PS_UART_BUDGET 32u
typedef struct {
    uint32_t baud;
    uint8_t stop, parity, bits;
} ps_uart_format;
static inline bool ps_uart_valid(ps_uart_format f) {
    return f.baud >= PS_UART_MIN_BAUD && f.baud <= PS_UART_MAX_BAUD &&
           f.baud != 9728u && (f.stop == 0 || f.stop == 2) &&
           f.parity <= 2 && f.bits >= 5 && f.bits <= 8;
}
static inline bool ps_uart_may_drive(bool mounted, bool suspended,
                                      bool dtr, bool valid) {
    return mounted && !suspended && dtr && valid;
}
static inline uint32_t ps_uart_saturate(uint32_t n) {
    return n == UINT32_MAX ? n : n + 1u;
}
#endif
