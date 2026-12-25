/* Luma3DS's settings file, luma/config.ini. Plain C, also built by tests/. */
#pragma once
#include <string.h>

/* Where the value of a setting is in the text, or -1 = the setting is not there */
static inline long luma_at(const char *ini, const char *key) {
    size_t k = strlen(key);
    for (const char *p = ini; p && *p; p = strchr(p, '\n'), p = p ? p + 1 : NULL) {
        while (*p == ' ' || *p == '\t') p++;
        if (strncmp(p, key, k)) continue;
        const char *q = p + k;
        while (*q == ' ' || *q == '\t') q++;
        if (*q++ != '=') continue;
        while (*q == ' ' || *q == '\t') q++;
        return (long)(q - ini);
    }
    return -1;
}
static inline int luma_on(const char *ini, const char *key) { long i = luma_at(ini, key); return i >= 0 && ini[i] == '1'; }
/* Where to write a '1' to turn it on; -1 = it is on already, or its value is not a plain 0 */
static inline long luma_off_at(const char *ini, const char *key) {
    long i = luma_at(ini, key);
    return i >= 0 && ini[i] == '0' && (!ini[i + 1] || strchr(" \t\r\n", ini[i + 1])) ? i : -1;
}
