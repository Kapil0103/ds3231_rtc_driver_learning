#ifndef RTC_H
#define RTC_H

#include <Arduino.h>

#define RTC_ADDRESS 0x68

uint8_t rtc_read_register(uint8_t reg);
uint8_t bcd_to_decimal(uint8_t value);
uint8_t decimal_to_bcd(uint8_t value);
void rtc_write_register(uint8_t reg, uint8_t value);
void rtc_set_hours(uint8_t hours);
void rtc_set_minutes(uint8_t minutes);
void rtc_write_registers(uint8_t start_reg, uint8_t *data, uint8_t length);
void rtc_set_time(uint8_t hours, uint8_t minutes, uint8_t seconds);
bool rtc_read_registers(uint8_t start_reg, uint8_t *data, uint8_t length);
bool rtc_get_time(uint8_t *hours, uint8_t *minutes, uint8_t *seconds);

#endif