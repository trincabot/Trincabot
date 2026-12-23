// Ocho LED en TrincaPin1 a TrincaPin8 que se encienden en fila (Trincabot V4)
#include <Trincabot.h>

TrincaPin *luces[] = {&TrincaPin1, &TrincaPin2, &TrincaPin3, &TrincaPin4,
                      &TrincaPin5, &TrincaPin6, &TrincaPin7, &TrincaPin8};

void setup() {
  Trincabot.iniciar();
  for (TrincaPin *p : luces) p->salida();
}

void loop() {
  for (TrincaPin *p : luces) {
    p->encender();
    delay(100);
    p->apagar();
  }
}
