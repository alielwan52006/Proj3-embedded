#include <util/delay.h>
#include <stdlib.h>
#include "i2c.h"
#include "lcd.h"

#define LCD_ADDR (0x27 << 1)

static void lcd_nibble(uint8_t nib) {
  i2c_start(LCD_ADDR);
  i2c_write(nib | 0x08);
  i2c_write(nib | 0x08 | 0x04);
  _delay_us(1);
  i2c_write(nib | 0x08);
  i2c_stop();
  _delay_us(50);
}

static void lcd_byte(uint8_t val, uint8_t rs) {
  lcd_nibble((val & 0xF0) | rs);
  lcd_nibble(((val << 4) & 0xF0) | rs);
}

static void lcd_cmd(uint8_t cmd) {
  lcd_byte(cmd, 0);
}

static void lcd_char(uint8_t c) {
  lcd_byte(c, 1);
}

void lcd_init(void) {
  _delay_ms(50);
  lcd_nibble(0x30);
  _delay_ms(5);
  lcd_nibble(0x30);
  _delay_us(150);
  lcd_nibble(0x30);
  lcd_nibble(0x20);

  lcd_cmd(0x28);
  lcd_cmd(0x0C);
  lcd_cmd(0x06);
  lcd_clear();
}

void lcd_backlight(void) {
  lcd_nibble(0x00);
}

void lcd_clear(void) {
  lcd_cmd(0x01);
  _delay_ms(2);
}

void lcd_setCursor(uint8_t col, uint8_t row) {
  uint8_t pos = (row == 0) ? col : (0x40 + col);
  lcd_cmd(0x80 | pos);
}

void lcd_print(const char *s) {
  while (*s) {
    lcd_char((uint8_t)(*s++));
  }
}

void lcd_print_int(int val) {
  char buf[12];
  itoa(val, buf, 10);
  lcd_print(buf);
}

void lcd_print_temp(float val, int decimals) {
  int whole = (int)val;
  lcd_print_int(whole);
  if (decimals > 0) {
    lcd_print(".");
    int tenth = (int)((val - whole) * 10);
    if (tenth < 0) tenth = -tenth;
    lcd_print_int(tenth);
  }
}

void lcd_write_degree(void) {
  lcd_char(223);
}
