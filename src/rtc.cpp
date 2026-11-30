#include "rtc.h"
#include <Wire.h>

uint8_t rtc_read_register(uint8_t reg)
{
    Wire.beginTransmission(RTC_ADDRESS);

    Wire.write(reg);

    Wire.endTransmission();

    Wire.requestFrom(RTC_ADDRESS, (uint8_t)1);

    uint8_t data = Wire.read();

    return data;
}

uint8_t bcd_to_decimal(uint8_t value)
{
    return ((value >> 4) * 10) + (value & 0x0F);
}

uint8_t decimal_to_bcd(uint8_t value)
{
    return ((value / 10) << 4) | (value % 10);
}

void rtc_write_register(uint8_t reg, uint8_t value)
{
    Wire.beginTransmission(RTC_ADDRESS);
    Wire.write(reg);
    Wire.write(value);

    Wire.endTransmission();
}

void rtc_set_hours(uint8_t hours)
{
    rtc_write_register(0x02, decimal_to_bcd(hours));
}
void rtc_set_minutes(uint8_t minutes)
{
    rtc_write_register(0x01, decimal_to_bcd(minutes));
}

void rtc_write_registers(uint8_t start_reg, uint8_t *data, uint8_t length)
{
    Wire.beginTransmission(RTC_ADDRESS);
    Wire.write(start_reg);
    for (uint8_t i = 0; i < length; i++)
    {
        Wire.write(data[i]);
    }
    Wire.endTransmission();
}

void rtc_set_time(uint8_t hours, uint8_t minutes, uint8_t seconds)
{

    uint8_t bcd_seconds = decimal_to_bcd(seconds);
    uint8_t bcd_minutes = decimal_to_bcd(minutes);
    uint8_t bcd_hours = decimal_to_bcd(hours);
    uint8_t data[3] = {bcd_seconds, bcd_minutes, bcd_hours};
    rtc_write_registers(0, data, 3);
}

bool rtc_read_registers(uint8_t start_reg, uint8_t *data, uint8_t length)
{
    Wire.beginTransmission(RTC_ADDRESS);

    Wire.write(start_reg);

    Wire.endTransmission(false);

    uint8_t received = Wire.requestFrom(RTC_ADDRESS, length);

    if (received != length)
    {
        return false;
    }
    for (uint8_t i = 0; i < length; i++)
    {
        data[i] = Wire.read();
    }
    return true;
}

bool rtc_get_time(uint8_t *hours, uint8_t *minutes, uint8_t *seconds)
{
    uint8_t data[3];
    if (rtc_read_registers(0x00, data, 3))
    {
        *seconds = bcd_to_decimal(data[0] & 0x7F);
        *minutes = bcd_to_decimal(data[1]);
        uint8_t hour_value;
        if (data[2] & 0x40) // 12-hour mode
        {
            hour_value = data[2] & 0x1F;
            uint8_t hour12 = bcd_to_decimal(hour_value);

            uint8_t AM_PM = data[2] & 0x20;

            if (AM_PM) // pm
            {

                if (hour12 == 12)
                {
                    hour12 = 12;
                }
                else
                {
                    hour12 += 12;
                }
            }
            else
            {
                if (hour12 == 12)
                {
                    hour12 = 0;
                }

                // AM
            }
            *hours = hour12;
        }
        else // 24-hour mode
        {
            hour_value = data[2] & 0x3F;
            *hours = bcd_to_decimal(hour_value);
        }

        return true;
    }
    else
    {
        return false;
    }
}
