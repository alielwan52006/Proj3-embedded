#include <avr/io.h>
#include <util/delay.h>
#include "keypad.h"

static const char keys[4][3] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};

void keypad_init(void) {
  DDRD |= (1 << PD7);
  DDRC |= (1 << PC1) | (1 << PC2) | (1 << PC3);
  PORTD |= (1 << PD7);
  PORTC |= (1 << PC1) | (1 << PC2) | (1 << PC3);

  DDRD &= ~((1 << PD4) | (1 << PD5) | (1 << PD6));
  PORTD |= (1 << PD4) | (1 << PD5) | (1 << PD6);
}

static void set_row_low(int r) {
  PORTD |= (1 << PD7);
  PORTC |= (1 << PC1) | (1 << PC2) | (1 << PC3);

  if (r == 0) PORTD &= ~(1 << PD7);
  if (r == 1) PORTC &= ~(1 << PC1);
  if (r == 2) PORTC &= ~(1 << PC2);
  if (r == 3) PORTC &= ~(1 << PC3);
}

static int col_is_low(int c) {
  if (c == 0) return !(PIND & (1 << PD4));
  if (c == 1) return !(PIND & (1 << PD5));
  if (c == 2) return !(PIND & (1 << PD6));
  return 0;
}

char keypad_getKey(void) {
  for (int r = 0; r < 4; r++) {
    set_row_low(r);
    _delay_us(10);
    for (int c = 0; c < 3; c++) {
      if (col_is_low(c)) {
        _delay_ms(20);
        while (col_is_low(c));
        return keys[r][c];
      }
    }
  }
  return 0;
}
