/* See webfont.h. One pixel of the picture is 15 x 15 units and its grey is kept as covered area: a grey pixel fills part of its square,
 * on the side of its darkest neighbour. The filled area is then traced. The pages refuse font files over about 2.6 MB; this makes 1.6 MB
 * of the original font. Another font (one that somebody installed over it) may have another picture format, larger letters and more
 * of them: then large letters are made smaller, and Chinese characters and rare Hangul are left out until it fits. */
#include "ks1001.h"
#include "webfont.h"
#include <stdlib.h>
#include <string.h>

#define S 15
#define MAXPX 48                  /* largest picture of a letter, in pixels */
#define GRID (MAXPX * S)
#define WORDS ((GRID + 31) / 32)
#define MAXNODE 16384
#define MAXGLYPH 8192             /* in the new font */
#define LIMIT 2600000u

static unsigned r16(const uint8_t *p) { return p[0] | p[1] << 8; }
static uint32_t r32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static uint32_t b32(const uint8_t *p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
static void p16(uint8_t *p, unsigned v) { p[0] = (uint8_t)(v >> 8), p[1] = (uint8_t)v; }
static void p32(uint8_t *p, uint32_t v) { p16(p, v >> 16), p16(p + 2, v & 0xFFFF); }

typedef struct { int16_t x, y; int32_t to[2]; uint8_t n; } Node; /* to: x | y << 16 of the next corner */
typedef struct {
    uint32_t row[GRID][WORDS], col[GRID][WORDS];
    uint16_t at[(GRID + 1) * (GRID + 1)]; /* corner -> node + 1 */
    Node node[MAXNODE];
    int nn;
    int16_t px[MAXNODE], py[MAXNODE], qx[MAXNODE], qy[MAXNODE];
    uint8_t xs[MAXNODE * 2], ys[MAXNODE * 2], fl[MAXNODE];
    int maxp, maxc, x0, y0, x1, y1;       /* of all letters so far */
} Work;

static void fill(Work *w, int x0, int x1, int y0, int y1) {
    for (int y = y0; y < y1; y++) for (int x = x0; x < x1; x++) w->row[y][x >> 5] |= 1u << (x & 31), w->col[x][y >> 5] |= 1u << (y & 31);
}

static int edge(Work *w, int x0, int y0, int x1, int y1) {
    uint16_t *a = &w->at[y0 * (GRID + 1) + x0];
    if (!*a) {
        if (w->nn >= MAXNODE) return -1;
        Node *k = &w->node[w->nn++];
        k->x = (int16_t)x0, k->y = (int16_t)y0, k->n = 0;
        *a = (uint16_t)w->nn;
    }
    Node *k = &w->node[*a - 1];
    if (k->n > 1) return -1;
    k->to[k->n++] = x1 | y1 << 16;
    return 0;
}

/* runs of set bits in a & ~b */
static int next_run(const uint32_t *a, const uint32_t *b, int from, int *end) {
    int i = from;
#define BIT(i) ((a[(i) >> 5] & ~(b ? b[(i) >> 5] : 0)) >> ((i) & 31) & 1)
    while (i < GRID) {
        if (!(i & 31) && !(a[i >> 5] & ~(b ? b[i >> 5] : 0))) { i += 32; continue; }
        if (BIT(i)) break;
        i++;
    }
    if (i >= GRID) return -1;
    int e = i;
    while (e < GRID && BIT(e)) e++;
#undef BIT
    *end = e;
    return i;
}

/* bm: w x h greys 0..15. Writes the glyph (empty = 0 bytes); left/base place it. Returns its size, -1 = cannot be traced, -2 = no room. */
static long glyph(Work *w, const uint8_t *bm, int pw, int ph, int left, int base, uint8_t *out, size_t cap, int *xmin) {
    int W = pw * S, H = ph * S, e, any = 0;
    memset(w->row, 0, sizeof w->row);
    memset(w->col, 0, sizeof w->col);
    for (int i = 0; i < w->nn; i++) w->at[w->node[i].y * (GRID + 1) + w->node[i].x] = 0;
    w->nn = 0;
    *xmin = 0;
    for (int y = 0; y < ph; y++) for (int x = 0; x < pw; x++) {
        int k = bm[y * pw + x];
        if (!k) continue;
        any = 1;
        int X = x * S, Y = y * S;
        if (k == S) { fill(w, X, X + S, Y, Y + S); continue; }
        int u = y ? bm[(y - 1) * pw + x] : 0, d = y + 1 < ph ? bm[(y + 1) * pw + x] : 0;
        int l = x ? bm[y * pw + x - 1] : 0, r = x + 1 < pw ? bm[y * pw + x + 1] : 0;
        int v = u > d ? u : d;
        if (l > v) v = l;
        if (r > v) v = r;
        if (!v) fill(w, X, X + S, Y + (S - k) / 2, Y + (S - k) / 2 + k);
        else if (u == v) fill(w, X, X + S, Y, Y + k);
        else if (r == v) fill(w, X + S - k, X + S, Y, Y + S);
        else if (l == v) fill(w, X, X + k, Y, Y + S);
        else fill(w, X, X + S, Y + S - k, Y + S);
    }
    if (!any) return 0;
    for (int r = 0; r < H; r++) {
        for (int c = 0; (c = next_run(w->row[r], r ? w->row[r - 1] : NULL, c, &e)) >= 0; c = e) if (edge(w, c, r, e, r)) return -1;
        for (int c = 0; (c = next_run(w->row[r], r + 1 < H ? w->row[r + 1] : NULL, c, &e)) >= 0; c = e) if (edge(w, e, r + 1, c, r + 1)) return -1;
    }
    for (int c = 0; c < W; c++) {
        for (int r = 0; (r = next_run(w->col[c], c ? w->col[c - 1] : NULL, r, &e)) >= 0; r = e) if (edge(w, c, e, c, r)) return -1;
        for (int r = 0; (r = next_run(w->col[c], c + 1 < W ? w->col[c + 1] : NULL, r, &e)) >= 0; r = e) if (edge(w, c + 1, r, c + 1, e)) return -1;
    }
    int np = 0, nc = 0;
    static uint16_t ends[MAXNODE / 4];
    for (int i = 0; i < w->nn; i++) while (w->node[i].n) {
        int32_t start = w->node[i].x | w->node[i].y << 16, p = start;
        int n = 0, first = np;
        do {
            uint16_t a = w->at[(p >> 16) * (GRID + 1) + (p & 0xFFFF)];
            if (!a || !w->node[a - 1].n || n >= MAXNODE) return -1;
            w->qx[n] = (int16_t)(p & 0xFFFF), w->qy[n++] = (int16_t)(p >> 16);
            p = w->node[a - 1].to[--w->node[a - 1].n];
        } while (p != start);
        for (int k = 0; k < n; k++) { /* corners only */
            int a = k ? k - 1 : n - 1, b = k + 1 < n ? k + 1 : 0;
            if ((w->qx[a] == w->qx[k] && w->qx[k] == w->qx[b]) || (w->qy[a] == w->qy[k] && w->qy[k] == w->qy[b])) continue;
            if (np >= MAXNODE) return -1;
            w->px[np] = (int16_t)(left * S + w->qx[k]), w->py[np++] = (int16_t)(base * S - w->qy[k]);
        }
        if (np - first < 4) { np = first; continue; }
        if (nc >= MAXNODE / 4) return -1;
        ends[nc++] = (uint16_t)(np - 1);
    }
    if (!nc) return 0;
    int x0 = w->px[0], x1 = x0, y0 = w->py[0], y1 = y0, nf = 0, nx = 0, ny = 0, lx = 0, ly = 0, last = -1, rep = 0;
    for (int i = 0; i < np; i++) {
        int x = w->px[i], y = w->py[i], f = 1, d = x - lx;
        if (x < x0) x0 = x;
        if (x > x1) x1 = x;
        if (y < y0) y0 = y;
        if (y > y1) y1 = y;
        if (!d) f |= 0x10;
        else if (d >= -255 && d <= 255) f |= d > 0 ? 0x12 : 0x02, w->xs[nx++] = (uint8_t)(d > 0 ? d : -d);
        else p16(w->xs + nx, (unsigned)d & 0xFFFF), nx += 2;
        d = y - ly;
        if (!d) f |= 0x20;
        else if (d >= -255 && d <= 255) f |= d > 0 ? 0x24 : 0x04, w->ys[ny++] = (uint8_t)(d > 0 ? d : -d);
        else p16(w->ys + ny, (unsigned)d & 0xFFFF), ny += 2;
        lx = x, ly = y;
        if (f == last && rep != 255) {
            if (++rep == 1) w->fl[nf++] = (uint8_t)f;
            else w->fl[nf - 2] = (uint8_t)(f | 8), w->fl[nf - 1] = (uint8_t)rep;
        } else rep = 0, w->fl[nf++] = (uint8_t)f;
        last = f;
    }
    size_t need = 10 + 2u * nc + 2 + nf + nx + ny;
    if (need > cap) return -2;
    if (np > w->maxp) w->maxp = np;
    if (nc > w->maxc) w->maxc = nc;
    if (x0 < w->x0) w->x0 = x0;
    if (y0 < w->y0) w->y0 = y0;
    if (x1 > w->x1) w->x1 = x1;
    if (y1 > w->y1) w->y1 = y1;
    p16(out, nc), p16(out + 2, x0 & 0xFFFF), p16(out + 4, y0 & 0xFFFF), p16(out + 6, x1 & 0xFFFF), p16(out + 8, y1 & 0xFFFF);
    uint8_t *q = out + 10;
    for (int i = 0; i < nc; i++) p16(q, ends[i]), q += 2;
    p16(q, 0), q += 2;
    memcpy(q, w->fl, nf), q += nf;
    memcpy(q, w->xs, nx), q += nx;
    memcpy(q, w->ys, ny);
    *xmin = x0;
    return (long)need;
}

static uint32_t sum(const uint8_t *p, size_t n) {
    uint32_t s = 0;
    for (size_t i = 0; i < n; i += 4) {
        uint8_t t[4] = {0};
        memcpy(t, p + i, n - i < 4 ? n - i : 4);
        s += b32(t);
    }
    return s;
}

/* letters -> glyphs, format 4; gid 0 = none */
static size_t cmap4(uint8_t *out, const uint16_t *gid) {
    static uint16_t a[4096], b[4096];
    int n = 0;
    for (int c = 0; c < 0xFFFF; c++) {
        if (!gid[c]) continue;
        int s = c, e;
        while (c + 1 < 0xFFFF && gid[c + 1]) c++;
        e = c;
        /* parts with consecutive glyphs become segments of their own when that saves room */
        struct { int b, e; } sub[64];
        int ns = 0, i = s, whole = 0;
        while (i < e) {
            int k = i;
            while (k < e && gid[k + 1] == gid[k] + 1) k++;
            if (k > i) {
                if (i == s && k == e) { whole = 1; break; }
                if (k - i + 1 > (i == s || k == e ? 4 : 8)) { if (ns >= 64) return 0; sub[ns].b = i, sub[ns++].e = k; }
                i = k;
            }
            i++;
        }
        if (n + 2 * ns + 2 > 4096) return 0;
        if (whole || !ns) { a[n] = (uint16_t)s, b[n++] = (uint16_t)e; continue; }
        int p = s;
        for (int k = 0; k < ns; k++) {
            if (sub[k].b > p) a[n] = (uint16_t)p, b[n++] = (uint16_t)(sub[k].b - 1);
            a[n] = (uint16_t)sub[k].b, b[n++] = (uint16_t)sub[k].e;
            p = sub[k].e + 1;
        }
        if (p <= e) a[n] = (uint16_t)p, b[n++] = (uint16_t)e;
    }
    a[n] = b[n] = 0xFFFF, n++;
    uint8_t *h = out + 14, *ids = h + 8 * n + 2;
    int sr = 1, es = 0, ng = 0;
    while (sr * 2 <= n) sr *= 2, es++;
    p16(h + 2 * n, 0);
    for (int i = 0; i < n; i++) {
        int direct = 1, delta, off = 0;
        for (int c = a[i]; c < b[i]; c++) if (gid[c + 1] != gid[c] + 1) direct = 0;
        delta = i == n - 1 ? 1 : direct ? gid[a[i]] - a[i] : 0;
        if (!direct) {
            off = 2 * (n - i) + 2 * ng;
            for (int c = a[i]; c <= b[i]; c++) p16(ids + 2 * ng++, gid[c]);
        }
        p16(h + 2 * i, b[i]), p16(h + 2 * n + 2 + 2 * i, a[i]), p16(h + 4 * n + 2 + 2 * i, (unsigned)delta & 0xFFFF), p16(h + 6 * n + 2 + 2 * i, off);
    }
    size_t len = 14 + 8 * n + 2 + 2 * ng;
    p16(out, 4), p16(out + 2, (unsigned)len), p16(out + 4, 0), p16(out + 6, 2 * n), p16(out + 8, 2 * sr), p16(out + 10, es), p16(out + 12, 2 * (n - sr));
    return len;
}

/* head, hhea, maxp, OS/2: measures of a 24-pixel letter, the same for every console (the input font is checked) */
static const uint8_t HEAD[54] = {0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0x5F, 0x0F, 0x3C, 0xF5, 0, 3, 1, 0x68, 0, 0, 0, 0, 0xE7, 0x4C, 0x2B, 0x60, 0, 0, 0, 0, 0xE7, 0x4C, 0x2B, 0x60,
    0, 0, 0xFF, 0xBF, 1, 0x68, 1, 0x3B, 0, 0, 0, 3, 0, 2, 0, 1, 0, 0};
static const uint8_t HHEA[36] = {0, 1, 0, 0, 1, 0x73, 0xFF, 0xB3, 0, 0x0B, 1, 0x68, 0, 0, 0xFF, 0x6A, 1, 0x68, 0, 1};
static const uint8_t MAXP[32] = {0, 1, 0, 0, 0, 0, 3, 0x4E, 0, 0x31, 0, 0, 0, 0, 0, 2};
static const uint8_t OS2[96] = {[1] = 3, 1, 88, 1, 144, [7] = 5, [9] = 4, [42] = 128, [44] = 2, 239, 17, 215, 252, 251, [53] = 16, [58] = 63, 63, 63, 63, [65] = 32, 255, 230, 1, 115, 255, 179, [74] = 1, 115, [77] = 77, [93] = 32};

/* ---- the pictures of the system font. Formats: RGBA8 RGB8 RGBA5551 RGB565 RGBA4 LA8 HILO8 L8 A8 LA4 L4 A4; the original has A4 (11) */
static const uint8_t BPP[12] = {32, 24, 16, 16, 16, 16, 16, 8, 8, 8, 4, 4};
typedef struct {
    const uint8_t *sheets;
    int cw, ch, base, ncol, per, cells, sw, fmt;
    uint32_t ssize;
    int num, den; /* letters are made smaller by den / num, 0 = not */
} Pic;

static int pixel(const Pic *f, int cell, int x, int y) { /* 0..15 */
    int q = cell % f->per, X = q % f->ncol * (f->cw + 1) + 1 + x, Y = q / f->ncol * (f->ch + 1) + 1 + y;
    uint32_t i = ((Y >> 3) * (f->sw >> 3) + (X >> 3)) * 64 + ((X & 1) | (X >> 1 & 1) << 2 | (X >> 2 & 1) << 4 | (Y & 1) << 1 | (Y >> 1 & 1) << 3 | (Y >> 2 & 1) << 5);
    if ((i + 1) * BPP[f->fmt] > f->ssize * 8) return 0;
    const uint8_t *p = f->sheets + cell / f->per * f->ssize;
    if (f->fmt >= 10) return i & 1 ? p[i >> 1] >> 4 : p[i >> 1] & 15;
    p += i * (BPP[f->fmt] / 8);
    if (f->fmt == 9 || f->fmt == 4) return p[0] & 15; /* LA4 RGBA4: alpha is below */
    if (f->fmt == 2) return p[0] & 1 ? 15 : 0;
    if (f->fmt == 3) return p[1] >> 4;                /* RGB565: red */
    return p[0] >> 4;                                 /* alpha is first, or there is only one value */
}

static int floordiv(int a, int b) { return a >= 0 ? a / b : -((-a + b - 1) / b); }
static int smaller(const Pic *f, int v) { return f->num ? floordiv(v * f->den * 2 + f->num, f->num * 2) : v; }

/* the letter in a picture of *w x *h, *base rows above the baseline */
static void picture(const Pic *f, int cell, uint8_t *bm, int *w, int *h, int *base) {
    *w = f->cw, *h = f->ch, *base = f->base;
    if (!f->num) {
        for (int y = 0; y < f->ch; y++) for (int x = 0; x < f->cw; x++) bm[y * f->cw + x] = (uint8_t)pixel(f, cell, x, y);
        return;
    }
    *base = (f->base * f->den + f->num - 1) / f->num, *w = (f->cw * f->den + f->num - 1) / f->num;
    *h = *base + ((f->ch - f->base) * f->den + f->num - 1) / f->num;
    for (int y = 0; y < *h; y++) for (int x = 0; x < *w; x++) {
        int sum = 0; /* 4 x 4 samples */
        for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) {
            int sx = (x * 8 + 2 * i + 1) * f->num / (f->den * 8), sy = floordiv(((y - *base) * 8 + 2 * j + 1) * f->num, f->den * 8) + f->base;
            if (sx < f->cw && sy >= 0 && sy < f->ch) sum += pixel(f, cell, sx, sy);
        }
        bm[y * *w + x] = (uint8_t)((sum + 8) / 16);
    }
}

/* less: 1 = no Chinese characters, 2 = of the Hangul only the 2350 usual syllables, too */
static int left_out(unsigned c, int less) {
    if (c >= 0xD800 && c < 0xE000) return 1;
    if (less && ((c >= 0x3400 && c <= 0x9FFF) || (c >= 0xF900 && c <= 0xFAFF))) return 1;
    return less > 1 && c >= 0xAC00 && c <= 0xD7A3 && !(KS1001[(c - 0xAC00) >> 3] >> ((c - 0xAC00) & 7) & 1);
}

/* *full = it did not fit */
static uint8_t *make(const uint8_t *d, size_t n, const uint8_t *base, size_t nbase, size_t *size, void (*step)(int, int), int original, int less, int *full) {
    static const char TAG[10][5] = {"head", "hhea", "maxp", "OS/2", "hmtx", "cmap", "loca", "glyf", "name", "post"}; /* order in the file */
    static const uint8_t DIR[10] = {3, 5, 7, 0, 1, 4, 6, 2, 8, 9};                                                  /* order in the list */
    static const uint8_t NONAME[6] = {0, 0, 0, 0, 0, 6};
    *full = 0;
    if (n < 0x80 || n > 0x1000000 || memcmp(d, "CFNT\xFF\xFE", 6) || memcmp(d + 0x14, "FINF", 4)) return NULL;
    uint32_t t = r32(d + 0x24), cap = LIMIT, guard = 0;
    if (t < 8 || t > n - 0x18 || memcmp(d + t - 8, "TGLP", 4)) return NULL;
    const uint8_t *g = d + t, *name = NONAME;
    uint32_t nname = sizeof NONAME, off = r32(g + 20);
    Pic f = {NULL, g[0], g[1], original ? (int8_t)g[2] : g[2], r16(g + 12), r16(g + 12) * r16(g + 14), 0, r16(g + 16), r16(g + 10), r32(g + 4), 0, 0};
    int ns = r16(g + 8), nrow = r16(g + 14), sh = r16(g + 18);
    if (f.fmt > 11 || !f.cw || !f.ch || !f.per || ns * (uint64_t)f.per > 0xFFFF || f.sw > 1024 || sh > 1024 || (f.sw & 7) || off > n || (uint64_t)f.ssize * ns > n - off ||
        f.ncol * (f.cw + 1) > f.sw || nrow * (f.ch + 1) > sh + 8 || (uint32_t)f.sw * sh * BPP[f.fmt] / 8 > f.ssize || f.base > 2 * f.ch) return NULL;
    f.cells = ns * f.per, f.sheets = d + off;
    if (!original && (f.cw > 28 || f.ch > 32)) { /* the pages have room for lines of 30 pixels */
        int wide = f.cw * 30 > f.ch * 24;
        f.num = wide ? f.cw : f.ch, f.den = wide ? 24 : 30;
    } else if (f.cw > MAXPX || f.ch > MAXPX) return NULL;
    for (unsigned i = 0, k = nbase < 12 ? 0 : base[4] << 8 | base[5]; i < k && 12 + 16 * (i + 1) <= nbase; i++) {
        const uint8_t *e = base + 12 + 16 * i;
        if (!memcmp(e, "name", 4) && b32(e + 8) <= nbase && b32(e + 12) <= nbase - b32(e + 8) && b32(e + 12) < 4096 && b32(e + 12) >= 6) name = base + b32(e + 8), nname = b32(e + 12);
    }
    Work *w = calloc(1, sizeof *w);
    uint16_t *gid = calloc(0x10000, 2), *map = malloc(0x10000 * 2), *seen = calloc(f.cells, 2);
    uint8_t *wid = calloc(f.cells, 4), *out = calloc(1, cap), *body = malloc(cap), *met = malloc(4 * (MAXGLYPH + 1)), *loca = malloc(4 * (MAXGLYPH + 2)), bm[(MAXPX + 1) * (MAXPX + 1)], *ret = NULL;
    uint16_t *names = malloc(2 * MAXGLYPH + 2);
    if (!w || !gid || !map || !seen || !wid || !out || !body || !met || !loca || !names) goto end;
    memset(map, 0xFF, 0x20000);
    /* tables that are cut off: what could be read so far is used. Not of the original font: that one is whole */
    for (uint32_t o = r32(d + 0x28); o; o = r32(d + o + 4)) {
        if (o > n - 8 || ++guard > 4096) { if (original) goto end; break; }
        unsigned s = r16(d + o), e = r16(d + o + 2);
        if (e < s || 3u * (e - s + 1) > n - o - 8) { if (original) goto end; break; }
        for (unsigned i = s; i <= e && i < (unsigned)f.cells; i++) memcpy(wid + 4 * i, d + o + 8 + 3 * (i - s), 3), wid[4 * i + 3] = 1;
    }
    for (int i = 0; !original && i < f.cells; i++) {
        uint8_t *p = wid + 4 * i;
        if (!p[3]) memcpy(p, d + 0x20, 3), p[3] = 1; /* the width for letters without one */
        for (int j = 0; f.num && j < 3; j++) p[j] = (uint8_t)smaller(&f, j ? p[j] : (int8_t)p[j]);
    }
    for (uint32_t o = r32(d + 0x2C); o; o = r32(d + o + 8)) {
        if (o > n - 16 || ++guard > 8192) { if (original) goto end; break; }
        unsigned s = r16(d + o), e = r16(d + o + 2), k = r16(d + o + 4), m = r16(d + o + 12);
        size_t room = n - o - 12;
        if ((k < 2 && e < s) || (k == 1 && 2u * (e - s + 1) > room) || (k > 1 && 4u * m + 2 > room)) { if (original) goto end; break; }
        if (k == 0) for (unsigned c = s; c <= e; c++) map[c] = (uint16_t)(m + c - s);
        else if (k == 1) {
            for (unsigned c = s; c <= e; c++) if (r16(d + o + 12 + 2 * (c - s)) != 0xFFFF) map[c] = (uint16_t)r16(d + o + 12 + 2 * (c - s));
        } else for (unsigned i = 0; i < m; i++) map[r16(d + o + 14 + 4 * i)] = (uint16_t)r16(d + o + 16 + 4 * i);
    }
    int ng = 1, total = 0, done = 0, x0;
    uint32_t nb = 0;
    p16(met, 20 * S), p16(met + 2, 0), p32(loca, 0), p32(loca + 4, 0), names[0] = 0;
    for (unsigned c = 0x20; c < 0xFFFE; c++) total += map[c] != 0xFFFF;
    for (unsigned c = 0x20; c < 0xFFFE; c++) {
        unsigned k = map[c];
        if (k == 0xFFFF) continue;
        if (step && !(done++ & 31)) step(done, total);
        if (left_out(c, less)) continue;
        if (k >= (unsigned)f.cells) { if (original) goto end; continue; }
        if (!wid[4 * k + 3]) continue;
        if (!seen[k]) {
            int pw, ph, up;
            picture(&f, (int)k, bm, &pw, &ph, &up);
            long z = ng >= MAXGLYPH ? -2 : glyph(w, bm, pw, ph, (int8_t)wid[4 * k], up, body + nb, cap - nb, &x0);
            if (z == -2) { *full = 1; goto end; }
            if (z < 0) { if (original) goto end; continue; } /* a font without this letter is better than none */
            nb += (uint32_t)z;
            p16(met + 4 * ng, wid[4 * k + 2] * S), p16(met + 4 * ng + 2, (unsigned)x0 & 0xFFFF);
            names[ng] = (uint16_t)k;
            seen[k] = (uint16_t)ng++;
            p32(loca + 4 * ng, nb);
        }
        gid[c] = seen[k];
    }
    if (!gid[0xA0]) gid[0xA0] = gid[0x20];
    if (ng < 2) goto end;
    int nm = ng; /* equal widths at the end are stored once */
    while (nm > 1 && !memcmp(met + 4 * (nm - 2), met + 4 * (ng - 1), 2)) nm--;
    uint32_t at = 12 + 160, start[10], len[10];
    *full = 1; /* what stops it from here on is the size */
    for (int i = 0; i < 10; i++) {
        uint32_t room = cap - at;
        uint8_t *p = out + at;
        start[i] = at, len[i] = 0;
#define PUT(src, size) do { if ((size) > room) goto end; memcpy(p, src, size); len[i] = (size); } while (0)
        if (i == 0) PUT(HEAD, 54);
        if (i == 0 && !original) for (int k = 0; k < 4; k++) { /* the box around all letters, not smaller than the usual one */
            int v = k == 0 ? w->x0 : k == 1 ? w->y0 : k == 2 ? w->x1 : w->y1, u = (int16_t)(p[36 + 2 * k] << 8 | p[37 + 2 * k]);
            if (k < 2 ? v < u : v > u) p16(p + 36 + 2 * k, (unsigned)v & 0xFFFF);
        }
        if (i == 1) { PUT(HHEA, 36); p16(p + 34, nm); }
        if (i == 1 && !original) {
            int wide = 24 * S;
            for (int k = 0; k < ng; k++) if ((met[4 * k] << 8 | met[4 * k + 1]) > wide) wide = met[4 * k] << 8 | met[4 * k + 1];
            p16(p + 10, wide);
            if (w->x1 > 24 * S) p16(p + 16, w->x1);
        }
        if (i == 2) { PUT(MAXP, 32); p16(p + 4, ng); }
        if (i == 2 && !original) {
            if (w->maxp > (p[6] << 8 | p[7])) p16(p + 6, w->maxp);
            if (w->maxc > (p[8] << 8 | p[9])) p16(p + 8, w->maxc);
        }
        if (i == 3) {
            PUT(OS2, 96);
        }
        if (i == 4) {
            if ((uint32_t)4 * ng > room) goto end;
            memcpy(p, met, 4 * nm);
            for (int k = nm; k < ng; k++) memcpy(p + 4 * nm + 2 * (k - nm), met + 4 * k + 2, 2);
            len[i] = 4 * nm + 2 * (ng - nm);
        }
        if (i == 5) {
            static const uint8_t v[20] = {0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 20, 0, 3, 0, 1, 0, 0, 0, 20};
            if (room < 70000) goto end;
            memcpy(p, v, 20);
            size_t z = cmap4(p + 20, gid);
            if (!z || z > 0xFFFF) goto end;
            len[i] = 20 + (uint32_t)z;
        }
        if (i == 6) PUT(loca, 4u * (ng + 1));
        if (i == 7) PUT(body, nb);
        if (i == 8) PUT(name, nname);
        if (i == 9) {
            if (room < 34 + 8u * ng) goto end;
            p[1] = 2, p16(p + 32, ng);
            for (int k = 1; k < ng; k++) p16(p + 34 + 2 * k, 257 + k);
            uint8_t *q = p + 34 + 2 * ng;
            for (int k = 1; k < ng; k++) {
                unsigned v = names[k];
                *q++ = 5, *q++ = 'g', *q++ = (uint8_t)('0' + v / 1000), *q++ = (uint8_t)('0' + v / 100 % 10), *q++ = (uint8_t)('0' + v / 10 % 10), *q++ = (uint8_t)('0' + v % 10);
            }
            len[i] = (uint32_t)(q - p);
        }
        at += (len[i] + 3) & ~3u;
        if (at > cap) goto end;
    }
    static const uint8_t TOP[12] = {0, 1, 0, 0, 0, 10, 0, 0x80, 0, 3, 0, 0x20};
    memcpy(out, TOP, 12);
    for (int i = 0; i < 10; i++) {
        int k = DIR[i];
        uint8_t *e = out + 12 + 16 * i;
        memcpy(e, TAG[k], 4), p32(e + 4, sum(out + start[k], len[k])), p32(e + 8, start[k]), p32(e + 12, len[k]);
    }
    p32(out + start[0] + 8, 0xB1B0AFBAu - sum(out, at));
    *size = at;
    ret = out, out = NULL, *full = 0;
end:
    free(w), free(gid), free(map), free(seen), free(wid), free(out), free(body), free(met), free(loca), free(names);
    return ret;
}

uint8_t *webfont_make(const uint8_t *cfnt, size_t n, const uint8_t *base, size_t nbase, size_t *size, void (*step)(int, int), int original) {
    int full = 1;
    uint8_t *f = NULL;
    for (int less = 0; !f && full && less < (original ? 1 : 3); less++) f = make(cfnt, n, base, nbase, size, step, original, less, &full);
    return f;
}
