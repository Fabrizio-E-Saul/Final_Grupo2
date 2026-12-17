#include <Servo.h>

// PASO 1: dejar los 4 servos en 90 grados para armar Otto

const byte PIN_SERVO[4] = {4, 5, 6, 7};  // pie izq, pie der, pierna izq, pierna der
const byte BUZZER = 10;

// Ajuste fino si algo queda chueco (ej: -5 o 3)
int trim[4] = {0, 0, 0, 0};

Servo servo[4];

void setup() {
  for (int i = 0; i < 4; i++) {
    servo[i].attach(PIN_SERVO[i]);
    servo[i].write(90 + trim[i]);
  }
  pinMode(BUZZER, OUTPUT);
  tone(BUZZER, 1000, 300);  // aviso: servos en posicion
}

void loop() {
  // Se quedan quietos en 90 grados
}
