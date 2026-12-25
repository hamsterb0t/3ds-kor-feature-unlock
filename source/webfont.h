/* The web pages of the NNID settings and of Miiverse need a TrueType font with Korean letters. This makes one from the
 * console's own Korean system font: each letter's picture becomes an outline. Plain C, also built by tests/. */
#pragma once
#include <stddef.h>
#include <stdint.h>

/* cfnt: the unpacked system font (cbf_ko-Hang-KR.bcfnt). base: the Western font of the same pages, only for its "name" table.
 * If it has none, the new font has no names. original: the font is Nintendo's (checked by its SHA-256): anything unusual is an error.
 * Otherwise the font may be one that was installed over it. step(done, total) may be NULL. Returns a malloc'd font and its size, or NULL. */
uint8_t *webfont_make(const uint8_t *cfnt, size_t n, const uint8_t *base, size_t nbase, size_t *size, void (*step)(int, int), int original);
