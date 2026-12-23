// MANUAL del titulo: el juego abre un PDF con url_open. Aqui se ven sus paginas en PNG, <juego>/Manual/<IDIOMA>/01.png...
// (las saca tools/manual.ps1 de los PDF de tu copia; el port no lleva ninguna). Una sola pagina en memoria a la vez.
// Izq/Der o L/R: pagina. X: ampliar a todo el ancho o ver la pagina entera. Arriba/Abajo: desplazar si esta ampliada. O o START: salir.
#include "runtime.h"
#include "gfx.h"
#include "../third_party/stb_image.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
namespace vs {
void overlayBegin(Game& g); void overlaySize(int& w, int& h);
void overlayRect(float x1, float y1, float x2, float y2, uint32_t bgr, float alpha);
void overlayText(Game& g, double x, double y, const std::string& s, double scale, uint32_t bgr, double alpha);
namespace {
bool gAbierto = false, gEntera = true; std::string gDir; int gTotal = 0, gPag = 0, gTex = -1, gW = 0, gH = 0, gRep = 0; float gY = 0;
std::string ruta(int n) { char b[16]; std::snprintf(b, sizeof b, "/%02d.png", n); return gDir + b; }
bool hay(const std::string& p) { FILE* f = std::fopen(p.c_str(), "rb"); if (f) std::fclose(f); return f != nullptr; }
void suelta() { if (gTex != -1) gfx::freeDynamic(gTex); gTex = -1; }
void carga(int n) {
    suelta(); gPag = n; gY = 0; int c; unsigned char* px = stbi_load(ruta(n).c_str(), &gW, &gH, &c, 4);
    if (px) { gTex = gfx::createDynamic(px, gW, gH, true); stbi_image_free(px); }
    if (gTex == -1) logf("[manual] no se pudo cargar %s\n", ruta(n).c_str());
}
}
void manualAbrir(Game& g, const std::string& url) {
    size_t p = url.find("Manual_2_"); if (p == std::string::npos) return;
    std::string idi = url.substr(p + 9); idi = idi.substr(0, idi.find('.'));
    for (const std::string& i : {idi, std::string("ENG")}) {
        gDir = g.gameDir + "/Manual/" + i; gTotal = 0; while (gTotal < 99 && hay(ruta(gTotal + 1))) gTotal++;
        if (gTotal) break;
    }
    gAbierto = true; gEntera = true; gRep = 0; logf("[manual] %s: %d paginas\n", gDir.c_str(), gTotal); if (gTotal) carga(1);
}
// Antes del paso del juego: con el manual abierto, el mando es suyo y el titulo no recibe nada
void manualPaso(Game& g) {
    if (!gAbierto) return;
    auto& in = g.in; auto pul = [&](int b, int k) { return in.gpPressed[b] || in.pressed[k]; };
    const bool izq = in.gpBtn[14] || in.down[37] || in.gpAxis[0] < -0.6f, der = in.gpBtn[15] || in.down[39] || in.gpAxis[0] > 0.6f;
    int d = 0;
    if (izq != der) { if (gRep == 0 || (gRep > 30 && gRep % 15 == 0)) d = der ? 1 : -1; gRep++; } else gRep = 0;
    if (in.gpPressed[4]) d = -1; if (in.gpPressed[5]) d = 1;
    if (gTotal && d && gPag + d >= 1 && gPag + d <= gTotal) carga(gPag + d);
    float v = in.gpBtn[12] || in.down[38] ? -8.f : in.gpBtn[13] || in.down[40] ? 8.f : 0.f;
    if (std::fabs(in.gpAxis[1]) > 0.25f) v = in.gpAxis[1] * 10;
    if (std::fabs(in.gpAxis[3]) > 0.25f) v = in.gpAxis[3] * 10;
    gY += v;   // el tope se pone al dibujar, segun el tamano de la ventana
    if (pul(0, 90)) { gEntera = !gEntera; gY = 0; }
    if (pul(1, 27) || pul(8, 13) || in.gpPressed[9]) { suelta(); gAbierto = false; }
    for (int b = 0; b < 32; b++) in.gpBtn[b] = in.gpPressed[b] = in.gpReleased[b] = false;
    for (float& a : in.gpAxis) a = 0;
    for (int k = 0; k < 256; k++) in.down[k] = in.pressed[k] = in.released[k] = false;
}
void manualDibujar(Game& g) {
    if (!gAbierto) return;
    overlayBegin(g); int W, H; overlaySize(W, H); overlayRect(0, 0, (float)W, (float)H, 0, 1);
    if (gTex == -1) {
        const char* t[] = {"Faltan las páginas del manual.", "Sácalas de tu copia del juego:", "tools/manual.ps1 (ver README)", "",
                           "Manual pages not found.", "Create them from your copy:", "tools/manual.ps1 (see README)"};
        for (int k = 0; k < 7; k++) overlayText(g, 40, 120 + k * 40, t[k], 0.45, 0xFFFFFF, 1);
        return;
    }
    const float e = gEntera ? std::min((float)W / gW, (float)H / gH) : (float)W / gW, w = gW * e, h = gH * e;
    gY = std::max(0.f, std::min(gY, std::max(0.f, h - H)));
    const float x = (W - w) / 2, y = h < H ? (H - h) / 2 : -std::floor(gY);
    float xy[8] = {x, y, x + w, y, x + w, y + h, x, y + h}, uv[8] = {0, 0, (float)gW, 0, (float)gW, (float)gH, 0, (float)gH};
    uint32_t cc[4] = {0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF}; gfx::quad(gTex, xy, uv, cc, 1);
    if (h > H) { const float a = H * (H / h), t = (H - a) * gY / (h - H); overlayRect(W - 5.f, t, W - 1.f, t + a, 0x808080, 0.8f); }
}
}
