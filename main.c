#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "pico/stdlib.h"
#include "bsp/board.h"
#include "tusb.h"

// pin
const uint PIN_UP    = 3;
const uint PIN_DOWN  = 2;
const uint PIN_LEFT  = 5;
const uint PIN_RIGHT = 4;
const uint PIN_A     = 6;
const uint PIN_B     = 7;
const uint PIN_C     = 8;
const uint LED_PIN   = 25;

void setup_gpio() {
    uint pins[] = {PIN_UP, PIN_DOWN, PIN_LEFT, PIN_RIGHT, PIN_A, PIN_B, PIN_C};
    for (int i = 0; i < 7; i++) {
        gpio_init(pins[i]);
        gpio_set_dir(pins[i], GPIO_IN);
        gpio_pull_up(pins[i]);
    }
    
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, 0);
}

int main(void) {
    board_init();
    tusb_init();
    setup_gpio();

    while (1) {
        tud_task();

        if (tud_hid_ready()) {
            uint8_t keycode[6] = {0};
            uint8_t modifier = 0;
            int count = 0;
            bool pressed = false;

            if (!gpio_get(PIN_UP))    { keycode[count++] = HID_KEY_ARROW_UP;    pressed = true; }
            if (!gpio_get(PIN_DOWN))  { keycode[count++] = HID_KEY_ARROW_DOWN;  pressed = true; }
            if (!gpio_get(PIN_LEFT))  { keycode[count++] = HID_KEY_ARROW_LEFT;  pressed = true; }
            if (!gpio_get(PIN_RIGHT)) { keycode[count++] = HID_KEY_ARROW_RIGHT; pressed = true; }
            
            if (!gpio_get(PIN_A))     { keycode[count++] = HID_KEY_X;           pressed = true; }
            if (!gpio_get(PIN_B))     { keycode[count++] = HID_KEY_Z;           pressed = true; }
            
            if (!gpio_get(PIN_C))     { modifier |= KEYBOARD_MODIFIER_LEFTSHIFT; pressed = true; }

            gpio_put(LED_PIN, pressed ? 1 : 0);

            tud_hid_keyboard_report(0, modifier, keycode);
        }
    }
    return 0;
}

// TinyUSB callback

void tud_hid_report_complete_cb(uint8_t instance, uint8_t const* report, uint16_t len) {
    (void) instance;
    (void) report;
    (void) len;
}

uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t* buffer, uint16_t reqlen) {
    (void) instance;
    (void) report_id;
    (void) report_type;
    (void) buffer;
    (void) reqlen;
    return 0;
}

void tud_hid_set_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t const* buffer, uint16_t len) {
    (void) instance;
    (void) report_id;
    (void) report_type;
    (void) buffer;
    (void) len;
}
