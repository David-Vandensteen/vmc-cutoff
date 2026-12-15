#include <Arduino.h>
#include "setting.h"

#define SETTING_BOARD_ADC_RESOLUTION 4095
#define SETTING_BOARD_SERIAL_BAUD_RATE 115200
#define SETTING_BOARD_PIN_TEMPERATURE_SENSOR 34
#define SETTING_PROGRAM_TEMPERATURE_SAMPLING_TIME 1000

Setting* settingInit() {
  Setting *setting = getSetting();
  setting->board.adc.resolution = SETTING_BOARD_ADC_RESOLUTION;
  setting->board.serial.baudRate = SETTING_BOARD_SERIAL_BAUD_RATE;
  setting->board.pin.temperature.sensor = SETTING_BOARD_PIN_TEMPERATURE_SENSOR;
  setting->program.version = VERSION;
  setting->program.temperature.sampling.time = SETTING_PROGRAM_TEMPERATURE_SAMPLING_TIME;

  setting->program.profiles[0].condition.temperature.min = 20;
  setting->program.profiles[0].condition.temperature.max = 30;
  setting->program.profiles[0].action.deepSleep = 10000;
  setting->program.profiles[0].action.run = 5000;
  return setting;
}
