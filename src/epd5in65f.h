#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#define EPD_WIDTH    600
#define EPD_HEIGHT   448
#define EPD_PIXELS   (EPD_WIDTH * EPD_HEIGHT)
#define EPD_BUF_SIZE (EPD_PIXELS / 2) // 4bpp, 2 pixels per byte

typedef enum {
	EPD_COL_WHITE  = 0x0,
	EPD_COL_BLACK  = 0x1,
	EPD_COL_GREEN  = 0x2,
	EPD_COL_BLUE   = 0x3,
	EPD_COL_RED    = 0x4,
	EPD_COL_YELLOW = 0x5,
	EPD_COL_ORANGE = 0x6,
} epd_color_t;

typedef struct {
	uint8_t data[EPD_BUF_SIZE];
} epd_frame_t;

typedef struct {
	// If true, busy==true means the panel is busy.
	// If false, busy==true means the panel is idle. Use this to flip polarity easily.
	bool busy_true_is_busy;
} epd_runtime_cfg_t;

// Platform HAL hooks (implemented by hal_pico.c for RP2350/RP2040)
void epd_hal_delay_ms(uint32_t ms);
void epd_hal_spi_write(const uint8_t* data, size_t len);
void epd_hal_dc_command(void);
void epd_hal_dc_data(void);
void epd_hal_cs_low(void);
void epd_hal_cs_high(void);
void epd_hal_reset_low(void);
void epd_hal_reset_high(void);
bool epd_hal_busy_raw_level(void); // raw logic level at BUSY pin

// Driver API
void epd_set_runtime(const epd_runtime_cfg_t* cfg);
void epd_init(void);
void epd_power_on(void);
void epd_power_off(void);
void epd_sleep(void);
void epd_clear_fb(epd_frame_t* fb, epd_color_t color);
void epd_set_pixel(epd_frame_t* fb, uint16_t x, uint16_t y, epd_color_t color);
void epd_draw_frame(const epd_frame_t* fb);


