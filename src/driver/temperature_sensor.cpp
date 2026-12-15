#include <Arduino.h>
#include <ArduinoLog.h>
#include <dv_average_accumulator8.h>
#include "temperature_sensor.h"
#include "setting.h"

// Public
TemperatureSensor::TemperatureSensor(uint8_t pin, uint16_t adcResolution)
  : _pin(pin),
    _adcResolution(adcResolution) {}

void TemperatureSensor::init() {
  Log.traceln("TemperatureSensor::init - pin: %d", _pin);
  pinMode(_pin, INPUT);
}

uint8_t TemperatureSensor::getAveragePercentValue() {
  return _averageAccumulator8.getValue();
}

uint8_t TemperatureSensor::update() {
  uint16_t rawInput = analogRead(_pin);
  uint8_t inputPercent = (uint8_t)(((uint32_t)rawInput * 100U) / _adcResolution);
  _averageAccumulator8.add(inputPercent);
  return _averageAccumulator8.getValue();
}
