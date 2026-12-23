// Home X con velocidades y pantalla OLED
// A, B, X, Y: avance al 25, 50, 75 y 100 %
// Flechas abajo, derecha, izquierda y arriba: giro al 25, 50, 75 y 100 %
// LT y RT: giro automatico
#include <Trincabot.h>
#include <TrincaHomeX.h>

TrincaHomeX mando;
TrincaPantalla pantalla;
String anterior;

void setup() {
  Trincabot.iniciar();
  pantalla.iniciar();
  mando.iniciar();  // o mando.iniciar("03:25:...") con la direccion de tu control
}

void loop() {
  mando.atender();

  if (mando.a()) mando.velocidad(25);
  if (mando.b()) mando.velocidad(50);
  if (mando.x()) mando.velocidad(75);
  if (mando.y()) mando.velocidad(100);

  if (mando.abajo()) mando.velocidadGiro(25);
  if (mando.derecha()) mando.velocidadGiro(50);
  if (mando.izquierda()) mando.velocidadGiro(75);
  if (mando.arriba()) mando.velocidadGiro(100);

  if (mando.rt() > 50) {
    mando.mover(70, -70);
  } else if (mando.lt() > 50) {
    mando.mover(-70, 70);
  } else {
    mando.manejar();
  }

  String texto = mando.conectado() ? "Conectado" : "Sin control";
  texto += " A" + String(mando.velocidad()) + " G" + String(mando.velocidadGiro());
  if (texto != anterior) {  // solo dibuja cuando algo cambia
    anterior = texto;
    pantalla.escribir(1, mando.conectado() ? "Conectado" : "Sin control");
    pantalla.escribir(4, "Avance: " + String(mando.velocidad()) + "%");
    pantalla.escribir(6, "Giro: " + String(mando.velocidadGiro()) + "%");
  }
  delay(5);
}
