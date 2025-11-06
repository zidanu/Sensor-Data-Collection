#include "airspeed.h"

const double Offset = 0.3;
float fmap(double x, double in_min, double in_max, double out_min, double out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}


double readAirSpeed(){

	int sensorValue = analogRead(A1);
	// Convert the analog reading of A1 from 0-1023 to a voltage 0-5V
	double voltage = sensorValue * (5.0 / 1023.0);
	double adjustedVoltage = voltage - Offset;
	double outputmmH2O;
	if (adjustedVoltage <= 0.2){
		adjustedVoltage = 0;
		outputmmH2O = 0;
	}
  
	// Calculate the output in mmH2O and then convert to Pa
	outputmmH2O = fmap(adjustedVoltage, 0.0, 4.4, 0, 1019.78);
	double pressurePa = outputmmH2O * 9.80665; // Convert mmH2O to Pa

	// Calculate wind speed using Bernoulli's principle
	windSpeed = sqrt((2 * pressurePa) / 1.225); // Wind speed in m/s

	// print out the values on serial monitor
	Serial.print(windSpeed * 3.28084);
	Serial.print(",");
}
