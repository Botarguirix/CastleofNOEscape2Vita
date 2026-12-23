// Vuelca en crudo (RGBA) una pagina de textura de data.win: qoi_volcar data.win indice salida.rgba
#include "../motor/src/qoi_gm.h"
#include <cstdio>
int main(int c, char** v) {
    FILE* f = std::fopen(v[1], "rb"); std::vector<uint8_t> d; uint8_t b[65536]; size_t n; while ((n = std::fread(b, 1, sizeof b, f)) > 0) d.insert(d.end(), b, b + n); std::fclose(f);
    auto u = [&](size_t o) { uint32_t x; std::memcpy(&x, &d[o], 4); return x; };
    for (size_t o = 8; o < d.size(); o += 8 + u(o + 4)) if (!std::memcmp(&d[o], "TXTR", 4)) {
        size_t r = u(o + 12 + 4 * std::atoi(v[2])); std::vector<uint8_t> px; int w, h; std::string e;
        if (!vs::qoiGmToRgba(&d[u(r + 24)], u(r + 8), px, w, h, e)) { std::puts(e.c_str()); return 1; }
        f = std::fopen(v[3], "wb"); std::fwrite(px.data(), 1, px.size(), f); std::fclose(f); return 0; }
    return 1;
}
