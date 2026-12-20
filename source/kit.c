#include "kit.h"
#include <stdlib.h>
#include <string.h>

static unsigned r16(const uint8_t *p) { return p[0] | p[1] << 8; }
static uint32_t r32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static uint32_t b32(const uint8_t *p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
static void w32(uint8_t *p, uint32_t v) { for (int i = 0; i < 4; i++) p[i] = (uint8_t)(v >> 8 * i); }

/* ---- SHA-256 */
static uint32_t ror(uint32_t x, int n) { return x >> n | x << (32 - n); }
static void block(uint32_t *h, const uint8_t *p) {
    static const uint32_t K[64] = {
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74,
        0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d,
        0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e,
        0x92722c85, 0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
        0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
    uint32_t w[64], s[8];
    for (int i = 0; i < 16; i++) w[i] = b32(p + 4 * i);
    for (int i = 16; i < 64; i++)
        w[i] = w[i - 16] + (ror(w[i - 15], 7) ^ ror(w[i - 15], 18) ^ w[i - 15] >> 3) + w[i - 7] + (ror(w[i - 2], 17) ^ ror(w[i - 2], 19) ^ w[i - 2] >> 10);
    memcpy(s, h, sizeof s);
    for (int i = 0; i < 64; i++) {
        uint32_t a = s[7] + (ror(s[4], 6) ^ ror(s[4], 11) ^ ror(s[4], 25)) + ((s[4] & s[5]) ^ (~s[4] & s[6])) + K[i] + w[i];
        uint32_t b = (ror(s[0], 2) ^ ror(s[0], 13) ^ ror(s[0], 22)) + ((s[0] & s[1]) ^ (s[0] & s[2]) ^ (s[1] & s[2]));
        memmove(s + 1, s, 28);
        s[4] += a, s[0] = a + b;
    }
    for (int i = 0; i < 8; i++) h[i] += s[i];
}
void sha256(const uint8_t *d, size_t n, uint8_t out[32]) {
    uint32_t h[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    uint8_t t[128] = {0};
    size_t i = 0, r;
    for (; i + 64 <= n; i += 64) block(h, d + i);
    r = n - i;
    if (r) memcpy(t, d + i, r);
    t[r] = 0x80;
    size_t end = r < 56 ? 64 : 128;
    uint64_t bits = (uint64_t)n * 8;
    for (int k = 0; k < 8; k++) t[end - 1 - k] = (uint8_t)(bits >> 8 * k);
    block(h, t);
    if (end == 128) block(h, t + 64);
    for (int k = 0; k < 32; k++) out[k] = (uint8_t)(h[k / 4] >> (24 - 8 * (k % 4)));
}

/* ---- LZ11 */
uint8_t *lz11_unpack(const uint8_t *d, size_t n, size_t *size) {
    if (n < 4 || d[0] != 0x11) return NULL;
    size_t m = d[1] | d[2] << 8 | d[3] << 16, p = 4, o = 0;
    if (!m) { if (n < 8) return NULL; m = r32(d + 4), p = 8; }
    if (!m || m > 0x2000000) return NULL;
    uint8_t *b = malloc(m);
    if (!b) return NULL;
    while (o < m) {
        if (p >= n) goto bad;
        int f = d[p++];
        for (int i = 0; i < 8 && o < m; i++, f <<= 1) {
            if (p >= n) goto bad;
            if (!(f & 0x80)) { b[o++] = d[p++]; continue; }
            if (n - p < 4 && n - p < (d[p] >> 4 == 0 ? 3u : d[p] >> 4 == 1 ? 4u : 2u)) goto bad;
            size_t t = d[p] >> 4, len, dist;
            if (t == 0) len = ((d[p] & 15) << 4 | d[p + 1] >> 4) + 0x11, dist = (d[p + 1] & 15) << 8 | d[p + 2], p += 3;
            else if (t == 1) len = ((d[p] & 15) << 12 | d[p + 1] << 4 | d[p + 2] >> 4) + 0x111, dist = (d[p + 2] & 15) << 8 | d[p + 3], p += 4;
            else len = t + 1, dist = (d[p] & 15) << 8 | d[p + 1], p += 2;
            if (dist >= o || len > m - o) goto bad;
            while (len--) b[o] = b[o - dist - 1], o++;
        }
    }
    *size = m;
    return b;
bad:
    free(b);
    return NULL;
}

/* longest match, the nearest of equal ones: the same result as the PC tools the files were tested with */
static uint8_t *lz11_pack(const uint8_t *d, size_t n, int store, size_t *size) {
    uint8_t *b = malloc(n + n / 8 + 16);
    int32_t *head = store ? NULL : malloc(4 * 65536), *prev = store ? NULL : malloc(4 * (n + 1));
    if (!b || (!store && (!head || !prev)) || !n || n > 0xFFFFFF) { free(b), free(head), free(prev); return NULL; }
    if (!store) memset(head, 0xFF, 4 * 65536);
    size_t o = 4, p = 0;
    w32(b, 0x11 | (uint32_t)n << 8);
#define H(i) ((d[i] | d[(i) + 1] << 8) ^ d[(i) + 2] * 0x9E5)
    while (p < n) {
        size_t flag = o++;
        b[flag] = 0;
        for (int bit = 0; bit < 8 && p < n; bit++) {
            size_t best = 0, dist = 0, max = n - p < 0x10110 ? n - p : 0x10110;
            if (!store && max >= 3)
                for (int32_t q = head[H(p) & 0xFFFF]; q >= 0 && p - q <= 4096; q = prev[q]) {
                    size_t l = 0;
                    while (l < max && d[q + l] == d[p + l]) l++;
                    if (l > best) { best = l, dist = p - q; if (l == max) break; }
                }
            if (best < 3) best = 1, b[o++] = d[p];
            else {
                b[flag] |= 0x80 >> bit, dist--;
                if (best <= 0x10) b[o++] = (uint8_t)((best - 1) << 4 | dist >> 8);
                else if (best <= 0x110) b[o++] = (uint8_t)((best - 0x11) >> 4), b[o++] = (uint8_t)((best - 0x11) << 4 | dist >> 8);
                else b[o++] = (uint8_t)(0x10 | (best - 0x111) >> 12), b[o++] = (uint8_t)((best - 0x111) >> 4), b[o++] = (uint8_t)((best - 0x111) << 4 | dist >> 8);
                b[o++] = (uint8_t)dist;
            }
            while (best--) { if (!store && p + 3 <= n) prev[p] = head[H(p) & 0xFFFF], head[H(p) & 0xFFFF] = (int32_t)p; p++; }
        }
    }
#undef H
    while (!store && o & 3) b[o++] = 0;
    free(head), free(prev);
    *size = o;
    return b;
}

/* ---- the kit */
int kit_open(kit *k, const uint8_t *d, size_t n) {
    const uint8_t *p = d + 8, *e = d + n;
    if (n < 8 || memcmp(d, "KFU1", 4)) return -1;
    k->nsrc = r16(d + 4), k->nout = r16(d + 6);
    if (k->nsrc > 400 || k->nout > 400) return -1;
    for (int i = 0; i < k->nsrc; i++) {
        kit_src *s = &k->src[i];
        if (e - p < 10 || e - p < 46 + p[9]) return -1;
        s->tid = r32(p) | (uint64_t)r32(p + 4) << 32, s->lz = p[8], s->npath = p[9], s->path = (const char *)p + 10;
        p += 10 + s->npath;
        s->size = r32(p), s->sha = p + 4, p += 36;
    }
    for (int i = 0; i < k->nout; i++) {
        kit_out *o = &k->out[i];
        if (e - p < 3 || e - p < 47 + p[2]) return -1;
        o->group = p[0], o->pack = p[1], o->npath = p[2], o->path = (const char *)p + 3;
        p += 3 + o->npath;
        o->size = r32(p), o->sha = p + 4, o->raw = r32(p + 36), o->nsteps = r32(p + 40), o->steps = p + 44, p += 44;
        if ((size_t)(e - p) < o->nsteps) return -1;
        p += o->nsteps;
    }
    return p == e ? 0 : -1;
}

static struct { const kit_src *s; uint8_t *d; size_t n; } last[2];
void kit_forget(void) { for (int i = 0; i < 2; i++) free(last[i].d), last[i].d = NULL, last[i].s = NULL; }

static int source(const kit_src *s, kit_reader rd, const uint8_t **d, size_t *n) {
    for (int i = 0; i < 2; i++) if (last[i].s == s) { *d = last[i].d, *n = last[i].n; return 0; }
    char path[256];
    uint8_t h[32];
    size_t m = 0;
    memcpy(path, s->path, s->npath), path[s->npath] = 0;
    uint8_t *b = rd(s->tid, path, &m);
    if (!b) return KIT_NOREAD;
    sha256(b, m, h);
    if (m != s->size || memcmp(h, s->sha, 32)) { free(b); return KIT_CHANGED; }
    if (s->lz) { uint8_t *u = lz11_unpack(b, m, &m); free(b); if (!u) return KIT_MEM; b = u; }
    free(last[1].d), last[1] = last[0];
    last[0].s = s, last[0].d = b, last[0].n = m;
    *d = b, *n = m;
    return 0;
}

int kit_build(const kit *k, int i, kit_reader rd, uint8_t **data, size_t *size, const kit_src **bad) {
    const kit_out *o = &k->out[i];
    const uint8_t *p = o->steps, *e = p + o->nsteps;
    uint8_t *b = malloc(o->raw + 1), h[32];
    size_t n = 0;
    int rc = KIT_BAD;
    if (!b) return KIT_MEM;
#define VAR(v) do { uint32_t sh = 0; v = 0; do { if (p >= e || sh > 28) goto end; v |= (uint32_t)(*p & 127) << sh, sh += 7; } while (*p++ & 128); } while (0)
    while (p < e) {
        uint32_t len, no, at;
        VAR(len);
        int copy = len & 1;
        len >>= 1;
        if (len > o->raw - n) goto end;
        if (copy) {
            const uint8_t *s;
            size_t ns;
            VAR(no);
            VAR(at);
            if (no >= (uint32_t)k->nsrc) goto end;
            if ((rc = source(&k->src[no], rd, &s, &ns))) { if (bad) *bad = &k->src[no]; goto end; }
            rc = KIT_BAD;
            if (at > ns || len > ns - at) goto end;
            memcpy(b + n, s + at, len);
        } else {
            if (len > (size_t)(e - p)) goto end;
            memcpy(b + n, p, len), p += len;
        }
        n += len;
    }
    if (n != o->raw) goto end;
    if (o->pack) {
        uint8_t *z = lz11_pack(b, n, o->pack == 2, &n);
        free(b), b = z;
        if (!b) return KIT_MEM;
    }
    sha256(b, n, h);
    if (n != o->size || memcmp(h, o->sha, 32)) goto end;
    *data = b, *size = n;
    return 0;
end:
    free(b);
    return rc;
}

/* ---- code.ips */
typedef struct { uint32_t at; const uint8_t *d; uint32_t n; int rle; } rec;
static int records(const uint8_t *d, size_t n, rec *r, int cap) {
    int c = 0;
    size_t i = 5;
    if (n < 8 || memcmp(d, "PATCH", 5)) return -1;
    while (1) {
        if (n - i < 3) return -1;
        if (!memcmp(d + i, "EOF", 3)) return c;
        if (n - i < 5 || c >= cap) return -1;
        rec *q = &r[c++];
        q->at = (uint32_t)d[i] << 16 | d[i + 1] << 8 | d[i + 2], q->n = d[i + 3] << 8 | d[i + 4], q->rle = !q->n, i += 5;
        if (q->rle) { if (n - i < 3) return -1; q->n = d[i] << 8 | d[i + 1], q->d = d + i, i += 3; }
        else { if (n - i < q->n) return -1; q->d = d + i, i += q->n; }
    }
}
static int same(const rec *a, const rec *b) { return a->at == b->at && a->n == b->n && a->rle == b->rle && !memcmp(a->d, b->d, a->rle ? 3 : a->n); }

int ips_join(const uint8_t *ours, size_t no, const uint8_t *other, size_t nt, uint8_t **out, size_t *size) {
    enum { CAP = 2048 };
    rec *a = malloc(2 * CAP * sizeof *a), *b = a + CAP;
    uint8_t *o = malloc(no + nt);
    int rc = -3, na, nb;
    if (!a || !o) goto end;
    rc = -1, na = records(ours, no, a, CAP), nb = records(other, nt, b, CAP);
    if (na < 0 || nb < 0) goto end;
    rc = -2;
    int n = 0;
    for (int i = 0; i < nb; i++) { /* drop what is the same, stop at what is not */
        int dup = 0;
        for (int k = 0; k < na && !dup; k++) {
            if (same(&b[i], &a[k])) dup = 1;
            else if (b[i].at < a[k].at + a[k].n && a[k].at < b[i].at + b[i].n) goto end;
        }
        if (!dup) b[n++] = b[i];
    }
    size_t w = no - 3;
    memcpy(o, ours, w);
    for (int i = 0; i < n; i++) {
        const rec *q = &b[i];
        uint32_t len = q->rle ? 0 : q->n;
        o[w] = (uint8_t)(q->at >> 16), o[w + 1] = (uint8_t)(q->at >> 8), o[w + 2] = (uint8_t)q->at, o[w + 3] = (uint8_t)(len >> 8), o[w + 4] = (uint8_t)len, w += 5;
        memcpy(o + w, q->d, q->rle ? 3 : len), w += q->rle ? 3 : len;
    }
    memcpy(o + w, "EOF", 3);
    *out = o, o = NULL, *size = w + 3, rc = 0;
end:
    free(a), free(o);
    return rc;
}

int ips_has(const uint8_t *ips, size_t n, const uint8_t *ours, size_t no) {
    rec *a = malloc(4096 * sizeof *a), *b = a + 2048;
    int ok = 0, na = a ? records(ours, no, a, 2048) : -1, nb = a ? records(ips, n, b, 2048) : -1;
    if (na > 0 && nb > 0) {
        ok = 1;
        for (int i = 0; i < na && ok; i++) { ok = 0; for (int k = 0; k < nb && !ok; k++) ok = same(&a[i], &b[k]); }
    }
    free(a);
    return ok;
}

/* ---- CIA */
size_t cia_head(uint8_t out[CIA_HEAD], const uint8_t *tmd, size_t ntmd, const uint8_t *cetk, size_t ncetk, uint64_t tid, unsigned version,
                uint32_t *ids, uint64_t *sizes, int *count) {
    /* both start with a RSA-2048 signature (0x140 bytes) and end with certificates: CP or XS (0x300), CA (0x400).
     * The title list has 0x30 bytes for each content, from 0xB04. */
    if (ntmd < 0xB34 + 0x700) return 0;
    int n = tmd[0x1DE] << 8 | tmd[0x1DF];
    size_t lt = 0xB34 + 0x30 * (size_t)(n - 1);
    uint64_t all = 0;
    if (n < 1 || n > CIA_MAX || ntmd != lt + 0x700 || ncetk != 0x350 + 0x700 || b32(tmd) != 0x10004 || b32(cetk) != 0x10004) return 0;
    if (((uint64_t)b32(tmd + 0x18C) << 32 | b32(tmd + 0x190)) != tid || ((uint64_t)b32(cetk + 0x1DC) << 32 | b32(cetk + 0x1E0)) != tid) return 0;
    if ((unsigned)(tmd[0x1DC] << 8 | tmd[0x1DD]) != version) return 0;
    memset(out, 0, CIA_HEAD);
    for (int i = 0; i < n; i++) {
        const uint8_t *c = tmd + 0xB04 + 0x30 * i;
        if ((c[4] << 8 | c[5]) != i) return 0; /* content index: the bits below */
        ids[i] = b32(c), sizes[i] = (uint64_t)b32(c + 8) << 32 | b32(c + 12), all += sizes[i];
        out[32] |= 0x80 >> i;
    }
    *count = n;
    w32(out, 0x2020), w32(out + 8, 0xA00), w32(out + 12, 0x350), w32(out + 16, (uint32_t)lt);
    w32(out + 24, (uint32_t)all), w32(out + 28, (uint32_t)(all >> 32));
    memcpy(out + 0x2040, cetk + 0x650, 0x400), memcpy(out + 0x2440, cetk + 0x350, 0x300), memcpy(out + 0x2740, tmd + lt, 0x300);
    memcpy(out + 0x2A40, cetk, 0x350);
    memcpy(out + 0x2DC0, tmd, lt);
    return (0x2DC0 + lt + 0x3F) & ~(size_t)0x3F;
}
