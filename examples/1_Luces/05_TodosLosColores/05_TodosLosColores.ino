// Muestra los 9 colores que hay y escribe su nombre (Trincabot V4)
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

const char *colores[] = {"rojo", "verde", "azul", "amarillo", "naranja", "morado", "rosado", "celeste", "blanco"};

void setup() {
  Trincabot.iniciar();
}

void loop() {
  for (int i = 0; i < 9; i++) {
    Serial.println(colores[i]);
    Trincabot.colores(colores[i]);
    delay(1000);
  }
}
