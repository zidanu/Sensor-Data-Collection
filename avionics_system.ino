// Make sure to add way to tell if set up for each sensor fails!!!
#include <SD.h>
#include <SPI.h>
#include <Arduino.h>
#include "mpu6050.h"
#include "airspeed.h"
#include "tempPressure.h"

// SD card variables
File logFile;

// MPU6050 Variables
double AccX, AccY, AccZ;
double GyroX, GyroY, GyroZ;

// MPX5010DP variables
double windSpeed;

// BME280 Variables
double temperature, pressure, altitude, humidity;

// Sensor Update Rate Variables
unsigned long prevTimeMPU = 0;
unsigned long prevTimeMPX = 0;
unsigned long prevTimeBME = 0;

// Rates (in milliseconds)
const int rateMPU = 10; // Gyroscope and accelerometer will update every 10 milliseconds (100hz)
const int rateMPX = 100; // Airspeed will update every 100 milliseconds (10hz)
const int rateBME = 1000; // Temperature and pressure will update every second (1hz)


void setup(){
	Serial.begin(115200);
	while(!Serial);

	if (!SD.begin(10)){
		Serial.println("SD card init failed");
		while(1);
	}

	if (SD.exists("avionics.txt")){
		SD.remove("avionics.txt");
	}

	logFile = SD.open("avionics.txt", FILE_WRITE);
	if (!logFile){
		Serial.println("Failed to open avionics.txt");
		while(1);
	}

	logFile.println("timestampMPU6050,AccX,AccY,AccZ,GyroX,GyroY,GyroZ,AirSpeed,Temperature,Pressure,Altitude,Humidity");
	logFile.flush();
	Serial.println("timestampMPU6050,AccX,AccY,AccZ,GyroX,GyroY,GyroZ,AirSpeed,Temperature,Pressure,Altitude,Humidity");

	initMPU6050();
	delay(30);

	initTempPressure();
}

void loop(){
	unsigned long currentTime = millis();

	if (currentTime - prevTimeMPU >= rateMPU){
		prevTimeMPU = currentTime;
		Serial.print(prevTimeMPU);
		Serial.print(",");
		readMPU6050();
		logFile.print(prevTimeMPU);
		logFile.print(",");
		logFile.print(AccX);
		logFile.print(",");
		logFile.print(AccY);
		logFile.print(",");
		logFile.print(AccZ);
		logFile.print(",");
		logFile.print(GyroX);
		logFile.print(",");
		logFile.print(GyroY);
		logFile.print(",");
		logFile.print(GyroZ);
		logFile.print(",");
	}
	else{
		logFile.print("u,");
		Serial.print("u,");
	}

	if (currentTime - prevTimeMPX >= rateMPX){
		prevTimeMPX = currentTime;
		readAirSpeed();
		logFile.print(windSpeed * 3.28084);
		logFile.print(",");
	}
	else{
		logFile.print("u,");
		Serial.print("u,");
	}

	if (currentTime - prevTimeBME >= rateBME){
		prevTimeBME = currentTime;
		readTempPressure();
		logFile.print(temperature);
		logFile.print(",");
		logFile.print(pressure);
		logFile.print(",");
		logFile.print(altitude);
		logFile.print(",");
		logFile.print(humidity);
		logFile.println();
	}
	else{
		logFile.println();
		Serial.println();
	}

	logFile.flush();


}




