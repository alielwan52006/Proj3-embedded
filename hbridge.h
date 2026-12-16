#ifndef HBRIDGE_H
#define HBRIDGE_H

#include <stdint.h>

const int IN1 = 10;
const int IN2 = 11;

void hbridge_init(void);
void hbridge_stop(void);
void hbridge_forward(uint8_t pwmDuty);
void hbridge_reverse(uint8_t pwmDuty);

#endif
