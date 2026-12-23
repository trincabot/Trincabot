// Maneja el robot desde cualquier celular, sin app y sin internet
// 1. Conectate a la red Trincabot   2. Abre http://192.168.4.1
#include <Trincabot.h>
#include <TrincaWifi.h>

void boton(int numero) {
  if (numero == 1) Trincabot.colores("rojo");
  if (numero == 2) Trincabot.colores("verde");
  if (numero == 3) Trincabot.colores("azul");
  if (numero == 4) Trincabot.apagarLuces();
}

void setup() {
  Trincabot.iniciar();
  TrincaWifi.iniciar("Trincabot", "cambiame123");  // cambia el nombre y la clave
  TrincaWifi.alPresionar(boton);
}

void loop() {
  TrincaWifi.atender();
}
