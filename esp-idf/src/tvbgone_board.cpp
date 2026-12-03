/**
 * tvbgone_board.cpp — TV-B-Gone kit V2 r2 board bring-up.
 *
 * Pins only: the IR LED driver held off, the receiver and buttons as inputs.
 * What the device does with them belongs to the straddle that drives them.
 */
#include "tvbgone_board.h"

#include "driver/gpio.h"
#include "storage.h"

void TvbGoneBoard::onStart() {
    /* IR LED driver: off level latched before the output driver is enabled, so
     * the pad goes straight from wherever detect_hw() left it to off. No pull:
     * the pin is driven. */
    gpio_set_level((gpio_num_t)CONFIG_TVBGONE_IR_LED_GPIO, TVBGONE_IR_LED_OFF);
    gpio_config_t led = {};
    led.pin_bit_mask = 1ULL << CONFIG_TVBGONE_IR_LED_GPIO;
    led.mode         = GPIO_MODE_OUTPUT;
    led.pull_up_en   = GPIO_PULLUP_DISABLE;
    led.pull_down_en = GPIO_PULLDOWN_DISABLE;
    led.intr_type    = GPIO_INTR_DISABLE;
    gpio_config(&led);
    gpio_set_level((gpio_num_t)CONFIG_TVBGONE_IR_LED_GPIO, TVBGONE_IR_LED_OFF);

    /* IR receiver: input, no pull — the TSOP38238 has its own pull-up. */
    gpio_config_t rx = {};
    rx.pin_bit_mask = 1ULL << CONFIG_TVBGONE_IR_RX_GPIO;
    rx.mode         = GPIO_MODE_INPUT;
    rx.pull_up_en   = GPIO_PULLUP_DISABLE;
    rx.pull_down_en = GPIO_PULLDOWN_DISABLE;
    rx.intr_type    = GPIO_INTR_DISABLE;
    gpio_config(&rx);

    /* Buttons: to ground, no external resistor, so the internal pull-up. */
    gpio_config_t btn = {};
    btn.pin_bit_mask = (1ULL << CONFIG_TVBGONE_BUTTON_S1_GPIO) |
                       (1ULL << CONFIG_TVBGONE_BUTTON_S2_GPIO);
    btn.mode         = GPIO_MODE_INPUT;
    btn.pull_up_en   = GPIO_PULLUP_ENABLE;
    btn.pull_down_en = GPIO_PULLDOWN_DISABLE;
    btn.intr_type    = GPIO_INTR_DISABLE;
    gpio_config(&btn);
}

/* The board says what it is, once storage exists to say it into: every surface
 * that names the hardware reads sys.board. */
void TvbGoneBoard::onInit() {
    storageSet("sys.board", BOARD_NAME);
}
