// SHA-256 (FIPS 180-4), para comprobar que data.win es la version admitida.
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
namespace vs {
inline std::string sha256File(const std::string& path) {
    static const uint32_t K[64] = {
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
    uint32_t h[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    auto rot = [](uint32_t x, int n) { return (x >> n) | (x << (32 - n)); };
    auto bloque = [&](const uint8_t* p) {
        uint32_t w[64], v[8]; std::memcpy(v, h, 32);
        for (int i = 0; i < 16; i++) w[i] = (uint32_t)p[i * 4] << 24 | p[i * 4 + 1] << 16 | p[i * 4 + 2] << 8 | p[i * 4 + 3];
        for (int i = 16; i < 64; i++) w[i] = w[i - 16] + (rot(w[i - 15], 7) ^ rot(w[i - 15], 18) ^ (w[i - 15] >> 3)) + w[i - 7] + (rot(w[i - 2], 17) ^ rot(w[i - 2], 19) ^ (w[i - 2] >> 10));
        for (int i = 0; i < 64; i++) {
            uint32_t a = v[7] + (rot(v[4], 6) ^ rot(v[4], 11) ^ rot(v[4], 25)) + ((v[4] & v[5]) ^ (~v[4] & v[6])) + K[i] + w[i];
            uint32_t b = (rot(v[0], 2) ^ rot(v[0], 13) ^ rot(v[0], 22)) + ((v[0] & v[1]) ^ (v[0] & v[2]) ^ (v[1] & v[2]));
            v[7] = v[6]; v[6] = v[5]; v[5] = v[4]; v[4] = v[3] + a; v[3] = v[2]; v[2] = v[1]; v[1] = v[0]; v[0] = a + b;
        }
        for (int i = 0; i < 8; i++) h[i] += v[i];
    };
    FILE* f = std::fopen(path.c_str(), "rb"); if (!f) return "";
    static uint8_t buf[65536]; uint64_t tot = 0; size_t n;
    while ((n = std::fread(buf, 1, sizeof buf, f)) == sizeof buf) { for (size_t k = 0; k < n; k += 64) bloque(buf + k); tot += n; }
    std::fclose(f); size_t k = 0; for (; k + 64 <= n; k += 64) bloque(buf + k); tot += n;
    uint8_t fin[128] = {}; size_t r = n - k, L = r < 56 ? 64 : 128; std::memcpy(fin, buf + k, r); fin[r] = 0x80;
    for (int i = 0; i < 8; i++) fin[L - 1 - i] = (uint8_t)(tot * 8 >> (8 * i));
    bloque(fin); if (L == 128) bloque(fin + 64);
    char o[65]; for (int i = 0; i < 8; i++) std::snprintf(o + i * 8, 9, "%08x", (unsigned)h[i]); return o;
}
}
