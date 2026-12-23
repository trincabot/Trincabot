// Tres sensores de linea en 34, 39 y 36 (izquierda, centro, derecha)
// Abre Herramientas > Serial Plotter para ver la grafica
#include <Trincabot.h>

TrincaLinea linea(34, 39, 36);

void setup() {
  Trincabot.iniciar();
  // linea.lecturaInvertida();  // si tu sensor da un valor MENOR sobre el negro
}

void loop() {
  for (int i = 1; i <= 3; i++) {
    Serial.print(linea.leer(i));  // 0 = fondo, 100 = linea
    Serial.print("  ");
  }
  Serial.println(linea.posicion());  // -100 izquierda, 100 derecha
  delay(50);
}
