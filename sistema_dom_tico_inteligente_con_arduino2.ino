#include <Wire.h>
#include <LiquidCrystal.h>
#include <Servo.h>

// LCD: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Servo motor
Servo miServo;

int ledVerde = 8;
int ledRojo = 7;
int buzzer = 9;

void setup() {

  Wire.begin(8); // Dirección del Arduino 2
  Wire.onReceive(recibirDatos);

  pinMode(ledVerde, OUTPUT);
  pinMode(ledRojo, OUTPUT);
  pinMode(buzzer, OUTPUT);

  // Servo en pin 6
  miServo.attach(6);

  // Posición inicial del servo
  miServo.write(0);

  // Iniciar LCD
  lcd.begin(16, 2);

  lcd.setCursor(0,0);
  lcd.print("Sistema");

  lcd.setCursor(0,1);
  lcd.print("Iniciando...");

  delay(2000);

  lcd.clear();
}

void loop() {
  delay(100);
}

void recibirDatos(int bytes) {

  int movimiento = Wire.read();
  int temperatura = Wire.read();

  // Limpiar LCD
  lcd.clear();

  // Estado sin movimiento
  if (movimiento == 0) {

    digitalWrite(ledVerde, HIGH);
    digitalWrite(ledRojo, LOW);
    digitalWrite(buzzer, LOW);

    // Servo posición normal
    miServo.write(0);

    // Temperatura baja
    if (temperatura < 20) {

      lcd.setCursor(0,0);
      lcd.print("TEMP BAJA");

    }

    // Temperatura alta
    else if (temperatura >= 30) {

      lcd.setCursor(0,0);
      lcd.print("TEMP ALTA");

    }

    // Temperatura normal
    else {

      lcd.setCursor(0,0);
      lcd.print("Estado:Normal");

    }

  }

  // Movimiento detectado
  if (movimiento == 1) {

    digitalWrite(ledVerde, LOW);
    digitalWrite(ledRojo, HIGH);
    digitalWrite(buzzer, HIGH);

    // Servo gira
    miServo.write(90);

    lcd.setCursor(0,0);
    lcd.print("ALERTA!");

  }

  // Mostrar temperatura
  lcd.setCursor(0,1);
  lcd.print("Temp:");
  lcd.print(temperatura);
  lcd.print(" C");
}