#include <Arduino.h>
#include <Wire.h>
#include "rtc.h"

// put function declarations here:
void I2CScanner();
void setup()
{
  // put your setup code here, to run once:
  Serial.begin(115200);
  // unsigned long start = millis();
  while (!Serial /*&& millis() - start < 3000*/)
  {
    // Wait for Serial Monitor
  }
  Wire.begin();

  delay(1000);

  // uint8_t seconds = rtc_read_register(0x00);
  // uint8_t decimal_seconds = bcd_to_decimal(seconds);

  // set rtc secs to 45
  // rtc_write_register(0x00, decimal_to_bcd(45));

  // delay(100);

  // Read seconds back
  // uint8_t raw_seconds = rtc_read_register(0x00);

  // uint8_t seconds = bcd_to_decimal(raw_seconds);
  // Serial.print("Seconds: ");
  // Serial.println(seconds);

  // Serial.print("Raw seconds register: 0x");
  // Serial.println(seconds, HEX);
  // Serial.print("Decimal seconds: ");
  // Serial.println(decimal_seconds);
  // Serial.println("I2C Scanner Started");

  // set hours to 20
  // rtc_set_hours(20);

  // delay(100);

  // uint8_t raw_hours = rtc_read_register(0x02);

  // uint8_t hours = bcd_to_decimal(raw_hours);

  // Serial.print("Hours: ");
  // Serial.println(hours);

  // rtc_set_minutes(35);

  // delay(100);

  // uint8_t raw_minutes = rtc_read_register(0x01);
  // uint8_t minutes = bcd_to_decimal(raw_minutes);

  // Serial.print("Minutes: ");
  // Serial.println(minutes);
  // rtc_set_time(20, 35, 45);
  // uint8_t raw_hours = rtc_read_register(0x02);
  // uint8_t hours = bcd_to_decimal(raw_hours);

  // Serial.print("Hours: ");
  // Serial.println(hours);

  // uint8_t raw_minutes = rtc_read_register(0x01);
  // uint8_t minutes = bcd_to_decimal(raw_minutes);

  // Serial.print("Minutes: ");
  // Serial.println(minutes);

  // uint8_t raw_seconds = rtc_read_register(0x00);
  // uint8_t seconds = bcd_to_decimal(raw_seconds);

  // Serial.print("Seconds: ");
  // Serial.println(seconds);
  // uint8_t data[3];
rtc_write_register(0x02, decimal_to_bcd(21));
  rtc_set_time(17, 12, 15);

  uint8_t hours;
  uint8_t minutes;
  uint8_t seconds;

  if (rtc_get_time(&hours, &minutes, &seconds))
  {
    Serial.println("Get time successful");
    Serial.print("Hours: ");
    Serial.println(hours);

    Serial.print("Minutes: ");
    Serial.println(minutes);

    Serial.print("Seconds: ");
    Serial.println(seconds);
  }
  else
  {
    Serial.println("RTC read failed");
  }
}

void loop()
{
  // put your main code here, to run repeatedly:
  // I2CScanner();
}

// put function definitions here:
void I2CScanner()
{
  for (uint8_t address = 1; address < 127; address++)
  {
    Wire.beginTransmission(address);

    uint8_t error = Wire.endTransmission();

    if (error == 0)
    {
      Serial.print("I2C Device Found: 0x");
      Serial.println(address, HEX);
    }
  }

  delay(3000);
}