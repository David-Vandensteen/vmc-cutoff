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

typedef struct SettingBoardPinTemperature {
  uint8_t sensor;
} SettingBoardPinTemperature;

typedef struct SettingBoardPin {
  SettingBoardPinTemperature temperature;
} SettingBoardPin;

typedef struct SettingBoard {
  SettingBoardADC adc;
  SettingBoardSerial serial;
  SettingBoardPin pin;
} SettingBoard;

typedef struct SettingProgramTemperatureSampling {
  unsigned long time;
} SettingProgramTemperatureSampling;

typedef struct SettingProgramTemperature {
  SettingProgramTemperatureSampling sampling;
} SettingProgramTemperature;

typedef struct SettingProgramProfileConditionTemperature {
  int16_t min;
  int16_t max;
} SettingProgramProfileConditionTemperature;

typedef struct SettingProgramProfileCondition {
  SettingProgramProfileConditionTemperature temperature;
} SettingProgramProfileCondition;

typedef struct SettingProgramProfileAction {
  unsigned long deepSleep;
  unsigned long run;
} SettingProgramProfileAction;

typedef struct SettingProgramProfile {
  SettingProgramProfileCondition condition;
  SettingProgramProfileAction action;
} SettingProgramProfile;

#define SETTING_PROGRAM_PROFILE_COUNT 2

typedef struct SettingProgram {
  char *version;
  SettingProgramTemperature temperature;
  SettingProgramProfile profiles[SETTING_PROGRAM_PROFILE_COUNT];
} SettingProgram;

typedef struct Setting {
  SettingBoard board;
  SettingProgram program;
} Setting;

Setting* settingInit();
Setting* getSetting();

#endif