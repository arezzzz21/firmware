
#include "core/powerSave.h"
#include <interface.h>

#include "hal/bright/bright.h"
#include "hal/device.h"
#include "hal/inputs/touch.h"

// ==========================================
// TOUCH CONFIGURATION
// XPT2046 - SPI
// ==========================================

static DeviceTouch touchCfg() {
    DeviceTouch cfg;

    // Hasil pengujian touch sebelumnya:
    // koordinat X dan Y sama-sama terbalik pada rotation 0.
    cfg.SwapXY[0] = false;
    cfg.MirrorX[0] = true;
    cfg.MirrorY[0] = true;

    return cfg;
}

// ==========================================
// INITIAL GPIO SETUP
// ==========================================

void _setup_gpio() {

    // SD Card:
    // SCK  = GPIO12
    // MISO = GPIO13
    // MOSI = GPIO11
    // CS   = GPIO4

    bruceConfigPins.SDCARD_bus = {
        (gpio_num_t)12,
        (gpio_num_t)13,
        (gpio_num_t)11,
        (gpio_num_t)4
    };
}

// ==========================================
// BEFORE STORAGE
// ==========================================

void _pre_storage_gpio() {
}

// ==========================================
// AFTER DISPLAY AND STORAGE SETUP
// ==========================================

void _post_setup_gpio() {

    // Initialize XPT2046 using display SPI bus
    if (!hal_touch_init(touchCfg(), 0, true)) {
        Serial.println("XPT2046 touch initialization failed");
    } else {
        Serial.println("XPT2046 touch initialized");
    }

    // Backlight
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
}

// ==========================================
// LATE SETUP
// ==========================================

void _late_setup_gpio() {
}

// ==========================================
// BRIGHTNESS
// ==========================================

void _setBrightness(uint8_t brightval) {
    hal_bright_set(TFT_BL, brightval);
}

// ==========================================
// INPUT HANDLER
// ==========================================

void InputHandler(void) {

    static unsigned long lastTouchRead = 0;

    if (millis() - lastTouchRead >= 200 || LongPress) {

        BruceTouchPoint t;

        if (hal_touch_read(touchCfg(), t)) {
            lastTouchRead = millis();
            hal_touch_apply(t);
        }
    }
}

// ==========================================
// POWER MANAGEMENT
// ==========================================

void powerOff() {
}

void checkReboot() {
}
