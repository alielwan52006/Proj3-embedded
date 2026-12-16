#include "i2c.h"
#include "rtc.h"

#define RTC_ADDR 0x68

static uint8_t bcd_to_dec(uint8_t val) {
  return ((val >> 4) * 10) + (val & 0x0F);
}

void rtc_init(void) {
  i2c_start(RTC_ADDR << 1);
  i2c_write(0x00);
  i2c_write(0x00);
  i2c_stop();
}

void rtc_get_time(uint8_t *hour, uint8_t *min, uint8_t *sec) {
  i2c_start(RTC_ADDR << 1);
  i2c_write(0x00);

  i2c_start((RTC_ADDR << 1) | 1);
  *sec  = bcd_to_dec(i2c_read_ack() & 0x7F);
  *min  = bcd_to_dec(i2c_read_ack());
  *hour = bcd_to_dec(i2c_read_nack() & 0x3F);
  i2c_stop();
}
