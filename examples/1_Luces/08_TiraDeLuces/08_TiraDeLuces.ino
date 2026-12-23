// Tira o anillo de 12 luces WS2812 en el conector de TrincaNeo1 (Trincabot V4)
// Las tiras largas se alimentan aparte, uniendo los GND
#include <Trincabot.h>

void setup() {
  Trincabot.iniciar();
  TrincaNeo1.cantidad(12);
  TrincaNeo1.brillo(30);  // 0 a 100
}

void loop() {
  for (int i = 1; i <= 12; i++) {
    TrincaNeo1.apagar();
    TrincaNeo1.pixel(i, "morado");
    TrincaNeo1.mostrar();
    delay(80);
  }
}
