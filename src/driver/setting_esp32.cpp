#include <Arduino.h>
#include "setting.h"

#define SETTING_BOARD_ADC_RESOLUTION 4095
#define SETTING_BOARD_SERIAL_BAUD_RATE 115200

Setting* settingInit() {
  Setting *setting = getSetting();
  setting->board.adc.resolution = SETTING_BOARD_ADC_RESOLUTION;
  setting->board.serial.baudRate = SETTING_BOARD_SERIAL_BAUD_RATE;
  setting->program.version = VERSION;
  return setting;
}