#include <avr/io.h>
#include <util/delay.h>
#include "adc.h"

const int LM35_PIN = A0;
const float ADC_REFERENCE = 5.00;
const float LM35_SCALE = 100.0;
const float TEMP_CORRECTION = 0.0;

void adc_init(void) {
  ADMUX = (1 << REFS0);
  ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

static int read_adc0(void) {
  ADMUX = (ADMUX & 0xF0) | 0;
  ADCSRA |= (1 << ADSC);
  while (ADCSRA & (1 << ADSC));
  return ADC;
}

float readTemperature(void) {
  read_adc0();

  long total = 0;
  const int samples = 50;

  for (int i = 0; i < samples; i++) {
    total += read_adc0();
    delay(5);
  }

  float averageADC = total / (float)samples;
  float voltage = averageADC * (ADC_REFERENCE / 1023.0);
  float temperature = voltage * LM35_SCALE;
  temperature += TEMP_CORRECTION;

  return temperature;
}
