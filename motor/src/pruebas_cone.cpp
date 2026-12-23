// Pruebas: save/pruebas.txt (o pruebas_loquesea.txt) lleva al heroe a una zona concreta. Sin ese archivo no hace nada.
// Una orden por linea, "FRAME orden argumentos":
//   ir jefe1 | ir jefe2 | ir tienda N | ir X Y Z   cambia de sala como lo hace una escalera del juego (N: la N-esima tienda)
//   recorre N [K]    a partir de ahi, una sala distinta cada N frames, cortando la entrada del jefe (los 6 pisos enteros), empezando por la sala K
//   lleva X Y        coloca al heroe
//   junto OBJETO     coloca al heroe debajo del primer OBJETO, mirandolo
//   pon OBJETO VAR[INDICE] VALOR    cambia una variable en todas las instancias
//   script NOMBRE    llama a un script del juego desde o_game
//   crea OBJETO X Y  |  sala NOMBRE  |  vida 0/1 (vida llena en cada frame)  |  info N (estado cada N frames)
//   foto             (Vita y Vita3K) guarda la imagen de ese frame en save/foto_FRAME.bmp
#include "runtime.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
namespace vs {
extern uint64_t gGeomEpoch; void geomTouchObj(int obj); std::string testFilePath(const std::string& dir, const std::string& base);
bool gFoto = false;   // la hace main_vita antes de presentar el frame
namespace {
struct Orden { int f; char q[16]; std::string a, b, c; };
std::vector<Orden> gO; int gRec = 0, gRecT = 0, gRecN = 0, gInfo = 0; bool gVida = false;
int objN(Game& g, const std::string& n) { for (size_t k = 0; k < g.d.objects.size(); k++) if (g.d.objects[k].name == n) return (int)k; return -1; }
int varN(Game& g, const std::string& n) { for (size_t k = 0; k < g.d.varNames.size(); k++) if (g.d.varNames[k] == n) return (int)k; return -1; }
Instance* uno(Game& g, const char* n) { int o = objN(g, n); if (o < 0) return nullptr; for (Instance* i : g.instancesOf(o)) if (i->alive) return i; return nullptr; }
double lee(Game& g, Instance* i, const char* v) { int k = varN(g, v); const Value* p = i && k >= 0 ? i->vars.get(k) : nullptr; return p ? p->num() : -1; }
void escribe(Game& g, Instance* i, const std::string& v, double x) {
    size_t c = v.find('['); int k = varN(g, v.substr(0, c)); if (k < 0) { logf("[prueba] no existe la variable %s\n", v.c_str()); return; }
    if (c != std::string::npos) { if (Value* p = i->vars.get(k)) p->set(0, std::atoi(v.c_str() + c + 1), Value(x)); }
    else if (g.varBuiltin[k]) g.setBuiltin(g.varBuiltin[k], i, -1, Value(x)); else i->vars[k] = Value(x);
}
void mueve(Instance* i, double x, double y) { i->x = (float)x; i->y = (float)y; i->bbc.m = -2; geomTouchObj(i->obj); gGeomEpoch++; }
void script(Game& g, Instance* s, const char* n) {
    auto it = g.d.scriptByName.find(std::string("gml_Script_") + n); if (it == g.d.scriptByName.end()) it = g.d.scriptByName.find(n);
    if (it == g.d.scriptByName.end()) { logf("[prueba] no existe %s\n", n); return; }
    Ctx c; c.self = c.other = s; g.runScript((int)it->second, c, nullptr, 0);
}
void irA(Game& g, Instance* o, int x, int y, int z) {
    script(g, o, "room_check_status"); escribe(g, o, "xx", x); escribe(g, o, "yy", y); escribe(g, o, "zz", z); escribe(g, o, "new_room_side", 5); script(g, o, "room_change");
}
bool tienda(Game& g, Instance* o, int n, int& x, int& y, int& z) {
    static BuiltinFn gr = builtinRegistry().at("ds_grid_get"); int k = varN(g, "level_shopkeeper"); Value* v = k >= 0 ? o->vars.get(k) : nullptr; if (!v) return false; Ctx c; c.self = c.other = o;
    for (z = 1; z <= 6; z++) for (x = 1; x <= 6; x++) for (y = 1; y <= 6; y++) { Value a[3] = {v->get(0, z), Value((double)(x - 1)), Value((double)(y - 1))}; if (gr(g, c, a, 3).toString() != "0" && n-- == 0) return true; }
    return false;
}
void haz(Game& g, const Orden& o) {
    const std::string q = o.q; Instance *J = uno(g, "o_game"), *H = uno(g, "o_hero"); const double B = std::atof(o.b.c_str()), C = std::atof(o.c.c_str());
    logf("[prueba] f%d %s %s %s %s\n", g.frame, o.q, o.a.c_str(), o.b.c_str(), o.c.c_str());
    if (q == "ir" && J) {
        int x = std::atoi(o.a.c_str()), y = (int)B, z = (int)C;
        if (o.a == "jefe1") { x = (int)lee(g, J, "boss1_x") + 1; y = (int)lee(g, J, "boss1_y") + 1; z = (int)lee(g, J, "boss_floor"); }
        else if (o.a == "jefe2") { x = (int)lee(g, J, "boss2_x") + 1; y = (int)lee(g, J, "boss2_y") + 1; z = (int)lee(g, J, "boss2_floor"); }
        else if (o.a == "tienda" && !tienda(g, J, (int)B, x, y, z)) { logf("[prueba] no hay tienda %d\n", (int)B); return; }
        irA(g, J, x, y, z); logf("[prueba] sala %d,%d piso %d\n", x, y, z);
    } else if (q == "recorre") { gRec = std::atoi(o.a.c_str()); gRecT = 0; gRecN = std::atoi(o.b.c_str()); }
    else if (q == "lleva" && H) mueve(H, std::atof(o.a.c_str()), B);
    else if (q == "junto" && H) { if (Instance* t = uno(g, o.a.c_str())) { const double dy = o.c.empty() ? 16 : C; if (dy == 0) { mueve(H, t->x + B, t->y); return; }   // justo encima (tenderos)
        bool sube = t->y + dy <= 138;   // si no cabe debajo, encima
        mueve(H, std::min(138.0, std::max(38.0, t->x + (o.b.empty() ? 0 : B))), std::max(38.0, sube ? t->y + dy : t->y - 14)); escribe(g, H, "dir", sube ? 1 : 3); } else logf("[prueba] no hay %s\n", o.a.c_str()); }
    else if (q == "pon") { int k = objN(g, o.a), n = 0; if (k >= 0) { std::vector<Instance*> L = g.instancesOf(k); for (Instance* i : L) if (i->alive) { escribe(g, i, o.b, C); n++; } } logf("[prueba] %d instancias\n", n); }
    else if (q == "crea") { int k = objN(g, o.a); if (k >= 0) g.createInstance(B, C, k); }
    else if (q == "sala") { for (size_t r = 0; r < g.d.rooms.size(); r++) if (g.d.rooms[r].name == o.a) g.pendingRoom = (int)r; }
    else if (q == "script" && J) script(g, J, o.a.c_str());
    else if (q == "vida") gVida = std::atoi(o.a.c_str()) != 0;
    else if (q == "foto") gFoto = true;
    else if (q == "info") gInfo = std::atoi(o.a.c_str());
    else logf("[prueba] sin hacer\n");
}
}
void pruebasCone(Game& g, const std::string& dir) {
    static bool leido = false;
    if (!leido) {
        leido = true; const std::string p = testFilePath(dir, "pruebas.txt"); FILE* f = p.empty() ? nullptr : std::fopen(p.c_str(), "r"); char l[200];
        if (f) { while (std::fgets(l, sizeof l, f)) { Orden o; char a[64] = "", b[64] = "", c[64] = ""; if (std::sscanf(l, "%d %15s %63s %63s %63s", &o.f, o.q, a, b, c) >= 2) { o.a = a; o.b = b; o.c = c; gO.push_back(o); } } std::fclose(f); logf("[prueba] %d ordenes\n", (int)gO.size()); }
    }
    if (gO.empty()) return;
    for (auto& o : gO) if (o.f == g.frame) haz(g, o);
    if (gVida) if (Instance* H = uno(g, "o_hero")) { escribe(g, H, "hp", lee(g, H, "hp_max")); escribe(g, H, "mp", lee(g, H, "mp_max")); }
    if (gRec > 0 && ++gRecT % gRec == 1) if (Instance* J = uno(g, "o_game")) {
        if (gRecN >= 216) { logf("[prueba] recorridas las 216 salas\n"); gRec = 0; }
        else { int k = gRecN++; escribe(g, J, "boss_fight", 0); irA(g, J, k % 6 + 1, k / 6 % 6 + 1, k / 36 + 1); if (Instance* H = uno(g, "o_hero")) mueve(H, 88, 104); }
    }
    if (gInfo > 0 && g.frame % gInfo == 0) {
        Instance *J = uno(g, "o_game"), *H = uno(g, "o_hero"); int E = objN(g, "o_enemy"), n = 0; std::string s;
        if (E >= 0) for (Instance* i : g.instancesOf(E)) if (i->alive && n++ < 4) { char t[80]; std::snprintf(t, sizeof t, " %s(%.0f,%.0f vida %.1f)", g.d.objects[i->obj].name.c_str(), (double)i->x, (double)i->y, lee(g, i, "hp")); s += t; }
        logf("[prueba] f%d %s sala %.0f,%.0f piso %.0f heroe %.0f,%.0f vida %.1f dinero %.0f tienda %.0f enemigos %d%s\n", g.frame, g.d.rooms[g.room].name.c_str(), lee(g, J, "xx"), lee(g, J, "yy"), lee(g, J, "zz"),
             H ? (double)H->x : -1, H ? (double)H->y : -1, lee(g, H, "hp"), lee(g, J, "money"), lee(g, J, "shopmode"), n, s.c_str());
    }
}
} // namespace vs
