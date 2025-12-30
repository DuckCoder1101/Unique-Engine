#include <unique/core/time.h>

std::clock_t Time::lastTime = std::clock();

double Time::getDeltaTime()
{
  std::clock_t currentTime = std::clock();

  double deltaTime = double(currentTime - lastTime) / CLOCKS_PER_SEC;
  lastTime = currentTime;

  return deltaTime;
}