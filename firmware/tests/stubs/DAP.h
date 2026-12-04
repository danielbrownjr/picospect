#ifndef PS_HOST_DAP_H
#define PS_HOST_DAP_H
#include <stdint.h>
#define ID_DAP_Invalid 0xffu
#define ID_DAP_ResetTarget 0x0au
#define DAP_ERROR 0xffu
void DAP_Setup(void);
uint32_t DAP_ExecuteCommand(const uint8_t *, uint8_t *);
#endif
