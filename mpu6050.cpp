#include "mpu6050.h"

Adafruit_MPU6050 mpu;

void initMPU6050(){
	if (!mpu.begin()){
		Serial.println("MPU6050 init failed");
		while(1);
	}
	mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
	mpu.setGyroRange(MPU6050_RANGE_500_DEG);
	mpu.setFilterBandwidth(MPU6050_BAND_184_HZ);
}

double readMPU6050(){
	sensors_event_t a, g, temp;
	mpu.getEvent(&a, &g, &temp);
	AccX = a.acceleration.x;
	AccY = a.acceleration.y;
	AccZ = a.acceleration.z;
	GyroX = g.gyro.x;
	GyroY = g.gyro.y;
	GyroZ = g.gyro.z;
	Serial.print(AccX);
	Serial.print(",");
	Serial.print(AccY);
	Serial.print(",");
	Serial.print(AccZ);
	Serial.print(",");
	Serial.print(GyroX);
	Serial.print(",");
	Serial.print(GyroY);
	Serial.print(",");
	Serial.print(GyroZ);
	Serial.print(",");
}
