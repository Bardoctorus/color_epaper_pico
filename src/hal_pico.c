#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"

#ifndef EPD_PIN_DC
#define EPD_PIN_DC 8
#endif
#ifndef EPD_PIN_RST
#define EPD_PIN_RST 9
#endif
#ifndef EPD_PIN_CS
#define EPD_PIN_CS 13
#endif
#ifndef EPD_PIN_BUSY
#define EPD_PIN_BUSY 12
#endif

#ifndef EPD_SPI_PORT
#define EPD_SPI_PORT 1
#endif

static spi_inst_t* epd_spi(void) {
	return (EPD_SPI_PORT == 0) ? spi0 : spi1;
}

static uint DC_PIN = EPD_PIN_DC;
static uint RST_PIN = EPD_PIN_RST;
static uint CS_PIN = EPD_PIN_CS;
static uint BUSY_PIN = EPD_PIN_BUSY;

void epd_hal_delay_ms(uint32_t ms) {
	sleep_ms(ms);
}

void epd_hal_spi_write(const uint8_t* data, size_t len) {
	if (!len) return;
	spi_write_blocking(epd_spi(), data, len);
}

void epd_hal_dc_command(void) {
	gpio_put(DC_PIN, 0);
}

void epd_hal_dc_data(void) {
	gpio_put(DC_PIN, 1);
}

void epd_hal_cs_low(void) {
	gpio_put(CS_PIN, 0);
}

void epd_hal_cs_high(void) {
	gpio_put(CS_PIN, 1);
}

void epd_hal_reset_low(void) {
	gpio_put(RST_PIN, 0);
}

void epd_hal_reset_high(void) {
	gpio_put(RST_PIN, 1);
}

bool epd_hal_busy_raw_level(void) {
	return gpio_get(BUSY_PIN) != 0;
}

// Initialization helper for SPI/GPIO. Call this from main before using the driver.
void epd_hal_init_default_pins(void) {
	stdio_init_all();

	// SPI init (mode 0, MSB first). Safe 10 MHz default.
	spi_init(epd_spi(), 10 * 1000 * 1000);
	gpio_set_function((EPD_SPI_PORT == 0) ? 16 : 10, GPIO_FUNC_SPI); // SCK  (spi0_sclk=18 default, spi1_sclk=10 default)
	gpio_set_function((EPD_SPI_PORT == 0) ? 19 : 11, GPIO_FUNC_SPI); // MOSI (spi0_tx=19, spi1_tx=11)
	// We don't use MISO; leave unassigned.

	// Control pins
	gpio_init(DC_PIN);
	gpio_set_dir(DC_PIN, GPIO_OUT);
	gpio_init(RST_PIN);
	gpio_set_dir(RST_PIN, GPIO_OUT);
	gpio_init(CS_PIN);
	gpio_set_dir(CS_PIN, GPIO_OUT);
	gpio_put(CS_PIN, 1);

	gpio_init(BUSY_PIN);
	gpio_set_dir(BUSY_PIN, GPIO_IN);
}


