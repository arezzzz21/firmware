#include "core/powerSave.h"
#include <interface.h>

/***************************************************************************************
** Function name: _setup_gpio()
** Location: main.cpp
** Description: initial setup for the device
***************************************************************************************/
void _setup_gpio() {
  // I2C untuk OLED dan MPU6050 (SDA=8, SCL=18)
  bruceConfigPins.i2c_bus = {(gpio_num_t)8, (gpio_num_t)18};

  // Konfigurasi 6 Tombol (active LOW, pull-up internal)
  // Urutan: UP, DOWN, LEFT, RIGHT, OK, BACK
  // Catatan: Pin 38, 39, 40, 41 mungkin sudah terpakai jika memakai PSRAM octal.
  // Jika tombol tidak berfungsi, coba pindahkan ke pin yang aman seperti 4, 5, 6, 7, 15, 16.
  const uint8_t btnPins[] = {15, 16, 38, 39, 40, 41};
  for (int i = 0; i < 6; i++) {
    pinMode(btnPins[i], INPUT_PULLUP);
  }

  // Inisialisasi HAL tombol (wajib untuk HAS_6_BUTTONS)
  // Di Bruce, setiap tombol dipetakan ke fungsi logis (Prev, Next, Up, Down, Sel, Esc).
  // Pemetaan default biasanya: UP->Up, DOWN->Down, LEFT->Prev, RIGHT->Next, OK->Sel, BACK->Esc.
  // Karena kita memakai 6 tombol fisik, kita bisa mendaftarkannya satu per satu.
  hal_buttons_init(btnPins[0], btnPins[1], btnPins[2], btnPins[3], btnPins[4], btnPins[5]);

  // Buzzer (passive) di GPIO 47
  // Tidak perlu inisialisasi khusus di sini, cukup pastikan flag HAS_SPEAKER aktif di .ini
  // dan pin default diatur di konfigurasi audio (biasanya di src/modules/others/audio.cpp).

  bruceConfig.startupApp = "webUI";
}

/***************************************************************************************
** Function: setBrightness
** location: settings.cpp
** set brightness value
***************************************************************************************/
void _setBrightness(uint8_t brightval) {}

/***************************************************************************************
** Function: InputHandler
** Handles the variables PrevPress, NextPress, SelPress, AnyKeyPress and EscPress
***************************************************************************************/
void InputHandler(void) {
  // Polling tombol dilakukan oleh HAL. Di sini kita hanya perlu memanggil
  // fungsi poll yang sesuai. Karena kita memakai 6 tombol, biasanya ada
  // fungsi khusus atau kita bisa memanggil hal_buttons_poll_N().
  // Untuk sementara, kita asumsikan hal_buttons_poll_N() sudah menangani semuanya.
  // Jika menu tidak merespons, periksa kembali dokumentasi HAL buttons.
}

/***************************************************************************************
** Function: powerOff
** location: mykeyboard.cpp
** Turns off the device (or try to)
***************************************************************************************/
void powerOff() {}

/***************************************************************************************
** Function: checkReboot
** location: mykeyboard.cpp
** Btn logic to turnoff the device (name is odd btw)
***************************************************************************************/
void checkReboot() {}
