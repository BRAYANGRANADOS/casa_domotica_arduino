#include <Wire.h>

int pir = 2;      // PIR en pin digital 2
int tempPin = A0; // TMP36 o LM35

void setup() {
  Wire.begin(); // inicia I2C como maestro o esclavo según diseño
  pinMode(pir, INPUT);
}

void loop() {
  int movimiento = digitalRead(pir);

  int lectura = analogRead(tempPin);
  float voltaje = lectura * 5.0 / 1023.0;
  float temperatura = voltaje * 100; // para LM35

  Wire.beginTransmission(8); // Arduino 2 dirección 8

  Wire.write(movimiento);
  Wire.write((int)temperatura);

  Wire.endTransmission();

  delay(500);
}