#include "epd5in65f.h"

static epd_runtime_cfg_t s_runtime = {
	.busy_true_is_busy = true
};

static void epd_wait_idle(void) {
	for (;;) {
		bool raw = epd_hal_busy_raw_level();
		bool is_busy = s_runtime.busy_true_is_busy ? raw : !raw;
		if (!is_busy) break;
		epd_hal_delay_ms(10);
	}
}

static void epd_cmd(uint8_t cmd) {
	epd_hal_cs_low();
	epd_hal_dc_command();
	epd_hal_spi_write(&cmd, 1);
	epd_hal_cs_high();
}

static void epd_data(const uint8_t* data, size_t len) {
	if (!len) return;
	epd_hal_cs_low();
	epd_hal_dc_data();
	epd_hal_spi_write(data, len);
	epd_hal_cs_high();
}

void epd_set_runtime(const epd_runtime_cfg_t* cfg) {
	if (cfg) s_runtime = *cfg;
}

void epd_init(void) {
	// Hardware reset
	epd_hal_reset_low();
	epd_hal_delay_ms(10);
	epd_hal_reset_high();
	epd_hal_delay_ms(10);

	// Booster soft start (typical)
	epd_cmd(0x06);
	const uint8_t booster[] = {0x17, 0x17, 0x17};
	epd_data(booster, sizeof(booster));

	// Power on
	epd_cmd(0x04);
	epd_wait_idle();

	// Panel setting (commonly used defaults for 5.65" F)
	epd_cmd(0x00);
	const uint8_t panel[] = {0xEF, 0x08};
	epd_data(panel, sizeof(panel));

	// Resolution 600x448
	epd_cmd(0x61);
	const uint8_t res[] = {0x02, 0x58, 0x01, 0xC0};
	epd_data(res, sizeof(res));

	// VCOM and data interval
	epd_cmd(0x50);
	const uint8_t vcom[] = {0x11, 0x07};
	epd_data(vcom, sizeof(vcom));
}

void epd_power_on(void) {
	epd_cmd(0x04);
	epd_wait_idle();
}

void epd_power_off(void) {
	epd_cmd(0x02);
	epd_wait_idle();
}

void epd_sleep(void) {
	epd_power_off();
	epd_cmd(0x07);
	const uint8_t key = 0xA5;
	epd_data(&key, 1);
	epd_hal_delay_ms(1);
}

void epd_clear_fb(epd_frame_t* fb, epd_color_t color) {
	uint8_t nib = (uint8_t)(color & 0x0F);
	uint8_t byte = (uint8_t)((nib << 4) | nib);
	for (size_t i = 0; i < EPD_BUF_SIZE; ++i) {
		fb->data[i] = byte;
	}
}

void epd_set_pixel(epd_frame_t* fb, uint16_t x, uint16_t y, epd_color_t color) {
	if (x >= EPD_WIDTH || y >= EPD_HEIGHT) return;
	size_t idx = (size_t)y * EPD_WIDTH + x;
	size_t byte_index = idx >> 1;
	bool high_nibble = ((idx & 1) == 0);
	uint8_t v = fb->data[byte_index];
	if (high_nibble) {
		v = (uint8_t)((color << 4) | (v & 0x0F));
	} else {
		v = (uint8_t)((v & 0xF0) | (color & 0x0F));
	}
	fb->data[byte_index] = v;
}

void epd_draw_frame(const epd_frame_t* fb) {
	// Data start transmission
	epd_cmd(0x10);
	epd_data(fb->data, EPD_BUF_SIZE);

	// Refresh
	epd_cmd(0x12);
	epd_wait_idle();
}


