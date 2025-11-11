#include <stdio.h>
#include "pico/stdlib.h"
#include "epd5in65f.h"

// From hal_pico.c
void epd_hal_init_default_pins(void);

static void draw_color_bars(epd_frame_t* fb) {
	// 7 vertical bars across 600 px -> each roughly 85 or 86 px
	const epd_color_t colors[7] = {
		EPD_COL_WHITE, EPD_COL_BLACK, EPD_COL_GREEN, EPD_COL_BLUE,
		EPD_COL_RED, EPD_COL_YELLOW, EPD_COL_ORANGE
	};
	int bar_width = EPD_WIDTH / 7;
	int remainder = EPD_WIDTH - bar_width * 7; // distribute leftover pixels on first bars

	for (int i = 0, x = 0; i < 7; ++i) {
		int w = bar_width + (i < remainder ? 1 : 0);
		for (int yy = 0; yy < EPD_HEIGHT; ++yy) {
			for (int xx = 0; xx < w; ++xx) {
				epd_set_pixel(fb, (uint16_t)(x + xx), (uint16_t)yy, colors[i]);
			}
		}
		x += w;
	}
}

int main() {
	epd_hal_init_default_pins();

	// Configure BUSY polarity here:
	// If your module's BUSY pin is LOW while busy (common), set busy_true_is_busy=false.
	// If it's HIGH while busy, set busy_true_is_busy=true.
	epd_runtime_cfg_t cfg = {
		.busy_true_is_busy = true
	};
	epd_set_runtime(&cfg);

	epd_init();

	epd_frame_t fb;
	epd_clear_fb(&fb, EPD_COL_WHITE);
	draw_color_bars(&fb);

	epd_draw_frame(&fb);

	// Power down to save energy. Comment out if you want to keep it on.
	epd_sleep();

	while (true) {
		sleep_ms(1000);
	}
}


