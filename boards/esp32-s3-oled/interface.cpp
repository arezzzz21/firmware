#include "core/powerSave.h"
#include <interface.h>
#include "hal/bright/bright.h"
#include "hal/device.h"
#include "hal/inputs/buttons.h"

// ==================== 6 TOMBOL ====================
// Urutan DeviceButtons untuk HAS_6_BUTTONS:
// btn1 = Prev, btn2 = Next, btn3 = Up, btn4 = Down, btn5 = Sel, btn6 = Esc
// Sesuaikan dengan wiring-mu:
// UP=15, DOWN=16, LEFT=38, RIGHT=39, OK=40, BACK=41
static DeviceButtons buttonsCfg() {
    DeviceButtons cfg;
    cfg.btn1 = 38; // Prev  (LEFT)
    cfg.btn2 = 39; // Next  (RIGHT)
    cfg.btn3 = 15; // Up    (UP)
    cfg.btn4 = 16; // Down  (DOWN)
    cfg.btn5 = 40; // Sel   (OK)
    cfg.btn6 = 41; // Esc   (BACK)
    cfg.pullup = true;
    cfg.activeHigh = false;
    return cfg;
}

void _setup_gpio() {
    // I2C untuk OLED 0.91" + MPU6050 (SDA=8, SCL=18)
    bruceConfigPins.i2c_bus = {(gpio_num_t)8, (gpio_num_t)18};
    bruceConfigPins.sys_i2c = {(gpio_num_t)8, (gpio_num_t)18};

    // INMP441 (I2S Mikrofon Philips): {clk(BCLK), data(SD), ws(LRCLK), tipe}
    // Wiring: BCLK=5, SD=7, WS=6
    bruceConfigPins.mic_bus = {(gpio_num_t)5, (gpio_num_t)7, (gpio_num_t)6, MIC_TYPE_I2S_PHILIPS};

    // Buzzer pasif di GPIO 47
    bruceConfigPins.buzzer = 47;

    // Jika memakai MAX98357A (bukan buzzer), uncomment dan sesuaikan pin:
    // bruceConfigPins.speaker_bus = {(gpio_num_t)BCLK, (gpio_num_t)WS, (gpio_num_t)DOUT, GPIO_NUM_NC};

    // Inisialisasi 6 tombol
    hal_buttons_init(buttonsCfg(), 6);

    bruceConfig.startupApp = "webUI";
}

void _pre_storage_gpio() {}

void _post_setup_gpio() {}

void _late_setup_gpio() {}

void _setBrightness(uint8_t brightval) {}

void InputHandler(void) {
    hal_buttons_poll_6(buttonsCfg());
}

void powerOff() {}

void checkReboot() {}
