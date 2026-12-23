// Maneja el robot con una app de "Bluetooth Serial" en Android. No necesita otras
// librerías. Solo ESP32 clásico (Trincabot V3 y V4)
// Letras: F adelante, B atrás, L izquierda, R derecha, S parar, 0 a 9 velocidad
//   #include <TrincaBluetooth.h>
#pragma once
#include "Trincabot.h"
#if !CONFIG_IDF_TARGET_ESP32
#error "TrincaBluetooth solo funciona con el ESP32 clasico (Trincabot V3 y V4)"
#endif
#include <BluetoothSerial.h>

class TrincaBluetoothClase {
 public:
  bool iniciar(const char *nombre = "Trincabot") {
    bool ok = _bt.begin(nombre);
    if (ok) Serial.printf("Trincabot: empareja el celular con \"%s\"\n", nombre);
    return ok;
  }
  bool conectado() { return _bt.hasClient(); }
  void alRecibir(void (*f)(char letra)) { _f = f; }  // las demás letras llegan aquí
  void escribir(const String &texto) { _bt.println(texto); }
  void velocidad(int p) { _v = constrain(p, 0, 100); }
  void atender() {
    bool c = conectado();
    if (_antes && !c) Trincabot.parar();  // se perdió el celular
    _antes = c;
    while (_bt.available()) orden(_bt.read());
  }
  void orden(char c) {
    switch (toupper(c)) {
      case 'F': Trincabot.adelante(_v); break;
      case 'B': Trincabot.atras(_v); break;
      case 'L': Trincabot.izquierda(_v); break;
      case 'R': Trincabot.derecha(_v); break;
      case 'S': Trincabot.parar(); break;
      case '\r': case '\n': break;
      default:
        if (c >= '0' && c <= '9') _v = c == '0' ? 0 : 28 + (c - '0') * 8;
        else if (_f) _f(c);
    }
  }

 private:
  BluetoothSerial _bt;
  void (*_f)(char) = nullptr;
  int _v = 70;
  bool _antes = false;
};
static TrincaBluetoothClase TrincaBluetooth;
