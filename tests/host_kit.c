/* host_kit <kit.bin> <folder with <TID>/<path of the original>> <out folder> : builds every file as the app does */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../source/kit.h"
static const char *root;
static uint8_t *rd(const char *p, size_t *n) { FILE *f = fopen(p, "rb"); if (!f) return NULL; fseek(f, 0, 2); *n = ftell(f); rewind(f); uint8_t *b = malloc(*n + 1); if (fread(b, 1, *n, f) != *n) exit(2); fclose(f); return b; }
static uint8_t *reader(uint64_t t, const char *path, size_t *n) { char p[600]; snprintf(p, sizeof p, "%s/%08X%08X/%s", root, (unsigned)(t >> 32), (unsigned)t, path); return rd(p, n); }
static kit k;
int main(int c, char **v) {
    size_t n;
    uint8_t *d = rd(v[1], &n);
    if (c < 4 || kit_open(&k, d, n)) return puts("kit: bad"), 1;
    root = v[2];
    int bad = 0;
    for (int i = 0; i < k.nout; i++) {
        uint8_t *o; size_t m; const kit_src *s = NULL; char p[600];
        int r = kit_build(&k, i, reader, &o, &m, &s);
        if (r) { printf("%.*s: %d %.*s\n", k.out[i].npath, k.out[i].path, r, s ? s->npath : 0, s ? s->path : ""); bad++; continue; }
        snprintf(p, sizeof p, "%s/%03d", v[3], i);
        FILE *f = fopen(p, "wb"); fwrite(o, 1, m, f); fclose(f); free(o);
        printf("ok %d %d %.*s\n", i, k.out[i].group, k.out[i].npath, k.out[i].path);
    }
    for (size_t cut = 0; cut < n; cut += cut < 4096 ? 1 : 997) { uint8_t *t = malloc(cut + 1); memcpy(t, d, cut); if (!kit_open(&k, t, cut)) bad++, puts("cut kit accepted"); free(t); }
    kit_forget();
    return bad != 0;
}
