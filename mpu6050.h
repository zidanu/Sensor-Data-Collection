#ifndef MPU6050_H
#define MPU6050_H

#include <Wire.h>
#include <Arduino.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

void initMPU6050();
double readMPU6050();

extern double AccX, AccY, AccZ;
extern double GyroX, GyroY, GyroZ;

#endif
