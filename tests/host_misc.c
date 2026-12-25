/* host_misc join <ours.ips> <other.ips> <out> | cia <tid> <version> <tmd> <cetk> <out> | self */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../source/kit.h"
#include "../source/lumacfg.h"
static uint8_t *rd(const char *p, size_t *n) { FILE *f = fopen(p, "rb"); if (!f) exit(2); fseek(f, 0, 2); *n = ftell(f); rewind(f); uint8_t *b = malloc(*n + 1); if (fread(b, 1, *n, f) != *n) exit(2); fclose(f); return b; }
static void wr(const char *p, const uint8_t *d, size_t n) { FILE *f = fopen(p, "wb"); fwrite(d, 1, n, f); fclose(f); }
static int fails;
static void ok(int x, int line) { if (!x) printf("FAIL line %d\n", line), fails++; }
#define OK(x) ok((x) != 0, __LINE__)
static int self(void) {
    uint8_t h[32], *o;
    size_t n;
    static const uint8_t abc[4] = {0xba, 0x78, 0x16, 0xbf}, two[4] = {0x24, 0x8d, 0x6a, 0x61};
    sha256((const uint8_t *)"abc", 3, h), OK(!memcmp(h, abc, 4));
    sha256((const uint8_t *)"abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq", 56, h), OK(!memcmp(h, two, 4));
    const uint8_t a[] = "PATCH\0\0\x10\0\2ABEOF", b[] = "PATCH\0\0\x20\0\0\0\5xEOF", c[] = "PATCH\0\0\x11\0\2ZZEOF", d[] = "PATCH\0\0\x0E\0\0\0\3xEOF", e[] = "PATCH\0\0\x0E\0\2ABEOF";
#define L(x) (sizeof(x) - 1)
    OK(!ips_join(a, L(a), b, L(b), &o, &n)), OK(n == 23 && !memcmp(o, "PATCH\0\0\x10\0\2AB\0\0\x20\0\0\0\5xEOF", 23)), OK(ips_has(o, n, a, L(a)) && ips_has(o, n, b, L(b)) && !ips_has(o, n, c, L(c)));
    uint8_t *p; size_t m;
    OK(!ips_join(a, L(a), o, n, &p, &m) && m == n && !memcmp(o, p, n)), free(p); /* joined twice: the same */
    OK(ips_join(a, L(a), c, L(c), &p, &m) == -2), OK(ips_join(a, L(a), d, L(d), &p, &m) == -2);
    OK(!ips_join(a, L(a), e, L(e), &p, &m)), free(p); /* next to each other */
    for (size_t i = 0; i < n; i++) { uint8_t *t = malloc(i + 1); memcpy(t, o, i); OK(ips_join(a, L(a), t, i, &p, &m) == -1); free(t); }
    free(o);
    const uint8_t z[] = {0x11, 9, 0, 0, 0x40, 'a', 0x70, 0x00, 'b'}, w[] = {0x11, 9, 0, 0, 0x80, 0x70, 0x00};
    OK((o = lz11_unpack(z, 9, &n)) && n == 9 && !memcmp(o, "aaaaaaaaab", 9)), free(o);
    OK(!lz11_unpack(w, 7, &n));
    for (size_t i = 0; i < 8; i++) { uint8_t *t = malloc(i + 1); memcpy(t, z, i); OK(!lz11_unpack(t, i, &n)); free(t); }
    const char *ini = "[boot]\r\n; enable_game_patching = 0\r\nenable_game_patching = 0\r\nenable_external_firm_and_modules=1\nx_enable = 0\nodd = 01\nlast = 0";
    long at = luma_off_at(ini, "enable_game_patching");
    OK(at > 0 && ini[at] == '0' && ini[at + 1] == '\r' && !strncmp(ini + at - 23, "enable_game_patching = 0", 24));
    OK(!luma_on(ini, "enable_game_patching") && luma_on(ini, "enable_external_firm_and_modules") && luma_off_at(ini, "enable_external_firm_and_modules") == -1);
    OK(luma_off_at(ini, "odd") == -1 && luma_off_at(ini, "enable") == -1 && luma_off_at(ini, "missing") == -1 && luma_off_at("", "x") == -1);
    OK(luma_off_at(ini, "last") == (long)strlen(ini) - 1);
    puts(fails ? "host_misc: FAILED" : "host_misc: ok");
    return fails != 0;
}
int main(int c, char **v) {
    size_t a, b, n; uint8_t *o;
    if (c == 2 && !strcmp(v[1], "self")) return self();
    if (c == 5 && !strcmp(v[1], "join")) { uint8_t *x = rd(v[2], &a), *y = rd(v[3], &b); int r = ips_join(x, a, y, b, &o, &n); if (!r) wr(v[4], o, n); printf("%d\n", r); return r != 0; }
    if (c == 7 && !strcmp(v[1], "cia")) { uint8_t *x = rd(v[4], &a), *y = rd(v[5], &b); uint8_t h[CIA_HEAD]; uint32_t id[CIA_MAX]; uint64_t cs[CIA_MAX]; int k = 0; n = cia_head(h, x, a, y, b, strtoull(v[2], 0, 16), atoi(v[3]), id, cs, &k); if (n) wr(v[6], h, n); printf("%zu", n); for (int i = 0; i < k; i++) printf(" %08x %llu", (unsigned)id[i], (unsigned long long)cs[i]); printf("\n"); return !n; }
    return 2;
}
