#ifndef TEMPERATURE_SENSOR_H
#define TEMPERATURE_SENSOR_H
#include <Arduino.h>
#include <dv_average_accumulator8.h>
#include "setting.h"

class TemperatureSensor {
public:
  explicit TemperatureSensor(uint8_t pin, uint16_t adcResolution);
  uint8_t getAveragePercentValue();
  uint8_t update();
  void init();

private:
  DV_AverageAccumulator8 _averageAccumulator8;
  uint16_t _adcResolution;
  uint8_t _pin;
};

#endif