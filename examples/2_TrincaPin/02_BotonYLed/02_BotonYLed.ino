// Boton entre TrincaPin2 y GND, y LED en TrincaPin1 (Trincabot V4)
#include <Trincabot.h>

void setup() {
  Trincabot.iniciar();
  TrincaPin1.salida();
  TrincaPin2.boton();
}

void loop() {
  if (TrincaPin2.presionado()) {
    TrincaPin1.encender();
  } else {
    TrincaPin1.apagar();
  }
  delay(20);
}
