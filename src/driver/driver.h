#ifndef DRIVER_H
#define DRIVER_H
#include <Arduino.h>
#include "setting.h"

class Driver {
public:
  static void init(Setting *setting);
  static void update();

private:
  static Setting *_setting;
};

#endif