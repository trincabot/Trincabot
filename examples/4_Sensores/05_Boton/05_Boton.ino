// Boton entre el pin 5 y GND
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaBoton boton(5);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  if (boton.presionado()) {
    Serial.println("Presionado");
    TrincaNeo1.rojo(HIGH);
  } else {
    Serial.println("Suelto");
    TrincaNeo1.verde(HIGH);
  }
  delay(150);
}
