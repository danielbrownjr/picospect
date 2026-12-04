#ifndef BOARD_PICOSPECTRE_CONFIG_H
#define BOARD_PICOSPECTRE_CONFIG_H
#ifndef PICOSPECTRE_GEEK
#error Picospectre requires its dedicated RP2040-GEEK SDK board
#endif
#define PROBE_IO_RAW
#define PROBE_CDC_UART
#define PROBE_SM 0
#define PROBE_PIN_OFFSET 2
#define PROBE_PIN_SWCLK 2
#define PROBE_PIN_SWDIO 3
#define PROBE_UART_TX 4
#define PROBE_UART_RX 5
#define PROBE_UART_INTERFACE uart1
#define PROBE_UART_BAUDRATE 115200
#define PROBE_PRODUCT_STRING "Picospectre (CMSIS-DAP)"
/* No GPIO for target reset or activity LEDs.
 * Keep the LCD, SD and expansion pins outside transport ownership.
 */
#if defined(PICO_SMPS_MODE_PIN) || defined(PICO_DEFAULT_LED_PIN)
#error Conflicting SDK board ownership
#endif
#if defined(PROBE_PIN_RESET) || defined(PROBE_USB_CONNECTED_LED)
#error Unexpected reset or activity LED assignment
#endif
#endif
