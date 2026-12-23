// Funciones integradas de GameMaker 2.3 a 2022.8 que usa Castle of no Escape 2 y que el motor no tenia.
#include "runtime.h"
#include "gfx.h"
#include "audio.h"
#include "bgio.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <ctime>
#include <deque>
#include <dirent.h>
#include <fstream>
#include <sys/stat.h>
namespace vs {
extern uint64_t gGeomEpoch; void geomTouchObj(int obj); extern int gGuiW, gGuiH, gWinW, gWinH;
double gGuiX = 0, gGuiY = 0;   // display_set_gui_maximise: desplazamiento de la capa GUI
int gAsyncMap = -1;            // async_load
static const double NOONE = -4;
#define NADA(f) VS_FN(f) { return Value(); }
#define CERO(f) VS_FN(f) { return Value(0.0); }
#define ALIAS(nuevo, viejo) VS_FN(nuevo) { static BuiltinFn f = builtinRegistry()[#viejo]; return f ? f(g, c, a, n) : Value(); }

// ---- lenguaje
VS_FN(method) { return a[1]; }
static BuiltinReg regOther("@@Other@@", [](Game&, Ctx& c, Value*, int) -> Value { return Value(c.other && c.other->alive && c.other->id >= 100000 ? (double)c.other->id : -2.0); });
VS_FN(is_real) { return Value(a[0].isReal()); }
VS_FN(int64) { return Value(std::trunc(a[0].num())); }
VS_FN(array_get) { return a[0].get(0, a[1].ival()); }
static int varDe(Game& g, const std::string& s) {
    static std::unordered_map<std::string, int> m; if (m.empty()) for (size_t k = 0; k < g.d.varNames.size(); k++) m.emplace(g.d.varNames[k], (int)k);
    auto it = m.find(s); return it == m.end() ? -1 : it->second;
}
// Un nombre que no sale en el codigo no lo puede leer nadie salvo con estas mismas funciones: se guarda aparte
static std::unordered_map<std::string, Value> gGlobSueltas;
VS_FN(variable_global_set) { const std::string s = a[0].toString(); int k = varDe(g, s); if (k >= 0) g.globals[k] = a[1]; else gGlobSueltas[s] = a[1]; return Value(); }
VS_FN(variable_global_exists) { const std::string s = a[0].toString(); int k = varDe(g, s); return Value(k >= 0 ? g.globals.count(k) != 0 : gGlobSueltas.count(s) != 0); }
static Instance* insDe(Game& g, Ctx& c, const Value& v) { Instance* r = nullptr; g.eachTarget(v.num(), c, [&](Instance* i) { r = i; return true; }); return r; }
VS_FN(variable_instance_exists) {
    Instance* i = insDe(g, c, a[0]); int k = varDe(g, a[1].toString()); if (!i || k < 0) return Value(0.0);
    return Value(g.varBuiltin[k] != 0 || i->vars.count(k));
}
VS_FN(variable_instance_get) {
    Instance* i = insDe(g, c, a[0]); int k = varDe(g, a[1].toString()); if (!i || k < 0) return Value::undef(); Value r;
    if (g.varBuiltin[k]) { g.getBuiltin(g.varBuiltin[k], i, -1, r); return r; }
    const Value* p = i->vars.get(k); return p ? *p : Value::undef();
}
VS_FN(variable_instance_set) {
    Instance* i = insDe(g, c, a[0]); int k = varDe(g, a[1].toString()); if (!i) return Value();
    if (k < 0) { g.warnOnce("variable_instance_set: " + a[1].toString()); return Value(); }
    if (g.varBuiltin[k]) g.setBuiltin(g.varBuiltin[k], i, -1, a[2]); else i->vars[k] = a[2];
    return Value();
}
VS_FN(instance_id_get) { Value r; g.getBuiltin(BV_INSTANCE_ID, c.self, a[0].ival(), r); return r; }

// ---- texto
VS_FN(string_replace_all) {
    std::string s = a[0].toString(), b = a[1].toString(), q = a[2].toString(), r; if (b.empty()) return Value::str(s);
    size_t p = 0, k; while ((k = s.find(b, p)) != std::string::npos) { r.append(s, p, k - p); r += q; p = k + b.size(); }
    r.append(s, p, std::string::npos); return Value::str(std::move(r));
}
VS_FN(string_lettersdigits) { std::string r; for (char ch : a[0].toString()) if ((ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) r += ch; return Value::str(r); }
VS_FN(filename_ext) { std::string s = a[0].toString(); size_t p = s.find_last_of("./\\"); return Value::str(p != std::string::npos && s[p] == '.' ? s.substr(p) : ""); }

// ---- sistema
VS_FN(show_message_async) { logf("[mensaje] %s\n", a[0].toString().c_str()); return Value(); }
CERO(show_question) CERO(get_integer) VS_FN(get_open_filename) { return Value::str(""); } NADA(game_load)
VS_FN(parameter_count) { return Value(1.0); } VS_FN(parameter_string) { return Value::str(""); }
VS_FN(os_get_info) { return Value(-1.0); } VS_FN(os_get_config) { return Value::str("Default"); }
VS_FN(random_get_seed) { return Value(g.det ? (double)g.detSeed : (double)((uint32_t)std::time(nullptr) & 0x7FFFFFFF)); }
VS_FN(game_set_speed) { double v = a[0].num(); if (a[1].ival() == 1 && v > 0) v = 1e6 / v; if (v >= 1) g.roomSpeed = (int)std::lround(v); return Value(); }   // 0 fps, 1 microsegundos
VS_FN(io_clear) { for (int k = 0; k < 256; k++) g.in.pressed[k] = g.in.released[k] = false; for (int k = 0; k < 32; k++) g.in.gpPressed[k] = g.in.gpReleased[k] = false; return Value(); }
VS_FN(keyboard_check_direct) { int k = a[0].ival(); return Value(k >= 0 && k < 256 && g.in.phys[k]); }
VS_FN(gamepad_is_supported) { return Value(1.0); } VS_FN(gamepad_button_count) { return Value(16.0); } VS_FN(gamepad_axis_count) { return Value(4.0); }
CERO(virtual_key_add) NADA(virtual_key_show)
static std::tm fecha(double d) {   // dias desde el 30-12-1899
    std::time_t t = (std::time_t)std::floor((d - 25569.0) * 86400.0 + 0.5); std::tm r{}; if (std::tm* q = std::gmtime(&t)) r = *q; return r;
}
VS_FN(date_get_month) { return Value((double)(fecha(a[0].num()).tm_mon + 1)); }
VS_FN(date_get_day) { return Value((double)fecha(a[0].num()).tm_mday); }
VS_FN(date_get_week) { return Value((double)(fecha(a[0].num()).tm_yday / 7 + 1)); }

// ---- otras plataformas
NADA(steam_update) NADA(steam_clear_achievement) NADA(uwp_suspend) CERO(uwp_is_suspending)
VS_FN(psn_name_for_pad) { return Value::str(""); } NADA(psn_init_trophy) NADA(psn_init_np_libs) CERO(psn_check_np_availability) NADA(psn_unlock_trophy) NADA(psn_tick_error_dialog)
CERO(psn_post_leaderboard_score) NADA(psn_load_modules) CERO(psn_get_leaderboard_score_range) CERO(psn_get_leaderboard_score) CERO(psn_get_friends_scores)

// ---- archivos
static std::string limpia(std::string s) {   // barras del reves y repetidas
    std::string r; for (char ch : s) { if (ch == '\\') ch = '/'; if (ch == '/' && (r.empty() || r.back() == '/')) continue; r += ch; } return r;
}
static std::vector<std::string> gBusca; static size_t gBuscaN = 0;
VS_FN(file_find_first) {
    std::string m = limpia(a[0].toString()); size_t p = m.rfind('/'); std::string dir = p == std::string::npos ? "" : m.substr(0, p), pat = p == std::string::npos ? m : m.substr(p + 1);
    std::string ext = pat.size() > 1 && pat[0] == '*' ? pat.substr(1) : ""; if (ext == ".*") ext.clear();
    gBusca.clear(); gBuscaN = 0;
    if (DIR* d = opendir((g.gameDir + "/" + dir).c_str())) {
        while (dirent* e = readdir(d)) {
            std::string s = e->d_name; if (s[0] == '.') continue;
            if (s.size() < ext.size() || s.compare(s.size() - ext.size(), std::string::npos, ext)) continue;
#ifdef __vita__
            if (SCE_S_ISDIR(e->d_stat.st_mode)) continue;   // sin stat(): son 270 archivos en la tarjeta
#else
            struct stat st; if (stat((g.gameDir + "/" + dir + "/" + s).c_str(), &st) || S_ISDIR(st.st_mode)) continue;
#endif
            gBusca.push_back(s);
        }
        closedir(d);
    }
    // NTFS da los nombres ordenados sin distinguir mayusculas: el juego elige las salas por numero de orden
    auto may = [](const std::string& s) { std::string r = s; for (char& ch : r) if (ch >= 'a' && ch <= 'z') ch -= 32; return r; };
    std::sort(gBusca.begin(), gBusca.end(), [&](const std::string& x, const std::string& y) { return may(x) < may(y); });
    logf("[archivos] %s: %d\n", m.c_str(), (int)gBusca.size());
    return Value::str(gBusca.empty() ? "" : gBusca[gBuscaN++]);
}
VS_FN(file_find_next) { return Value::str(gBuscaN < gBusca.size() ? gBusca[gBuscaN++] : ""); }
VS_FN(file_find_close) { gBusca.clear(); gBuscaN = 0; return Value(); }
VS_FN(file_copy) {
    std::string s; if (!bgio::read(g.savePath(limpia(a[0].toString())), s) || s.empty()) { std::ifstream f(g.gameDir + "/" + limpia(a[0].toString()), std::ios::binary); if (!f) return Value(0.0); s.assign(std::istreambuf_iterator<char>(f), {}); }
    bgio::write(g.savePath(limpia(a[1].toString())), std::move(s)); return Value(1.0);
}
VS_FN(directory_exists) { struct stat st; return Value(!stat(g.savePath(limpia(a[0].toString())).c_str(), &st) && S_ISDIR(st.st_mode)); }
static void carpeta(const std::string& p) {
#ifdef _WIN32
    mkdir(p.c_str());
#else
    mkdir(p.c_str(), 0777);
#endif
}
VS_FN(directory_create) { carpeta(g.savePath(limpia(a[0].toString()))); return Value(); }

// ---- buffers (solo de texto) y guardado asincrono: el juego guarda y carga asi las partidas y los ajustes
struct Buf { bool vivo = false; std::string d; size_t pos = 0; };
static std::vector<Buf> gBuf; static Buf* B(const Value& v) { int k = v.ival(); return k >= 0 && k < (int)gBuf.size() && gBuf[k].vivo ? &gBuf[k] : nullptr; }
VS_FN(buffer_create) { size_t k = 0; while (k < gBuf.size() && gBuf[k].vivo) k++; if (k == gBuf.size()) gBuf.emplace_back(); gBuf[k] = Buf(); gBuf[k].vivo = true; return Value((double)k); }
VS_FN(buffer_delete) { if (Buf* b = B(a[0])) *b = Buf(); return Value(); }
VS_FN(buffer_get_size) { Buf* b = B(a[0]); return Value(b ? (double)b->d.size() : 0.0); }
VS_FN(buffer_write) {   // buffer_string: acaba en cero
    Buf* b = B(a[0]); if (!b) return Value(-1.0); if (a[1].ival() != 11) g.warnOnce("buffer_write: tipo sin hacer");
    std::string s = a[2].toString(); s += '\0'; if (b->pos + s.size() > b->d.size()) b->d.resize(b->pos + s.size()); b->d.replace(b->pos, s.size(), s); b->pos += s.size(); return Value(0.0);
}
VS_FN(buffer_read) {
    Buf* b = B(a[0]); if (!b) return Value(); if (a[1].ival() != 11) g.warnOnce("buffer_read: tipo sin hacer");
    size_t e = b->d.find('\0', b->pos); std::string s = b->pos < b->d.size() ? b->d.substr(b->pos, e == std::string::npos ? e : e - b->pos) : ""; b->pos = e == std::string::npos ? b->d.size() : e + 1; return Value::str(std::move(s));
}
struct Orden { int id; bool guarda; int buf; std::string arch; std::string dat; };
static std::vector<Orden> gGrupo, gCola; static std::string gGrupoDir; static bool gEnGrupo = false; static int gAsyncId = 0;
VS_FN(buffer_async_group_begin) { gEnGrupo = true; gGrupoDir = limpia(a[0].toString()); gGrupo.clear(); return Value(); }
NADA(buffer_async_group_option)
static int apunta(Game& g, Orden o) { if (gEnGrupo) { gGrupo.push_back(std::move(o)); return 0; } o.id = gAsyncId++; gCola.push_back(std::move(o)); (void)g; return gAsyncId - 1; }
VS_FN(buffer_save_async) {
    Buf* b = B(a[0]); if (!b) return Value(-1.0); size_t p = (size_t)std::max(0, a[2].ival()); int t = a[3].ival();
    std::string dat = p < b->d.size() ? b->d.substr(p, t < 0 ? std::string::npos : (size_t)t) : ""; return Value((double)apunta(g, {0, true, a[0].ival(), limpia(a[1].toString()), dat}));
}
VS_FN(buffer_load_async) { return Value((double)apunta(g, {0, false, a[0].ival(), limpia(a[1].toString()), ""})); }
VS_FN(buffer_async_group_end) {
    int id = gAsyncId++; gEnGrupo = false; for (auto& o : gGrupo) { o.id = id; if (!gGrupoDir.empty()) o.arch = gGrupoDir + "/" + o.arch; gCola.push_back(std::move(o)); } gGrupo.clear(); return Value((double)id);
}
void coneAsync(Game& g) {   // al empezar cada paso: hace lo pedido en el anterior y avisa con el evento Async - Save/Load
    if (gCola.empty()) return;
    static BuiltinFn crea = builtinRegistry()["ds_map_create"], borra = builtinRegistry()["ds_map_destroy"];
    std::vector<Orden> q; q.swap(gCola);
    for (size_t k = 0; k < q.size(); k++) {
        Orden& o = q[k]; bool ok = true; const std::string ruta = g.savePath(o.arch);
        if (o.guarda) { size_t p = o.arch.rfind('/'); if (p != std::string::npos) carpeta(g.savePath(o.arch.substr(0, p))); bgio::write(ruta, o.dat); }
        else { std::string s; ok = bgio::read(ruta, s); Buf* b = B(Value((double)o.buf)); if (ok && b) { b->d = std::move(s); b->pos = 0; } }
        logf("[async] %s %s: %s\n", o.guarda ? "guardar" : "cargar", o.arch.c_str(), ok ? "bien" : "error");
        if (k + 1 < q.size() && q[k + 1].id == o.id) continue;   // un aviso por grupo
        Ctx c; Value m = crea(g, c, nullptr, 0); gAsyncMap = m.ival(); auto& M = *g.dsMaps[gAsyncMap];
        M["id"] = Value((double)o.id); M["status"] = Value(ok ? 0.0 : -1.0); M["error"] = Value(ok ? 0.0 : 1002.0);
        for (Instance* i : g.orderedAlive()) if (i->alive) g.fireEvent(i, EV_OTHER, 72);
        borra(g, c, &m, 1); gAsyncMap = -1;
    }
}

// ---- movimiento y choques
static bool choca(Game& g, Instance* s, double x, double y, bool todos) {
    const float ox = s->x, oy = s->y; s->x = (float)x; s->y = (float)y; s->bbc.m = -2; bool r = false;
    if (g.maskOf(s) >= 0) for (auto& p : g.insts) { Instance* i = p.get(); if (i != s && i->alive && i->active && (todos || i->solid) && g.maskOf(i) >= 0 && g.instancesCollide(s, i)) { r = true; break; } }
    s->x = ox; s->y = oy; s->bbc.m = -2; return r;
}
static void mover(Instance* s, double x, double y) { s->x = (float)x; s->y = (float)y; geomTouchObj(s->obj); gGeomEpoch++; }
VS_FN(place_free) { return Value(!c.self || !choca(g, c.self, a[0].num(), a[1].num(), false)); }
static Value contacto(Game& g, Ctx& c, Value* a, bool todos, bool salir) {   // salir: move_outside_*, hasta dejar de chocar
    Instance* s = c.self; if (!s) return Value(); double r = a[0].num() * M_PI / 180, dx = std::cos(r), dy = -std::sin(r); int m = a[1].ival(); if (m <= 0) m = 1000;
    if (salir) { for (int k = 0; k < m && choca(g, s, s->x, s->y, todos); k++) mover(s, s->x + dx, s->y + dy); return Value(); }
    if (choca(g, s, s->x, s->y, todos)) return Value();
    for (int k = 0; k < m; k++) { double x = s->x + dx, y = s->y + dy; if (choca(g, s, x, y, todos)) break; mover(s, x, y); }
    return Value();
}
VS_FN(move_contact_all) { return contacto(g, c, a, true, false); }
VS_FN(move_outside_solid) { return contacto(g, c, a, false, true); }
static Value rebote(Game& g, Instance* s, bool avanzado, bool todos) {
    if (!s) return Value();
    if (choca(g, s, s->x, s->y, todos)) mover(s, s->xprev, s->yprev);
    if (avanzado) {   // direcciones libres a cada lado, de 10 en 10 grados: su media es la normal de la pared
        const double ini = std::nearbyint(s->direction / 10) * 10; double iz = ini, de = ini;
        auto libre = [&](double d) { double r = d * M_PI / 180; return !choca(g, s, s->x + std::cos(r) * s->speed, s->y - std::sin(r) * s->speed, todos); };
        for (int k = 0; k < 36; k++) { iz -= 10; if (libre(iz)) break; }
        for (int k = 0; k < 36; k++) { de += 10; if (libre(de)) break; }
        double d = std::fmod(iz + de - s->direction + 180, 360); if (d < 0) d += 360; s->setDirection((float)d); return Value();
    }
    const bool h = choca(g, s, s->x + s->hspeed, s->y, todos), v = choca(g, s, s->x, s->y + s->vspeed, todos), dos = choca(g, s, s->x + s->hspeed, s->y + s->vspeed, todos);
    const float hs = s->hspeed, vs = s->vspeed; if (h || (!v && dos)) s->setHspeed(-hs); if (v || (!h && dos)) s->setVspeed(-vs); return Value();
}
VS_FN(move_bounce_solid) { return rebote(g, c.self, a[0].truthy(), false); }
VS_FN(move_bounce_all) { return rebote(g, c.self, a[0].truthy(), true); }
VS_FN(instance_change) {   // solo la usa una pocion en su Create (se vuelve gema): cambia de objeto y conserva su numero
    Instance* s = c.self; int o = a[0].ival(); if (!s || o < 0 || o >= (int)g.d.objects.size()) return Value();
    if (a[1].truthy()) g.fireEvent(s, EV_DESTROY, 0);
    std::vector<std::pair<int, Value>> v; s->vars.forEach([&](int k, const Value& q) { v.push_back({k, q}); });
    geomTouchObj(s->obj); s->obj = o; s->vars.bind(o); for (auto& q : v) s->vars[q.first] = q.second;
    auto& O = g.d.objects[o]; s->sprite = O.sprite; s->mask = O.mask; s->visible = O.visible; s->solid = O.solid; s->persistent = O.persistent; s->depth = O.depth; s->image_index = 0;
    s->bbc.m = -2; g.byObjDirty = true; geomTouchObj(o); gGeomEpoch++;
    if (a[1].truthy()) g.fireEvent(s, EV_CREATE, 0);
    return Value();
}

// ---- dibujo y pantalla
ALIAS(draw_circle_color, draw_circle_colour)
VS_FN(draw_point_color) { float x = (float)a[0].num(), y = (float)a[1].num(), xy[8] = {x, y, x + 1, y, x + 1, y + 1, x, y + 1}, uv[8] = {}; uint32_t k = (uint32_t)a[2].num() & 0xFFFFFF, cc[4] = {k, k, k, k}; gfx::quad(-1, xy, uv, cc, (float)g.drawAlpha); return Value(); }
VS_FN(gpu_set_blendmode_ext) { gfx::setBlendExt(a[0].ival(), a[1].ival()); return Value(); }
VS_FN(font_get_size) { return Value(12.0); }
// El juego dibuja su marco en la capa GUI con las cuentas hechas para una pantalla de 1920x1080: alli la imagen de 256x224 empieza en la
// columna 342 y resta ese numero a mano. Devolviendo siempre 342 la imagen y el fondo caen en su sitio con cualquier tamano de pantalla.
VS_FN(application_get_position) { Value r = Value::newArr(); double w = gWinH * 256.0 / 224.0; r.set(0, 0, Value(342.0)); r.set(0, 1, Value(0.0)); r.set(0, 2, Value(342.0 + w)); r.set(0, 3, Value((double)gWinH)); return r; }
VS_FN(display_set_gui_maximise) { gGuiW = gGuiH = 0; gGuiX = n > 2 ? a[2].num() : 0; gGuiY = n > 3 ? a[3].num() : 0; return Value(); }
VS_FN(audio_exists) { double k = a[0].num(); return Value(!a[0].isUndef() && k >= 0 && (k >= 400000 ? audio::playing((int)k - 400000) : k < (double)g.d.sounds.size())); }

// ---- fondos de los proyectos antiguos: el juego los pone con __background_get y __background_set, que recorren las capas de la sala;
// aqui van directos a los 8 fondos del motor (el conversor deja cada capa Compatibility_Background_N en su hueco)
enum { BG_VIS, BG_FORE, BG_INDEX, BG_X, BG_Y, BG_W, BG_H, BG_HT, BG_VT, BG_XS, BG_YS, BG_HS, BG_VS, BG_BLEND, BG_ALPHA };
static Value bgLee(Game& g, int p, int k) {
    if (k < 0 || k > 7) return Value(-1.0); auto& b = g.bgs[k]; const int base = (int)(g.d.backgrounds.size() - g.d.sprites.size()); const RBackground* f = b.index >= 0 && b.index < (int)g.backgrounds.size() ? &g.backgrounds[b.index] : nullptr;
    switch (p) { case BG_VIS: return Value(b.visible); case BG_FORE: return Value(b.foreground); case BG_INDEX: return Value(b.index < 0 ? -1.0 : (double)(b.index - base)); case BG_X: return Value(b.x); case BG_Y: return Value(b.y);
        case BG_W: return Value(f ? (double)f->w : 0.0); case BG_H: return Value(f ? (double)f->h : 0.0); case BG_HT: return Value(b.htiled); case BG_VT: return Value(b.vtiled); case BG_XS: return Value(b.xscale); case BG_YS: return Value(b.yscale);
        case BG_HS: return Value(b.hspeed); case BG_VS: return Value(b.vspeed); case BG_BLEND: return Value((double)b.blend); case BG_ALPHA: return Value(b.alpha); }
    return Value(-1.0);
}
static Value bgGet(Game& g, Ctx&, Value* a, int) { return bgLee(g, a[0].ival(), a[1].ival()); }
static Value bgSet(Game& g, Ctx&, Value* a, int) {
    int k = a[1].ival(); if (k < 0 || k > 7) { g.warnOnce("__background_set " + std::to_string(k)); return Value(-1.0); } auto& b = g.bgs[k]; const Value& v = a[2];
    switch (a[0].ival()) { case BG_VIS: b.visible = v.truthy(); break; case BG_FORE: b.foreground = v.truthy(); break;
        case BG_INDEX: b.index = v.ival() >= 0 && v.ival() < (int)g.d.sprites.size() ? v.ival() + (int)(g.d.backgrounds.size() - g.d.sprites.size()) : -1; if (b.index >= 0) { b.blend = 0xFFFFFF; b.alpha = 1; } break;
        case BG_X: b.x = v.num(); break; case BG_Y: b.y = v.num(); break; case BG_HT: b.htiled = v.truthy(); break; case BG_VT: b.vtiled = v.truthy(); break; case BG_XS: b.xscale = v.num(); break; case BG_YS: b.yscale = v.num(); break;
        case BG_HS: b.hspeed = v.num(); break; case BG_VS: b.vspeed = v.num(); break; case BG_BLEND: b.blend = (uint32_t)v.num() & 0xFFFFFF; break; case BG_ALPHA: b.alpha = v.num(); break; }
    return bgLee(g, a[0].ival(), k);
}
// string_upper_fix: el original pasa a mayusculas letra a letra y vuelve a recorrer el texto desde el principio en cada una:
// 3,7 s en la Vita con un idioma con acentos. Da lo mismo que string_upper sobre el texto entero (comprobado en todos los idiomas).
static Value upperFix(Game& g, Ctx& c, Value* a, int n) { static BuiltinFn up = builtinRegistry().at("string_upper"); return up(g, c, a, n); }
// vk2char: nombre de una tecla o boton. Los del mando (32769..) se cambian por los iconos de la Vita que dibuja fn_draw.cpp;
// el juego pondria "(A)", "(VIEW)"... El resto lo sigue haciendo el script original.
static Value vk2charVita(Game& g, Ctx& c, Value* a, int n) {
    const int k = a[0].isStr() ? 0 : (int)a[0].num(); int ic = 0;
    if (k >= 32769 && k <= 32772) ic = 0x11 + (k - 32769);          // cruz, circulo, cuadrado, triangulo
    else if (k == 32773 || k == 32775) ic = 0x15; else if (k == 32774 || k == 32776) ic = 0x16;   // L y R
    else if (k == 32777 || k == 32778) ic = 0x19;                     // START
    if (ic) return Value::str(std::string(1, (char)ic));
    static int id = -2; if (id == -2) { auto it = g.d.scriptByName.find("gml_Script_vk2char"); if (it == g.d.scriptByName.end()) it = g.d.scriptByName.find("vk2char"); id = it == g.d.scriptByName.end() ? -1 : (int)it->second; }
    return id < 0 ? Value::str("") : g.runScript(id, c, a, n);
}
BuiltinFn coneNativa(const std::string& n) {
    if (n == "gml_Script_vk2char" || n == "vk2char") return vk2charVita;   // scripts del juego que se cambian por codigo del motor
    if (n == "gml_Script___background_get" || n == "__background_get") return bgGet;
    if (n == "gml_Script___background_set" || n == "__background_set") return bgSet;
    if ((n == "gml_Script_string_upper_fix" || n == "string_upper_fix")) return upperFix;
    return nullptr;
}
} // namespace vs
