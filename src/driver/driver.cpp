#include <Arduino.h>
#include "driver.h"
#include "setting.h"

static Setting *setting = nullptr;

void Driver::init(Setting *setting) {
  setting = settingInit();
}

void Driver::update() {
  // TODO Update logic here
}