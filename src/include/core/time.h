#pragma once

#include <ctime>

class Time {
public:
  static double getDeltaTime();

private:
  static std::clock_t lastTime;
};