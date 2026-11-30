#ifndef SETTING_H
#define SETTING_H
#include <Arduino.h>

#define VERSION "0.0.1"

// --------------------------------------------------------
// Setting structures for board and program configuration
// --------------------------------------------------------
typedef struct SettingBoardADC {
  uint16_t resolution;
} SettingBoardADC;

typedef struct SettingBoardSerial {
  unsigned long baudRate;
} SettingBoardSerial;

typedef struct SettingBoard {
  SettingBoardADC adc;
  SettingBoardSerial serial;
} SettingBoard;

typedef struct SettingProgram {
  char *version;
} SettingProgram;

typedef struct Setting {
  SettingBoard board;
  SettingProgram program;
} Setting;

Setting* settingInit();
Setting* getSetting();

#endif