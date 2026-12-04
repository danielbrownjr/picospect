#ifndef PICOSPECTRE_GEEK_BOARD_H
#define PICOSPECTRE_GEEK_BOARD_H

/* Assembler-compatible Pico SDK board description.
 * RP2040-GEEK, 4 MiB flash; not the RP2350-GEEK.
 * Sources: Waveshare schematic and vendor examples; see docs/m1-board-port.md.
 */
pico_board_cmake_set(PICO_PLATFORM, rp2040)
pico_board_cmake_set_default(PICO_FLASH_SIZE_BYTES, (4 * 1024 * 1024))
#define PICOSPECTRE_GEEK
#define PICO_FLASH_SIZE_BYTES (4 * 1024 * 1024)
#define PICO_BOOT_STAGE2_CHOOSE_W25Q080 1
#define PICO_FLASH_SPI_CLKDIV 2
#define PICO_XOSC_HZ 12000000

/* UART1 GP4/5 are reserved for the explicit CDC bridge profile.
 * No SDK default UART: TinyUSB board_init must not claim these pads. */
#define PICO_DEFAULT_I2C 0
#define PICO_DEFAULT_I2C_SDA_PIN 28
#define PICO_DEFAULT_I2C_SCL_PIN 29
#define PICO_DEFAULT_SPI 0
#define PICO_DEFAULT_SPI_SCK_PIN 18
#define PICO_DEFAULT_SPI_TX_PIN 19
#define PICO_DEFAULT_SPI_RX_PIN 20
#define PICO_DEFAULT_SPI_CSN_PIN 23

/* No default LED, SMPS mode pin, VBUS sense or target reset pin.
 * GP25 belongs to LCD backlight; GP23 belongs to SD chip select.
 * Keep SDK's conservative default silicon stepping support.
 */
#endif
