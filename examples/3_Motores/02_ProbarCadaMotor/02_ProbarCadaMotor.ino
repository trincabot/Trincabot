// Mueve un motor a la vez para saber cual es y hacia donde gira
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaMotor *motores[] = {&TrincaMotor1, &TrincaMotor2, &TrincaMotor3, &TrincaMotor4};

void setup() {
  Trincabot.iniciar();
  delay(2000);
}

void loop() {
  for (int i = 0; i < 4; i++) {
    Serial.print("Motor ");
    Serial.print(i + 1);
    Serial.println(" hacia adelante");
    motores[i]->mover(60);  // de -100 a 100
    delay(1500);
    motores[i]->parar();
    delay(1000);
  }
}
