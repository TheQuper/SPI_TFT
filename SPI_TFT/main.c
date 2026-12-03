#include <atmel_start.h>
#include <hal_delay.h>
#include "SW_Components/ILI9341/GFX_Library_SPI/GFX_Library_SPI.h"
#include "SW_Components/ILI9341/ILI9341_SPI.h"
#include "SW_Components/TaskSheduler/TaskScheduler.h"
#include "SW_Components/XPT2046/XPT2046_Touchscreen.h"
/*
Odczyt danych z wyœwietlacza ILI po miso

Po ILI9341_Init() mo¿esz wywo³aæ:

- ILI9341_ReadDisplayId(id) — 3 bajty identyfikatora;
- ILI9341_ReadDisplayStatus(status) — 4 bajty statusu;
- ILI9341_ReadPowerMode(&mode);
- ILI9341_ReadMadctl(&value);
- ILI9341_ReadPixelFormat(&value);
- albo ogólne ILI9341_ReadRegister(command, data, length).

Odczyt uwzglêdnia pusty bajt przed danymi; dla komendy ID kontroler zwraca najpierw ten bajt, a potem trzy bajty identyfikatora. Karta katalogowa ILI9341 (https://cdn-shop.adafruit.com/datasheets/ILI9341.pdf)

Funkcje s¹ w ILI9341_SPI.c (SPI_TFT/SW_Components/ILI9341/ILI9341_SPI.c) i zadeklarowane w ILI9341_SPI.h (SPI_TFT/SW_Components/ILI9341/ILI9341_SPI.h).
*/

static struct timer_task SysTick_TIMER_callback_1;
static XPT2046_Touchscreen touch;
static volatile uint16_t x_touch, y_touch;
static volatile bool touch_print_pending;
static volatile bool touch_irq_wait_release;

static void button_on_PA03_pressed(void)
{
	/* Ignore further PENIRQ edges until the panel is released. */
	(void)ext_irq_disable(XPT2046_IRQ);
	touch_irq_wait_release = true;
	XPT2046_Point point;
	if (XPT2046_Touchscreen_ReadPoint(&touch, &point)) {
		x_touch = (uint16_t)(((uint32_t)point.x * 239u) / 4095u);
		y_touch = (uint16_t)(((uint32_t)point.y * 319u) / 4095u);
		touch_print_pending = true;
	}
}

int main(void)
{
	//unsigned int counter = 0u;

	atmel_start_init();
	if (!XPT2046_Touchscreen_Init(&touch, &SPI_1, XPT2046_CS, XPT2046_IRQ)) {
		while (1) { }
	}
	XPT2046_Touchscreen_SetRotation(&touch, 1u);
	
	SysTick_TIMER_callback_1.interval = 1;
	SysTick_TIMER_callback_1.cb       = TaskScheduler_Tick;
	SysTick_TIMER_callback_1.mode     = TIMER_TASK_REPEAT;
	timer_add_task(&TIMER_0, &SysTick_TIMER_callback_1);	
	timer_start(&TIMER_0);

	ext_irq_register(XPT2046_IRQ, button_on_PA03_pressed);
	
	ILI9341_Init();
	delay_ms(500u);
	fillScreen(0x0000);

	drawPixel(0, 0, 0xFFFF);     /* White pixel at top-left */
	drawPixel(239, 319, 0xF800); /* Red pixel at bottom-right */

	display_setTextSize(1);
	display_setTextColor(0xFFFF, 0x0000);
	display_setCursor(10, 10);
	display_printf("Hello, world!\r\n");
	display_printf("%4.2f\r\n", 3.141592);
	delay_ms(500u);
	while (1) {
		//display_setCursor(10, 34);
		//display_printf("Counter: %04lu", (unsigned long)counter);
		//counter = (counter + 1u) % 10000u;
		//delay_ms(1000u);
		TaskScheduler_Run();

        if (touch_irq_wait_release && gpio_get_pin_level(XPT2046_IRQ)) {
            touch_irq_wait_release = false;
            (void)ext_irq_enable(XPT2046_IRQ);
        }

        if (touch_print_pending) {
            uint16_t x = x_touch;
            uint16_t y = y_touch;
            touch_print_pending = false;
            display_setCursor(10, 55);
            display_printf("pos: %04lu %04lu", (uint32_t)x, (uint32_t)y);
        }

    }
}
