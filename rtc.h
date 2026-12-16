#ifndef RTC_H
#define RTC_H

#include <stdint.h>

void rtc_init(void);
void rtc_get_time(uint8_t *hour, uint8_t *min, uint8_t *sec);

#endif
