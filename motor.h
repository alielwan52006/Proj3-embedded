#ifndef MOTOR_H
#define MOTOR_H

const float DEADBAND = 0.5;

void stopFan(void);
void forwardFan(void);
void reverseFan(void);
void controlFan(void);
int motor_getDirection(void);

#endif
