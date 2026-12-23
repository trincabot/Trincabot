// Control de PlayStation 4. Necesita la librería "PS4Controller" (Pablo Marquez)
// y el paquete de placas esp32 versión 3.x. Solo ESP32 clásico, no el S3
//   #include <TrincaPS4.h>     TrincaPS4 mando;
#pragma once
#include "TrincaControl.h"
#if ESP_ARDUINO_VERSION_MAJOR < 3
#error "El control de PS4 necesita la version 3.x de las placas esp32: Herramientas > Placa > Gestor de placas > esp32"
#endif
#if !CONFIG_IDF_TARGET_ESP32
#error "El control de PS4 solo funciona con el ESP32 clasico (Trincabot V3 y V4)"
#endif
#include <PS4Controller.h>

class TrincaPS4 : public TrincaControl {
 public:
  // mac: la dirección que tiene guardada el control (se cambia con SixaxisPairTool)
  bool iniciar(const char *mac) { return PS4.begin(mac); }
  bool conectado() override { return PS4.isConnected(); }
  void luz(uint8_t r, uint8_t g, uint8_t b) {
    PS4.setLed(r, g, b);
    PS4.sendToController();
  }
  int bateria() { return PS4.Battery(); }

 protected:
  TrincaEstado leer() override {
    TrincaEstado e;
    if (!PS4.isConnected()) return e;
    auto eje = [](int v) { return zonaMuerta(v * 100 / 127); };
    e.lx = eje(PS4.LStickX()), e.ly = eje(PS4.LStickY()), e.rx = eje(PS4.RStickX()), e.ry = eje(PS4.RStickY());
    e.lt = PS4.L2Value() * 100 / 255, e.rt = PS4.R2Value() * 100 / 255;
    e.a = PS4.Cross(), e.b = PS4.Circle(), e.x = PS4.Square(), e.y = PS4.Triangle();
    e.lb = PS4.L1(), e.rb = PS4.R1(), e.ls = PS4.L3(), e.rs = PS4.R3();
    e.select = PS4.Share(), e.start = PS4.Options(), e.casa = PS4.PSButton();
    e.arriba = PS4.Up() || PS4.UpLeft() || PS4.UpRight(), e.abajo = PS4.Down() || PS4.DownLeft() || PS4.DownRight();
    e.izquierda = PS4.Left() || PS4.UpLeft() || PS4.DownLeft(), e.derecha = PS4.Right() || PS4.UpRight() || PS4.DownRight();
    return e;
  }
};
