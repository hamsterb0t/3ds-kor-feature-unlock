/* source/webfont.c with made-up fonts: every picture format, large letters, too many letters, tables in front of the pictures, damaged ones */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../source/webfont.h"
static int fails, total;
#define CHECK(c) do { total++; if (!(c)) fails++, printf("FAIL %d: %s\n", __LINE__, #c); } while (0)
static const int BPP[12] = {32, 24, 16, 16, 16, 16, 16, 8, 8, 8, 4, 4};
static void w16(uint8_t *p, unsigned v) { p[0] = (uint8_t)v, p[1] = (uint8_t)(v >> 8); }
static void w32(uint8_t *p, uint32_t v) { w16(p, v & 0xFFFF), w16(p + 2, v >> 16); }
static uint32_t b32(const uint8_t *p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
static unsigned b16(const uint8_t *p) { return p[0] << 8 | p[1]; }

/* letters first..first+n-1 in cells 0.., each a frame of 2 pixels; early = the tables are in front of the pictures */
static uint8_t *font(int fmt, int cw, int ch, int base, unsigned first, int n, int early, size_t *size) {
    int sw = 256, sh = 256, nc = sw / (cw + 1), nr = sh / (ch + 1), ns = (n + nc * nr - 1) / (nc * nr);
    uint32_t ss = sw * sh * BPP[fmt] / 8, tab = 16 + 3 * n + 8 + 14 + 6, pic = early ? (0x80 + tab + 127) & ~127u : 0x80, t = early ? 0x80 : pic + ss * ns;
    *size = early ? pic + ss * ns : t + tab;
    uint8_t *d = calloc(1, *size), *g = d + 0x3C;
    memcpy(d, "CFNT\xFF\xFE", 6), memcpy(d + 0x14, "FINF", 4), memcpy(g - 8, "TGLP", 4);
    w32(d + 12, (uint32_t)*size), d[0x1D] = (uint8_t)(ch + 4), w32(d + 0x24, 0x3C), w32(d + 0x28, t + 8), w32(d + 0x2C, t + 16 + 3 * n + 8);
    g[0] = (uint8_t)cw, g[1] = (uint8_t)ch, g[2] = (uint8_t)base;
    w32(g + 4, ss), w16(g + 8, ns), w16(g + 10, fmt), w16(g + 12, nc), w16(g + 14, nr), w16(g + 16, sw), w16(g + 18, sh), w32(g + 20, pic);
    w16(d + t + 10, n - 1);
    for (int i = 0; i < n; i++) d[t + 16 + 3 * i + 1] = (uint8_t)(cw - 2), d[t + 16 + 3 * i + 2] = (uint8_t)cw;
    w16(d + t + 16 + 3 * n + 8, first), w16(d + t + 16 + 3 * n + 10, first + n - 1);
    for (int i = 0; i < n; i++) for (int y = 0; y < ch; y++) for (int x = 0; x < cw; x++) {
        if (!(x < 2 || y < 2 || x >= cw - 4 || y >= ch - 2) || x >= cw - 2) continue;
        int q = i % (nc * nr), X = q % nc * (cw + 1) + 1 + x, Y = q / nc * (ch + 1) + 1 + y;
        uint32_t k = ((Y >> 3) * (sw >> 3) + (X >> 3)) * 64 + ((X & 1) | (X >> 1 & 1) << 2 | (X >> 2 & 1) << 4 | (Y & 1) << 1 | (Y >> 1 & 1) << 3 | (Y >> 2 & 1) << 5);
        uint8_t *p = d + pic + i / (nc * nr) * ss;
        if (fmt >= 10) p[k >> 1] |= k & 1 ? 0xF0 : 0x0F;
        else memset(p + k * (BPP[fmt] / 8), 0xFF, BPP[fmt] / 8);
    }
    return d;
}
static const uint8_t *table(const uint8_t *f, const char *tag) { for (int i = 0; i < b16(f + 4); i++) if (!memcmp(f + 12 + 16 * i, tag, 4)) return f + b32(f + 12 + 16 * i + 8); return NULL; }
static int letters(const uint8_t *f) { return b16(table(f, "maxp") + 4) - 1; }

int main(void) {
    size_t n, m;
    for (int fmt = 0; fmt < 12; fmt++) for (int early = 0; early < 2; early++) {
        uint8_t *d = font(fmt, 24, 26, 21, 0xAC00, 100, early, &n), *f = webfont_make(d, n, NULL, 0, &m, NULL, 0);
        CHECK(f && letters(f) == 100);
        if (f) { const uint8_t *g = table(f, "glyf"); CHECK(b16(g) == 2 && (int16_t)b16(g + 2) == 0 && b16(g + 6) == 22 * 15 && b16(g + 8) == 21 * 15 && (int16_t)b16(g + 4) == -5 * 15); } /* a frame: two lines around it */
        free(f), free(d);
    }
    uint8_t *d = font(11, 40, 50, 40, 0xAC00, 60, 0, &n), *f = webfont_make(d, n, NULL, 0, &m, NULL, 0); /* made smaller */
    CHECK(f && letters(f) == 60 && b16(table(f, "glyf") + 8) <= 25 * 15 && b16(table(f, "hhea") + 10) <= 24 * 15 + 15);
    free(f), free(d);
    d = font(11, 12, 12, 10, 0x4E00, 9000, 0, &n), f = webfont_make(d, n, NULL, 0, &m, NULL, 0); /* Chinese characters only, more than fit */
    CHECK(!f);
    free(f), free(d);
    d = font(11, 12, 12, 10, 0xAC00, 11172, 0, &n), f = webfont_make(d, n, NULL, 0, &m, NULL, 0); /* all Hangul: the usual ones are left */
    CHECK(f && letters(f) == 2350);
    free(f), free(d);
    d = font(11, 24, 26, 21, 0xAC00, 100, 0, &n);
    CHECK((f = webfont_make(d, n, NULL, 0, &m, NULL, 1)) != NULL); /* the original has this shape */
    free(f), srand(1);
    for (int i = 0; i < 1500; i++) { /* damaged: anything but reading outside of it */
        size_t k = i % 4 ? n : (size_t)rand() % n;
        uint8_t *b = malloc(k + !k);
        memcpy(b, d, k);
        for (int j = 0; j <= i % 3 && k; j++) { size_t at = rand() % 2 ? (size_t)rand() % 0x60 : n - 1 - rand() % 360; if (at < k) b[at] = (uint8_t)rand(); }
        free(webfont_make(b, k, NULL, 0, &m, NULL, i & 1));
        free(b);
    }
    free(d);
    printf("host_webfont: %d of %d ok\n", total - fails, total);
    return fails != 0;
}
