add_executable(pico2_epd_demo
	main.c
	epd5in65f.c
	epd5in65f.h
	hal_pico.c
)

target_include_directories(pico2_epd_demo PRIVATE ${CMAKE_CURRENT_LIST_DIR})

target_compile_definitions(pico2_epd_demo PRIVATE
	# Default GPIO assignments (can be overridden at compile-time)
	EPD_PIN_DC=8
	EPD_PIN_RST=9
	EPD_PIN_CS=13
	EPD_PIN_BUSY=12
	EPD_SPI_PORT=1
)

target_link_libraries(pico2_epd_demo
	pico_stdlib
	hardware_spi
	hardware_gpio
	hardware_sync
)

pico_enable_stdio_usb(pico2_epd_demo 1)
pico_enable_stdio_uart(pico2_epd_demo 0)

pico_add_extra_outputs(pico2_epd_demo)


