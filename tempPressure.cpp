#include "tempPressure.h"

#define BME_SCK 8
#define BME_MISO 7
#define BME_MOSI 6
#define BME_CS 5

#define SEALEVELPRESSURE_HPA (1032.84)

Adafruit_BME280 bme(BME_CS, BME_MOSI, BME_MISO, BME_SCK);
Adafruit_Sensor *bme_temp = bme.getTemperatureSensor();
Adafruit_Sensor *bme_pressure = bme.getPressureSensor();
Adafruit_Sensor *bme_humidity = bme.getHumiditySensor();

void initTempPressure(){
	if (!bme.begin()){
		Serial.println("BME280 init failed");
		while(1);
	}
}

double readTempPressure(){
	sensors_event_t temp_event, pressure_event, humidity_event;
	bme_temp->getEvent(&temp_event);
	bme_pressure->getEvent(&pressure_event);
	bme_humidity->getEvent(&humidity_event);

	temperature = temp_event.temperature;
	pressure = pressure_event.pressure;
	altitude = bme.readAltitude(SEALEVELPRESSURE_HPA);
	humidity = humidity_event.relative_humidity;

	Serial.print(temperature);
	Serial.print(",");
	Serial.print(pressure);
	Serial.print(",");
	Serial.print(altitude);
	Serial.print(",");
	Serial.print(humidity);
	Serial.println();
}
