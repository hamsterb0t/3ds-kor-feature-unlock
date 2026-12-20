/* Builds the files for the SD Card from the console's own files and data/kit.bin (format: tools/make_kit.py). Plain C, also built by tests/. */
#pragma once
#include <stddef.h>
#include <stdint.h>

typedef struct { uint64_t tid; const char *path; uint8_t npath, lz; uint32_t size; const uint8_t *sha; } kit_src;
typedef struct { uint8_t group, pack, npath; const char *path; uint32_t size; const uint8_t *sha; uint32_t raw, nsteps; const uint8_t *steps; } kit_out;
typedef struct { int nsrc, nout; kit_src src[400]; kit_out out[400]; } kit;

enum { KIT_OK, KIT_NOREAD = -1 /* the console has no such file */, KIT_CHANGED = -2 /* it is not the original */, KIT_MEM = -3, KIT_BAD = -4 };

int kit_open(kit *k, const uint8_t *d, size_t n);
/* A malloc'd file of the console, or NULL. */
typedef uint8_t *(*kit_reader)(uint64_t tid, const char *path, size_t *size);
/* Makes output i: malloc'd in *data. Fails unless every original and the result are exactly as expected. *bad = the source at fault. */
int kit_build(const kit *k, int i, kit_reader rd, uint8_t **data, size_t *size, const kit_src **bad);
void kit_forget(void); /* frees the last source, which is kept between calls */

void sha256(const uint8_t *d, size_t n, uint8_t out[32]);
uint8_t *lz11_unpack(const uint8_t *d, size_t n, size_t *size);

/* Joins two code.ips files for one title (Luma reads only one). Records that both have are written once.
 * 0, -1 = other is damaged, -2 = they change the same place, -3 = no memory */
int ips_join(const uint8_t *ours, size_t no, const uint8_t *other, size_t nt, uint8_t **out, size_t *size);
int ips_has(const uint8_t *ips, size_t n, const uint8_t *ours, size_t no); /* 1 = every record of ours is in ips */

/* First part of a CIA file made of the server's ticket and title list. Returns its size (at most CIA_HEAD), 0 = unexpected files.
 * ids, sizes: the contents in order, *count of them (at most CIA_MAX); they follow the first part one after the other. */
#define CIA_MAX 4
#define CIA_HEAD 0x39C0 /* 0x2DC0 + a title list of CIA_MAX contents (0xB34 + 3 * 0x30), rounded up to 0x40 */
size_t cia_head(uint8_t out[CIA_HEAD], const uint8_t *tmd, size_t ntmd, const uint8_t *cetk, size_t ncetk, uint64_t tid, unsigned version,
                uint32_t *ids, uint64_t *sizes, int *count);
