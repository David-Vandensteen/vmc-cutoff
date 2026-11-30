/*
  David Vandensteen
  MIT License
  @2026
*/
#include <Arduino.h>
#include "driver.h"
#include "setting.h"

static Setting *setting;

void setup() {
  setting = settingInit();
  Driver::init(setting);
}

void loop() {
  Driver::update();
}