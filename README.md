# Pico 2 (RP2350/RP2040) + Waveshare 5.65\" e‑Paper (F) Demo

Minimal C project using the Raspberry Pi Pico SDK to drive the Waveshare 5.65\" ACeP 7‑color e‑Paper (F), resolution 600×448, via SPI. The demo renders 7 vertical color bars (white, black, green, blue, red, yellow, orange).

I first saw CNLorh use this panel or something quite similar years back, sadly it appears it's discontinued but I bought one at the time. If I get this working in a way that's nice to use I'll see about adding support for other similar panels.

## Hardware

- Host: Raspberry Pi Pico 2 (RP2350) or Pico (RP2040)
- Display: Waveshare 5.65\" e‑Paper (F)
- Logic level: 3.3V
- SPI mode: 0, MSB first, ~10 MHz is safe

Default pin mapping (can be overridden by compile definitions):

- DC: GPIO 8
- RST: GPIO 9
- CS: GPIO 13
- BUSY: GPIO 12
- SPI: `spi1` with SCK=GPIO 10, MOSI=GPIO 11 (MISO unused)

## Build

Prereqs:
- Pico SDK checked out and `PICO_SDK_PATH` exported
- CMake and a compiler toolchain (e.g., arm-none-eabi-gcc via pico setup)

Build:

```bash
mkdir -p build
cd build
cmake .. -DPICO_BOARD=pico2
make -j
```

Flash `pico2_epd_demo.uf2` to the board (BOOTSEL method or your preferred approach).

To target RP2040 Pico:

```bash
cmake .. -DPICO_BOARD=pico
make -j
```

Override pins or SPI port at configure time:

```bash
cmake .. -DPICO_BOARD=pico2 -DEPD_PIN_DC=8 -DEPD_PIN_RST=9 -DEPD_PIN_CS=13 -DEPD_PIN_BUSY=12 -DEPD_SPI_PORT=1
```

## BUSY polarity helper

The driver exposes:

```c
epd_runtime_cfg_t cfg = {
	.busy_true_is_busy = true // set to false if your module is active-low busy
};
epd_set_runtime(&cfg);
```

If your display never leaves “busy” or returns immediately, flip this flag.

## Payload caveats (board revisions)

The initialization payloads in `epd5in65f.c` are known‑good defaults used by Waveshare examples:
- 0x06 Booster soft start: `{0x17,0x17,0x17}`
- 0x00 Panel setting: `{0xEF,0x08}`
- 0x61 Resolution: `{0x02,0x58,0x01,0xC0}` for 600×448
- 0x50 VCOM & data interval: `{0x11,0x07}`

If you see incorrect colors or hangs, try:
- Flipping BUSY polarity as above
- Tweaking 0x50 or 0x00 payloads per your module’s Waveshare example

## Files

- `src/epd5in65f.h/.c`: Driver with 4bpp framebuffer, full refresh
- `src/hal_pico.c`: Pico SDK HAL (SPI/GPIO/delay) and `epd_hal_init_default_pins()`
- `src/main.c`: Demo that draws 7 vertical color bars and refreshes


