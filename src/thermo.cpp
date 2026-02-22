#include "thermo.h"
#include "MAX6675.h"


MAX6675 thermoCouple(selectPin, dataPin, clockPin);

void setupThermo() {
  SPI.begin();
  thermoCouple.begin();
  thermoCouple.setSPIspeed(4000000);
}

float updateTemperature() {
  int status;
  int temp = 0;
  status = thermoCouple.read();
  if (status == 0) {
    temp = int(thermoCouple.getCelsius());
    Serial.print("Temperature: ");
    Serial.print(temp);
    Serial.println();
    systemError = false;
  } else {
    Serial.println("Connection error");
    systemError = true;
  }
  return temp;
}