#ifndef TEMPPRESSURE_H
#define TEMPPRESSURE_H

#include <Wire.h>
#include <SPI.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <Arduino.h>

void initTempPressure();
double readTempPressure();

extern double temperature, pressure, altitude, humidity;

#endif
