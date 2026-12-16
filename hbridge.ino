#include <avr/io.h>
#include "hbridge.h"
#include "pwm.h"

void hbridge_init(void) {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pwm_init();
  hbridge_stop();
}

void hbridge_stop(void) {
  pwm_setDuty(0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}

void hbridge_forward(uint8_t pwmDuty) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  pwm_setDuty(pwmDuty);
}

void hbridge_reverse(uint8_t pwmDuty) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  pwm_setDuty(pwmDuty);
}
