#include "motor.h"
#include "hbridge.h"

extern float actualTemp;
extern int referenceTemp;
extern bool setpointConfirmed;

int currentDirection = 0;

static uint8_t calcSpeedPWM(float diff) {
  if (diff < 0) diff = -diff;
  if (diff >= 10.0) return 255;
  int duty = 80 + (int)((diff - DEADBAND) * (175.0 / (10.0 - DEADBAND)));
  if (duty < 80) duty = 80;
  if (duty > 255) duty = 255;
  return (uint8_t)duty;
}

void stopFan(void) {
  hbridge_stop();
  currentDirection = 0;
}

void forwardFan(void) {
  uint8_t spd = calcSpeedPWM(actualTemp - referenceTemp);

  if (currentDirection == 1) {
    hbridge_forward(spd);
    return;
  }

  stopFan();
  delay(300);

  hbridge_forward(spd);
  currentDirection = 1;
}

void reverseFan(void) {
  uint8_t spd = calcSpeedPWM(referenceTemp - actualTemp);

  if (currentDirection == -1) {
    hbridge_reverse(spd);
    return;
  }

  stopFan();
  delay(300);

  hbridge_reverse(spd);
  currentDirection = -1;
}

void controlFan(void) {
  if (!setpointConfirmed) {
    stopFan();
    return;
  }

  if (actualTemp > referenceTemp + DEADBAND) {
    forwardFan();
  }
  else if (actualTemp < referenceTemp - DEADBAND) {
    reverseFan();
  }
  else {
    stopFan();
  }
}

int motor_getDirection(void) {
  return currentDirection;
}
