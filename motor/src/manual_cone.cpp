// MANUAL del titulo: el juego abre un PDF con url_open. Aqui se ven sus paginas en PNG, <juego>/Manual/<IDIOMA>/01.png...
// (las saca tools/manual.ps1 de los PDF de tu copia; el port no lleva ninguna). 
// Otro hilo cuenta y descomprime la pagina pedida y sus dos vecinas (0,3 s cada una en la Vita); aqui solo se sube la textura.
// Izq/Der o L/R: pagina. X: ampliar a todo el ancho o ver la pagina entera. Arriba/Abajo: desplazar si esta ampliada. O o START: salir.
#include "runtime.h"
#include "gfx.h"
#include "../third_party/stb_image.h"
#include "sysmutex.h"
#include <pthread.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
namespace vs {
void overlayBegin(Game& g); void overlaySize(int& w, int& h);
void overlayRect(float x1, float y1, float x2, float y2, uint32_t bgr, float alpha);
void overlayText(Game& g, double x, double y, const std::string& s, double scale, uint32_t bgr, double alpha);
namespace {
bool gAbierto = false, gEntera = true; int gPag = 0, gTex = -1, gVista = 0, gW = 0, gH = 0, gRep = 0; float gY = 0;
struct Pagina { int n = 0, w = 0, h = 0; unsigned char* px = nullptr; double ms = 0; };
// Compartido con el hilo, siempre con mx() tomado. gVez cambia al abrir y al cerrar: lo que llegue de una vez anterior se tira.
Pagina gCache[3]; std::vector<std::string> gDirs; std::string gDir; int gTotal = -1, gPide = 0, gSent = 1, gVez = 0;
vs::SysMutex& mx() { static vs::SysMutex m; return m; }
vs::SysSema& sema() { static vs::SysSema s; return s; }
double ahora() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
std::string ruta(const std::string& d, int n) { char b[16]; std::snprintf(b, sizeof b, "/%02d.png", n); return d + b; }
bool hay(const std::string& p) { FILE* f = std::fopen(p.c_str(), "rb"); if (f) std::fclose(f); return f != nullptr; }
Pagina* busca(int n) { for (Pagina& p : gCache) if (p.n == n) return &p; return nullptr; }
void vacia(Pagina& p) { if (p.px) stbi_image_free(p.px); p = Pagina(); }
bool cerca(int n) { return n >= 1 && n <= gTotal && std::abs(n - gPide) <= 1; }
// Un trabajo: contar las paginas o descomprimir la que mas falta hace. false = no queda nada
bool trabaja() {
    std::string dir; std::vector<std::string> dirs; int n = 0, vez;
    {
        vs::SysLock lk(mx()); vez = gVez; dir = gDir; if (!gPide) return false;
        if (gTotal < 0) dirs = gDirs;
        else { for (int k : {gPide, gPide + gSent, gPide - gSent}) if (!n && cerca(k) && !busca(k)) n = k; if (!n) return false; }
    }
    if (!n) {
        int t = 0; for (const std::string& d : dirs) { dir = d; t = 0; while (t < 99 && hay(ruta(d, t + 1))) t++; if (t) break; }
        vs::SysLock lk(mx()); if (vez == gVez) { gDir = dir; gTotal = t; } return true;
    }
    Pagina p; p.n = n; int c; const double t0 = ahora(); p.px = stbi_load(ruta(dir, n).c_str(), &p.w, &p.h, &c, 4); p.ms = ahora() - t0;
    vs::SysLock lk(mx());
    if (vez != gVez || !cerca(n)) { vacia(p); return true; }
    for (Pagina& q : gCache) if (!cerca(q.n)) { vacia(q); q = p; return true; }
    vacia(p); return true;
}
void* hilo(void*) { vs::pinThisThread(0x40000 /* nucleo 2 */, 0x80000 /* nucleo 3 */); for (;;) { sema().wait(); while (trabaja()) {} } return nullptr; }
void pide(int n) {
    static bool intentado = false, hecho = false;
    { vs::SysLock lk(mx()); gSent = n < gPag ? -1 : 1; gPide = gPag = n; }
    if (!intentado) {
        intentado = true; sema(); pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstacksize(&at, 256 * 1024);
        pthread_t th; hecho = pthread_create(&th, &at, hilo, nullptr) == 0; pthread_attr_destroy(&at); if (hecho) pthread_detach(th);
        else logf("[manual] sin hilo: las paginas se cargan en el principal\n");
    }
    if (hecho) sema().post(); else while (trabaja()) {}
}
void suelta() { if (gTex != -1) gfx::freeDynamic(gTex); gTex = -1; gVista = 0; }
// Si la pagina pedida ya esta lista, pasa a ser la que se ve. Devuelve cuantas hay (-1: aun contando)
int muestra() {
    vs::SysLock lk(mx()); static int vez = -1;
    if (gTotal >= 0 && vez != gVez) { vez = gVez; logf("[manual] %s: %d paginas\n", gDir.c_str(), gTotal); }
    Pagina* p = gVista != gPag ? busca(gPag) : nullptr;
    if (p) {
        suelta(); gVista = gPag; gY = 0; const double t0 = ahora();
        if (p->px) { gW = p->w; gH = p->h; gTex = gfx::createDynamic(p->px, gW, gH, true); }
        logf(gTex == -1 ? "[manual] no se pudo cargar la pagina %d\n" : "[manual] pagina %d: descomprimir %.0f ms (otro hilo), subir %.1f ms\n", gPag, p->ms, ahora() - t0);
    }
    return gTotal;
}
void cierra() { suelta(); gAbierto = false; vs::SysLock lk(mx()); gVez++; gPide = 0; for (Pagina& p : gCache) vacia(p); }
}
void manualAbrir(Game& g, const std::string& url) {
    size_t p = url.find("Manual_2_"); if (p == std::string::npos) return;
    std::string idi = url.substr(p + 9); idi = idi.substr(0, idi.find('.'));
    {
        vs::SysLock lk(mx()); gVez++; gTotal = -1; gDirs.clear(); for (Pagina& q : gCache) vacia(q);
        for (const std::string& i : {idi, std::string("ENG")}) gDirs.push_back(g.gameDir + "/Manual/" + i);
    }
    suelta(); gAbierto = true; gEntera = true; gRep = 0; gPag = 0; gY = 0; pide(1);
}
// Antes del paso del juego: con el manual abierto, el mando es suyo y el titulo no recibe nada
void manualPaso(Game& g) {
    if (!gAbierto) return;
    const int total = muestra(); auto& in = g.in; auto pul = [&](int b, int k) { return in.gpPressed[b] || in.pressed[k]; };
    const bool izq = in.gpBtn[14] || in.down[37] || in.gpAxis[0] < -0.6f, der = in.gpBtn[15] || in.down[39] || in.gpAxis[0] > 0.6f;
    int d = 0;
    if (izq != der) { if (gRep == 0 || (gRep > 30 && gRep % 15 == 0 && gVista == gPag)) d = der ? 1 : -1; gRep++; } else gRep = 0;
    if (in.gpPressed[4]) d = -1; if (in.gpPressed[5]) d = 1;
    if (total > 0 && d && gPag + d >= 1 && gPag + d <= total) { pide(gPag + d); muestra(); }
    float v = in.gpBtn[12] || in.down[38] ? -8.f : in.gpBtn[13] || in.down[40] ? 8.f : 0.f;
    if (std::fabs(in.gpAxis[1]) > 0.25f) v = in.gpAxis[1] * 10;
    if (std::fabs(in.gpAxis[3]) > 0.25f) v = in.gpAxis[3] * 10;
    gY += v;   // el tope se pone al dibujar, segun el tamano de la ventana
    if (pul(0, 90)) { gEntera = !gEntera; gY = 0; }
    if (pul(1, 27) || pul(8, 13) || in.gpPressed[9]) cierra();
    for (int b = 0; b < 32; b++) in.gpBtn[b] = in.gpPressed[b] = in.gpReleased[b] = false;
    for (float& a : in.gpAxis) a = 0;
    for (int k = 0; k < 256; k++) in.down[k] = in.pressed[k] = in.released[k] = false;
}
void manualDibujar(Game& g) {
    if (!gAbierto) return;
    int total; { vs::SysLock lk(mx()); total = gTotal; }
    if (gTex == -1 && total && !gVista) return;   // la primera pagina se esta preparando: sigue el titulo a la vista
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
