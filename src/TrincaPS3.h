// Control de PlayStation 3. Necesita la librería "PS3 Controller Host" (jvpernis)
// y el paquete de placas esp32 versión 2.0.17. Solo ESP32 clásico, no el S3
//   #include <TrincaPS3.h>     TrincaPS3 mando;
#pragma once
#include "TrincaControl.h"
#if ESP_ARDUINO_VERSION_MAJOR >= 3
#error "El control de PS3 necesita la version 2.0.17 de las placas esp32: Herramientas > Placa > Gestor de placas > esp32"
#endif
#if !CONFIG_IDF_TARGET_ESP32
#error "El control de PS3 solo funciona con el ESP32 clasico (Trincabot V3 y V4)"
#endif
#include <Ps3Controller.h>

class TrincaPS3 : public TrincaControl {
 public:
  // mac: la dirección que tiene guardada el control (se cambia con SixaxisPairTool)
  bool iniciar(const char *mac) { return Ps3.begin((char *)mac); }
  bool conectado() override { return Ps3.isConnected(); }
  void luz(uint8_t jugador) { Ps3.setPlayer(jugador); }

 protected:
  TrincaEstado leer() override {
    TrincaEstado e;
    if (!Ps3.isConnected()) return e;
    auto eje = [](int v) { return zonaMuerta(v * 100 / 127); };
    auto &s = Ps3.data.analog.stick;
    auto &q = Ps3.data.button;
    e.lx = eje(s.lx), e.ly = -eje(s.ly), e.rx = eje(s.rx), e.ry = -eje(s.ry);
    e.lt = Ps3.data.analog.button.l2 * 100 / 255, e.rt = Ps3.data.analog.button.r2 * 100 / 255;
    e.a = q.cross, e.b = q.circle, e.x = q.square, e.y = q.triangle, e.lb = q.l1, e.rb = q.r1;
    e.ls = q.l3, e.rs = q.r3, e.select = q.select, e.start = q.start, e.casa = q.ps;
    e.arriba = q.up, e.abajo = q.down, e.izquierda = q.left, e.derecha = q.right;
    return e;
  }
};
