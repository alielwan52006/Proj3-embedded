#ifndef LCD_H
#define LCD_H

#include <stdint.h>

void lcd_init(void);
void lcd_backlight(void);
void lcd_clear(void);
void lcd_setCursor(uint8_t col, uint8_t row);
void lcd_print(const char *s);
void lcd_print_int(int val);
void lcd_print_temp(float val, int decimals);
void lcd_write_degree(void);

#endif
