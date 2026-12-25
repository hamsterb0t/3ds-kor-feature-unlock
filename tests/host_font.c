/* host_font <font.bcfnt, unpacked> <Western nintendo.ttf> <out.ttf> [any: not the original font] */
#include <stdio.h>
#include <stdlib.h>
#include "../source/webfont.h"
static uint8_t *rd(const char *p, size_t *n) { FILE *f = fopen(p, "rb"); if (!f) exit(2); fseek(f, 0, 2); *n = ftell(f); rewind(f); uint8_t *b = malloc(*n); if (fread(b, 1, *n, f) != *n) exit(2); fclose(f); return b; }
int main(int c, char **v) { size_t a, b, n; (void)c; uint8_t *x = rd(v[1], &a), *y = rd(v[2], &b), *o = webfont_make(x, a, y, b, &n, NULL, c < 5); if (!o) return puts("failed"), 1; FILE *f = fopen(v[3], "wb"); fwrite(o, 1, n, f); fclose(f); return 0; }
