// Un LED con resistencia en TrincaPin1 (Trincabot V4)
// TrincaPin1 a 8 = A0 a A7    TrincaPin9 a 16 = B0 a B7
#include <Trincabot.h>

void setup() {
  Trincabot.iniciar();
  TrincaPin1.salida();
}

void loop() {
  TrincaPin1.encender();   // o digitalWrite(TrincaPin1, HIGH);
  delay(500);
  TrincaPin1.apagar();     // o digitalWrite(TrincaPin1, LOW);
  delay(500);
}
