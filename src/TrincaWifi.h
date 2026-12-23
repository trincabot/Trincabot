// Maneja el robot desde el celular: la tarjeta crea su propia red WiFi.
// Se incluye aparte para no hacer pesados los programas que no usan WiFi:
//   #include <Trincabot.h>
//   #include <TrincaWifi.h>
#pragma once
#include "Trincabot.h"
#include <WebServer.h>
#include <WiFi.h>

class TrincaWifiClase {
 public:
  // clave: mínimo 8 letras. Luego abre http://192.168.4.1 en el celular
  bool iniciar(const char *red, const char *clave);
  void atender();                                  // dentro de loop(), sin delay largos
  void alPresionar(void (*f)(int boton)) { _f = f; }  // botones 1 a 4 de la página
  void velocidad(uint8_t p) { _vel = p > 100 ? 100 : p; }

 private:
  void (*_f)(int) = nullptr;
  uint8_t _vel = 80;
  unsigned long _ultima = 0;
  bool _anda = false;
  friend struct TrincaWifiRutas;
};
static TrincaWifiClase TrincaWifi;

static const char PAGINA[] PROGMEM = R"HTML(<!doctype html><html lang="es"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no"><title>Trincabot</title><style>*{box-sizing:border-box;-webkit-user-select:none;user-select:none;touch-action:none}body{margin:0;min-height:100vh;background:#2a1260;color:#fff;font:700 18px system-ui;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:18px}h1{margin:0;font-size:28px;color:#ffa033}.c,.b{display:grid;grid-template-columns:repeat(3,92px);gap:12px}.b{grid-template-columns:repeat(4,66px)}button{height:92px;border:0;border-radius:22px;background:#6d3bd1;color:#fff;font-size:34px}.b button{height:60px;font-size:22px;background:#f07800}button.on{filter:brightness(1.5)}label{width:300px}input{width:100%;touch-action:auto}</style><h1>TRINCABOT</h1><div class="c"><i></i><button data-m="1,1" aria-label="Adelante">&#9650;</button><i></i><button data-m="-.7,.7" aria-label="Izquierda">&#9664;</button><button data-m="0,0" aria-label="Parar">&#9632;</button><button data-m=".7,-.7" aria-label="Derecha">&#9654;</button><i></i><button data-m="-1,-1" aria-label="Atr&aacute;s">&#9660;</button><i></i></div><label>Velocidad<input id="v" type="range" min="30" max="100" value="%V%"></label><div class="b"><button data-b="1">1</button><button data-b="2">2</button><button data-b="3">3</button><button data-b="4">4</button></div><script>let m=[0,0],t=0,o=0;const S=()=>{if(o)return;o=1;const q=m.map(x=>Math.round(x*v.value));fetch('/m?i='+q[0]+'&d='+q[1]).catch(()=>{}).finally(()=>o=0)};const F=()=>{clearInterval(t);m=[0,0];document.querySelectorAll('.on').forEach(b=>b.classList.remove('on'));o=0;S()};document.querySelectorAll('[data-m]').forEach(b=>{b.onpointerdown=()=>{clearInterval(t);m=b.dataset.m.split(',').map(Number);b.classList.add('on');S();t=setInterval(S,200)};b.onpointerup=b.onpointercancel=b.onpointerleave=()=>{if(b.classList.contains('on'))F()}});document.querySelectorAll('[data-b]').forEach(b=>b.onclick=()=>fetch('/b?n='+b.dataset.b).catch(()=>{}));onblur=F;oncontextmenu=()=>false</script></html>)HTML";

static WebServer servidor(80);
struct TrincaWifiRutas {
  static void inicio() {
    String p = FPSTR(PAGINA);
    p.replace("%V%", String(TrincaWifi._vel));
    servidor.send(200, "text/html; charset=utf-8", p);
  }
  static void mover() {
    int i = servidor.arg("i").toInt(), d = servidor.arg("d").toInt();
    Trincabot.mover(i, d);
    TrincaWifi._anda = i || d;
    TrincaWifi._ultima = millis();
    servidor.send(200, "text/plain", "ok");
  }
  static void boton() {
    int n = servidor.arg("n").toInt();
    servidor.send(200, "text/plain", "ok");
    if (TrincaWifi._f && n >= 1 && n <= 4) TrincaWifi._f(n);
  }
};
inline bool TrincaWifiClase::iniciar(const char *red, const char *clave) {
  if (!clave || strlen(clave) < 8) {
    Serial.println("Trincabot: la clave del WiFi debe tener minimo 8 letras.");
    return false;
  }
  WiFi.mode(WIFI_AP);
  if (!WiFi.softAP(red, clave)) return false;
  servidor.on("/", TrincaWifiRutas::inicio);
  servidor.on("/m", TrincaWifiRutas::mover);
  servidor.on("/b", TrincaWifiRutas::boton);
  servidor.begin();
  Serial.printf("Conectate a la red \"%s\" y abre http://%s\n", red, WiFi.softAPIP().toString().c_str());
  return true;
}
inline void TrincaWifiClase::atender() {
  servidor.handleClient();
  if (_anda && millis() - _ultima > 700) {  // se perdió el celular: el robot se detiene
    _anda = false;
    Trincabot.parar();
  }
}
