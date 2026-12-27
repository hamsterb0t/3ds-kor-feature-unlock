/* See install.h. The title lists (tmd) are pinned by their SHA-256; the console checks every content against them when it installs. */
#include "install.h"
#include <arpa/inet.h>
#include <errno.h>
#include <malloc.h>
#include <netdb.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include <strings.h>
#include <sys/socket.h>

/* The app speaks HTTP itself instead of using the system's HTTP service: Nimbus patches that service to send every
 * *.nintendowifi.net address to Pretendo, which has no copy of the update server (the console then answers D8A0A046). */
#define HOST "nus.cdn.c.shop.nintendowifi.net"
#define CDN "/ccs/download/"
#define CHUNK 0x10000
#define WAIT 20000 /* ms without data before a download is given up */
#define SOC_SIZE 0x100000

static const struct { u64 tid; u16 version; u32 size; u8 sha[32]; } NEED[] = { /* size: of the contents */
    /* NNID settings and the files its pages share */
    {0x000400100002C000ULL, 3072, 5001216, {0xf7, 0x90, 0x63, 0xca, 0x19, 0x10, 0x80, 0x4b, 0x49, 0xd9, 0x4d, 0x79, 0xa6, 0x83, 0xfa, 0x9d, 0x55, 0xd2, 0x2d, 0xce, 0xdf, 0x93, 0xcd, 0xac, 0xff, 0x58, 0x20, 0xfd, 0xb3, 0x6c, 0xb2, 0xbe}},
    {0x0004001B00018002ULL, 9216, 3063808, {0xe3, 0x55, 0x34, 0x6d, 0x7a, 0xc2, 0x7d, 0xb9, 0x68, 0x6b, 0x1b, 0x21, 0xab, 0x70, 0xf0, 0x09, 0xbc, 0x8b, 0xcc, 0x2b, 0xef, 0x82, 0xa2, 0xbc, 0x3a, 0x5c, 0x32, 0xd1, 0x2a, 0x30, 0xf3, 0x74}},
    {0x0004001B00018102ULL, 1025, 946176, {0x69, 0xd9, 0x5b, 0x76, 0x00, 0xef, 0xd8, 0x66, 0x02, 0xe9, 0x7c, 0xb2, 0x18, 0x79, 0x8c, 0x7e, 0xb6, 0x25, 0xae, 0x57, 0xf2, 0xde, 0xc2, 0xc8, 0xbf, 0x23, 0x11, 0xac, 0x23, 0x5d, 0x19, 0xa4}},
    {0x0004001B00018202ULL, 2050, 11980800, {0x50, 0x32, 0xfa, 0x29, 0x29, 0xc9, 0x14, 0xf3, 0x69, 0x63, 0x26, 0x82, 0x16, 0x97, 0x90, 0x8d, 0xbd, 0xa6, 0x10, 0x75, 0x5c, 0x99, 0xff, 0x7d, 0xe6, 0xe0, 0x97, 0x25, 0x05, 0xc2, 0x4c, 0xcf}},
    /* Miiverse, posting, drawing */
    {0x000400300000BD02ULL, 4096, 4931584, {0x38, 0x3b, 0xb4, 0xba, 0x8c, 0x41, 0x98, 0xe0, 0xa8, 0x82, 0x9a, 0x38, 0xe9, 0x87, 0x1c, 0x4a, 0x1a, 0xcc, 0x20, 0x62, 0x78, 0x42, 0x49, 0x15, 0xc9, 0x28, 0xb2, 0xf3, 0xcb, 0xad, 0x2a, 0xf2}},
    {0x0004003000008B02ULL, 6, 1167360, {0x90, 0x91, 0x2f, 0x0d, 0x07, 0x7f, 0xe5, 0x22, 0xd1, 0x75, 0x0a, 0x09, 0xd3, 0xbe, 0x2a, 0xbf, 0x2d, 0xa0, 0x68, 0x88, 0xaf, 0xd0, 0x7c, 0xbf, 0xa3, 0xfd, 0x28, 0x07, 0x10, 0x34, 0x65, 0xfa}},
    {0x000400300000F602ULL, 3072, 819200, {0x2c, 0xc7, 0x3c, 0xd9, 0x33, 0xdc, 0x9c, 0x4d, 0xda, 0x5a, 0x0f, 0x80, 0x48, 0xca, 0x43, 0x69, 0x61, 0x43, 0x2b, 0x81, 0x8b, 0x3e, 0x24, 0xb5, 0x31, 0x02, 0xb3, 0xb7, 0x11, 0x4c, 0xf7, 0x37}},
    /* the US System Settings, saved on the SD Card only (US_SET_CIA): their banner (top screen) shows the NNID button.
     * Two contents, the second is the manual. */
    {0x0004001000021000ULL, 11265, 5246976, {0x09, 0x1d, 0xcb, 0xf1, 0xf8, 0x95, 0x2f, 0x68, 0x88, 0xf9, 0x11, 0x29, 0x17, 0xbb, 0x3b, 0x0c, 0x20, 0xbe, 0x53, 0xa0, 0xbc, 0x28, 0xf7, 0x00, 0x31, 0x14, 0xae, 0x2a, 0xdd, 0xc4, 0x8c, 0x8a}},
    /* the Korean system font, saved on the SD Card only and only when asked for (get_stock_font) */
    {KR_FONT_TID, 1024, 545280, {0x02, 0x47, 0x22, 0x39, 0x2f, 0x74, 0x72, 0xe1, 0xde, 0x9f, 0x00, 0xe9, 0xfc, 0x6a, 0xff, 0x12, 0xc4, 0xdb, 0x8a, 0x10, 0x62, 0xc6, 0x7e, 0x26, 0x95, 0xc6, 0xd8, 0xef, 0x9c, 0x45, 0x8e, 0x01}},
};
#define NEEDS (int)(sizeof NEED / sizeof *NEED)

static int sd_exists(const char *p) { struct stat s; return !stat(p, &s); }
static int g_font; /* the font is wanted, too */
static int unasked(int i) { return NEED[i].tid == KR_FONT_TID && !g_font; }
static int sd_only(int i) { return NEED[i].tid == US_SET_TID || NEED[i].tid == KR_FONT_TID; }
/* 1 = nothing to do for this one */
static int there(int i) {
    if (NEED[i].tid == KR_FONT_TID) return sd_exists(KR_FONT_CIA);
    if (sd_only(i)) return sd_exists(US_SET_COPY) || sd_exists(US_SET_CIA);
    return title_version(NEED[i].tid) >= NEED[i].version;
}

int title_there(u64 tid) {
    return title_version(tid) >= 0 || (tid == US_SET_TID && sd_exists(US_SET_CIA));
}

int on_emunand(void) {
    s64 out = 0;
    /* Luma3DS: bootConfig, bit 0 = the NAND it started (what System Settings shows as Sys or Emu), bits 1 and 2 = which EmuNAND.
     * Not 0x203: that one only says that Luma3DS itself came from the SD Card. */
    return R_SUCCEEDED(svcGetSystemInfo(&out, 0x10000, 5)) && out & 1 ? 1 + (int)(out >> 1 & 3) : 0;
}

int title_version(u64 tid) {
    AM_TitleInfo i;
    return R_SUCCEEDED(AM_GetTitleInfo(MEDIATYPE_NAND, 1, &tid, &i)) ? i.version : -1;
}

/* what happened on the network, for log.txt: a failed download says only one code */
static void note(const char *fmt, ...) {
    FILE *f = fopen(APP_DIR "/log.txt", "a");
    if (!f) return;
    va_list a;
    va_start(a, fmt);
    fputs("  net: ", f), vfprintf(f, fmt, a), fputc('\n', f);
    va_end(a);
    fclose(f);
}

static progress g_prog;
static u32 g_got, g_all;
static char g_what[96];
static struct in_addr g_ip;
static int g_resolved;

/* one download: without a sink into buf (cap bytes); with one, the file goes to that install at pos, not longer than want.
 * Then buf (CHUNK bytes) collects the data and it is written in whole CHUNKs: a real console takes the encrypted content only
 * in aligned pieces (AM answers E0E083F2 to the pieces that come from the network; emulators do not check it). */
typedef struct { u8 *buf; u32 cap, total, want, fill; Handle sink; u64 pos; } dl;

static u64 g_tlast;  /* when the screen was last told */
static u32 g_glast, g_speed; /* g_got then; bytes a second */

static void size_mb(char *o, size_t n, u32 b) { snprintf(o, n, "%lu.%lu", b >> 20, ((b & 0xFFFFF) * 10) >> 20); }

/* how far this file and all of them are, how fast, how long still */
static void show(const dl *d) {
    u64 now = osGetTime();
    int end = d->total == d->want;
    if (now - g_tlast < 300 && !end) return;
    if (now > g_tlast) {
        u32 now_speed = (u32)((u64)(g_got - g_glast) * 1000 / (now - g_tlast));
        g_speed = g_speed ? (g_speed * 3 + now_speed) / 4 : now_speed;
    }
    g_tlast = now, g_glast = g_got;
    char a[16], b[16], c[16], e[16], left[48], text[300];
    u32 rest = g_all - g_got, t = g_speed ? rest / g_speed : 0;
    if (!g_speed) snprintf(left, sizeof left, "%s", T(T_W_ETA));
    else if (t >= 60) snprintf(left, sizeof left, T(T_W_MIN), t / 60, t % 60);
    else snprintf(left, sizeof left, T(T_W_SEC), t);
    size_mb(a, sizeof a, d->total), size_mb(b, sizeof b, d->want), size_mb(c, sizeof c, g_got), size_mb(e, sizeof e, g_all);
    int pct = (int)((u64)d->total * 100 / d->want);
    snprintf(text, sizeof text, "%s\n", g_what);
    snprintf(text + strlen(text), sizeof text - strlen(text), T(T_W_DL_DETAIL), a, b, pct, c, e, g_speed >> 10, left);
    g_prog(pct, text);
}

static Result flush(dl *d) {
    u32 w = 0;
    if (!d->fill) return 0;
    Result r = FSFILE_Write(d->sink, &w, d->pos, d->buf, d->fill, 0);
    if (R_FAILED(r)) return r;
    if (w != d->fill) return -3;
    d->pos += d->fill, d->fill = 0;
    return 0;
}

/* p may be where the data already is: buf + total, or with a sink buf + fill */
static Result take(dl *d, const u8 *p, u32 n) {
    if (n > (d->sink ? d->want : d->cap) - d->total) return -2;
    if (!d->sink) {
        if (p != d->buf + d->total) memmove(d->buf + d->total, p, n);
        d->total += n;
        if (d->want && d->total <= d->want) g_got += n, show(d);
        return 0;
    }
    while (n) {
        u32 k = CHUNK - d->fill < n ? CHUNK - d->fill : n;
        if (p != d->buf + d->fill) memmove(d->buf + d->fill, p, k);
        d->fill += k, d->total += k, g_got += k, p += k, n -= k;
        if (d->fill == CHUNK) { Result r = flush(d); if (R_FAILED(r)) return r; }
    }
    show(d);
    return 0;
}

/* a failed step: 0xE1ss0000 | errno, and a line in log.txt */
static Result failed(int step, const char *path) {
    static const char *const NAME[] = {"", "dns", "socket", "connect", "send", "receive", "header"};
    int e = errno;
    note("%s %s: errno %d", NAME[step], path, e);
    return (Result)(0xE1000000u | (u32)step << 16 | (e & 0xFFFF));
}

static int readable(int s) { struct pollfd p = {s, POLLIN, 0}; return poll(&p, 1, WAIT) > 0; }

/* GET HOST CDN path. Returns an error of the console, one of failed(), or -(status of the server). */
static Result fetch(const char *path, u8 *buf, u32 cap, u32 *got, Handle sink, u64 pos, u32 want) {
    static char head[0x1000];
    dl d = {buf, cap, 0, want, 0, sink, pos};
    u32 have = 0, len = 0, st = 0;
    int haslen = 0, chunked = 0, s, k;
    Result r = 0;
    char *end = NULL;
    *got = 0;
    if (!g_resolved) {
        struct hostent *h = gethostbyname(HOST);
        if (!h || h->h_addrtype != AF_INET || !h->h_addr_list[0]) { note("dns failed (%d)", h_errno); return (Result)0xE1010000u; }
        memcpy(&g_ip, h->h_addr_list[0], 4), g_resolved = 1;
        note("server %s", inet_ntoa(g_ip));
    }
    if ((s = socket(AF_INET, SOCK_STREAM, IPPROTO_IP)) < 0) return failed(2, path);
    struct sockaddr_in a = {.sin_family = AF_INET, .sin_port = htons(80), .sin_addr = g_ip};
    if (connect(s, (struct sockaddr *)&a, sizeof a)) { r = failed(3, path); goto out; }
    k = snprintf(head, sizeof head, "GET " CDN "%s HTTP/1.1\r\nHost: " HOST "\r\nUser-Agent: CTR/P/1.0.0/r61631\r\nConnection: close\r\n\r\n", path);
    if (send(s, head, k, 0) != k) { r = failed(4, path); goto out; }
    while (!end) { /* the header */
        if (have == sizeof head - 1) { errno = 0; r = failed(6, path); goto out; }
        if (!readable(s) || (k = recv(s, head + have, sizeof head - 1 - have, 0)) <= 0) { r = failed(5, path); goto out; }
        have += k, head[have] = 0;
        end = strstr(head, "\r\n\r\n");
    }
    *end = 0;
    if (sscanf(head, "HTTP/1.%*d %lu", &st) != 1) { errno = 0; r = failed(6, path); goto out; }
    if (st != 200) { note("%s: status %lu", path, st); r = -(Result)(st ? st : 1); goto out; }
    for (char *l = strstr(head, "\r\n"); l; l = strstr(l + 2, "\r\n")) {
        if (!strncasecmp(l + 2, "Content-Length:", 15)) len = strtoul(l + 17, NULL, 10), haslen = 1;
        if (!strncasecmp(l + 2, "Transfer-Encoding:", 18)) chunked = 1;
    }
    if (chunked) { errno = 0; r = failed(6, path); goto out; }
    end += 4;
    if (R_FAILED(r = take(&d, (u8 *)end, have - (u32)(end - head)))) goto out;
    while (!haslen || d.total < len) {
        u8 *to = sink ? buf + d.fill : buf + d.total;
        u32 room = sink ? CHUNK - d.fill : cap - d.total;
        if (!room) { r = -2; break; }
        if (!readable(s) || (k = recv(s, to, room, 0)) < 0) { r = failed(5, path); break; }
        if (!k) { if (haslen) errno = 0, r = failed(5, path); break; } /* closed before the end */
        if (R_FAILED(r = take(&d, to, (u32)k))) break;
    }
    if (R_SUCCEEDED(r) && sink) r = flush(&d);
out:
    closesocket(s);
    *got = d.total;
    return r;
}

/* If the console is not online yet: like Luma3DS's "force connection", ask ac:u to connect with the saved settings and keep the
 * session open while downloading. */
static int g_ac;
static void online(void) {
    u32 st = 0, wifi = 0;
    Result r = acInit(), c = 0, w = 0;
    if (R_FAILED(r)) { note("ac %08lX", r); return; }
    g_ac = 1;
    ACU_GetStatus(&st), ACU_GetWifiStatus(&wifi);
    note("status %lu, wifi %lu", st, wifi);
    if (st == 3) return;
    acuConfig cfg = {0};
    Handle ev = 0;
    ACU_CreateDefaultConfig(&cfg);
    ACU_SetNetworkArea(&cfg, 2);
    ACU_SetAllowApType(&cfg, AC_AP_TYPE_SLOT1 | AC_AP_TYPE_SLOT2 | AC_AP_TYPE_SLOT3);
    ACU_SetRequestEulaVersion(&cfg);
    if (R_FAILED(svcCreateEvent(&ev, RESET_ONESHOT))) return;
    if (R_SUCCEEDED(c = ACU_ConnectAsync(&cfg, ev))) w = svcWaitSynchronization(ev, 60000000000LL);
    svcCloseHandle(ev);
    for (int i = 0; i < 50 && (R_FAILED(ACU_GetStatus(&st)) || st != 3); i++) svcSleepThread(100000000LL); /* up to 5 more seconds */
    u32 last = 0;
    ACU_GetLastErrorCode(&last);
    note("connect %08lX, wait %08lX, status %lu, last error %lu", c, w, st, last);
}

/* the socket service for the downloads */
static u32 *g_soc;
static Result net_open(progress p) {
    p(0, T(T_W_CONNECT));
    online();
    g_soc = memalign(0x1000, SOC_SIZE);
    Result r = g_soc ? socInit(g_soc, SOC_SIZE) : -1;
    if (R_SUCCEEDED(r)) return 0;
    note("soc %08lX", r), free(g_soc);
    if (g_ac) acExit(), g_ac = 0;
    return r;
}
static void net_close(void) {
    socExit(), free(g_soc), g_resolved = 0;
    if (g_ac) acExit(), g_ac = 0;
}

static int nand_full(u64 need) {
    FS_ArchiveResource res;
    return R_SUCCEEDED(FSUSER_GetArchiveResource(&res, SYSTEM_MEDIATYPE_CTR_NAND)) && (u64)res.freeClusters * res.clusterSize < need + 0x400000ULL;
}

/* 0, or the id of a message; *code goes with it */
static int install(int i, u8 *buf, Result *code) {
    static u8 tmd[0x2000], cetk[0x1000], head[CIA_HEAD];
    char url[160];
    u32 nt = 0, nk = 0, ids[CIA_MAX], n = 0, w = 0;
    u64 sizes[CIA_MAX], size = 0, tid = NEED[i].tid, at;
    int nc = 0;
    size_t nh;
    u8 h[32];
    Handle cia;
    FS_Archive sd = 0;
    char part[64], whole[64]; /* complete files only get the real name */
    snprintf(part, sizeof part, "/3ds/kor-feature-unlock/%016llX.part", tid), snprintf(whole, sizeof whole, "/3ds/kor-feature-unlock/%016llX.cia", tid);
    snprintf(url, sizeof url, "%016llX/tmd.%u", tid, NEED[i].version);
    if (R_FAILED(*code = fetch(url, tmd, sizeof tmd, &nt, 0, 0, 0))) return T_E_NET;
    snprintf(url, sizeof url, "%016llX/cetk", tid);
    if (R_FAILED(*code = fetch(url, cetk, sizeof cetk, &nk, 0, 0, 0))) return T_E_NET;
    sha256(tmd, nt, h);
    if (memcmp(h, NEED[i].sha, 32) || !(nh = cia_head(head, tmd, nt, cetk, nk, tid, NEED[i].version, ids, sizes, &nc))) return T_E_SERVER;
    for (int k = 0; k < nc; k++) size += sizes[k];
    if (size != NEED[i].size) return T_E_SERVER;
    if (sd_only(i)) {
        if (R_FAILED(*code = FSUSER_OpenArchive(&sd, ARCHIVE_SDMC, fsMakePath(PATH_EMPTY, "")))) return T_E_INSTALL;
        FSUSER_DeleteFile(sd, fsMakePath(PATH_ASCII, part));
        *code = FSUSER_OpenFile(&cia, sd, fsMakePath(PATH_ASCII, part), FS_OPEN_WRITE | FS_OPEN_CREATE, 0);
        if (R_FAILED(*code)) { FSUSER_CloseArchive(sd); return T_E_INSTALL; }
    } else if (R_FAILED(*code = AM_StartCiaInstall(MEDIATYPE_NAND, &cia))) return T_E_INSTALL;
#define GIVE_UP(m) do { if (sd) FSFILE_Close(cia), FSUSER_DeleteFile(sd, fsMakePath(PATH_ASCII, part)), FSUSER_CloseArchive(sd); else AM_CancelCIAInstall(cia); return m; } while (0)
    *code = FSFILE_Write(cia, &w, 0, head, nh, 0);
    if (R_FAILED(*code) || w != nh) GIVE_UP(T_E_INSTALL);
    at = nh;
    for (int k = 0; k < nc; at += sizes[k++]) { /* the contents, one after the other */
        snprintf(url, sizeof url, "%016llX/%08lX", tid, ids[k]);
        g_tlast = osGetTime(), g_glast = g_got;
        *code = fetch(url, buf, CHUNK, &n, cia, at, (u32)sizes[k]);
        if (R_FAILED(*code) || n != sizes[k]) { note("%s: %08lX, %lu of %llu", url, *code, n, sizes[k]); GIVE_UP(T_E_NET); }
    }
#undef GIVE_UP
    if (sd) {
        FSFILE_Close(cia);
        *code = FSUSER_RenameFile(sd, fsMakePath(PATH_ASCII, part), sd, fsMakePath(PATH_ASCII, whole));
        FSUSER_CloseArchive(sd);
        return R_FAILED(*code) ? T_E_INSTALL : 0;
    }
    return R_FAILED(*code = AM_FinishCiaInstall(cia)) ? T_E_INSTALL : 0;
}

int titles_missing(int log) {
    int n = 0;
    for (int i = 0; i < NEEDS; i++) {
        int v = title_version(NEED[i].tid);
        if (unasked(i) || there(i)) continue;
        n++;
        if (log) note("missing %016llX: %d", NEED[i].tid, v);
    }
    return n;
}

int install_missing(progress p, char *err, size_t cap) {
    int todo[NEEDS], n = 0, rc = 0;
    u64 nand = 0;
    g_all = g_got = g_speed = 0, g_prog = p;
    for (int i = 0; i < NEEDS; i++) {
        if (unasked(i)) continue;
        if (sd_only(i)) {
            if (!there(i)) todo[n++] = i, g_all += NEED[i].size;
            continue;
        }
        int v = title_version(NEED[i].tid);
        if (v == NEED[i].version) continue;
        if (v > NEED[i].version) {
            char t[24];
            snprintf(t, sizeof t, "%016llX", NEED[i].tid);
            snprintf(err, cap, T(T_E_VERSION), t, v, NEED[i].version);
            return -1;
        }
        todo[n++] = i, g_all += NEED[i].size, nand += NEED[i].size;
    }
    if (!n) return 0;
    if (nand && nand_full(nand)) { snprintf(err, cap, "%s", T(T_E_NAND)); return -1; }
    Result r = net_open(p);
    if (R_FAILED(r)) { snprintf(err, cap, T(T_E_NET), r); return -1; }
    u8 *buf = malloc(CHUNK);
    if (!buf) snprintf(err, cap, "%s", T(T_E_MEM)), rc = -1;
    for (int k = 0; k < n && !rc; k++) {
        u32 start = g_got;
        int m = 0;
        Result code = 0;
        snprintf(g_what, sizeof g_what, T(T_W_DOWNLOAD), k + 1, n);
        for (int again = 0; again < 3; again++) { /* a weak connection: start this one over */
            g_got = start;
            p(0, g_what);
            m = install(todo[k], buf, &code);
            if (!m || m == T_E_SERVER) break;
            svcSleepThread(1000000000LL);
        }
        if (m) snprintf(err, cap, T(m), code), rc = -1;
    }
    free(buf);
    net_close();
    return rc;
}

int get_stock_font(progress p, char *err, size_t cap) {
    g_font = 1;
    int r = install_missing(p, err, cap);
    g_font = 0;
    return r;
}

int title_renew(u64 tid, progress p, char *err, size_t cap) {
    int i = 0;
    while (i < NEEDS && NEED[i].tid != tid) i++;
    if (i == NEEDS || !sd_only(i) || tid == KR_FONT_TID) return 1; /* a title in the console is never deleted */
    note("renew %016llX", tid);
    return install_missing(p, err, cap) ? -1 : 0;
}

/* ---------------------------------------------------------------- the original Korean font over another one */
static const u8 KR_TICKET_SHA[32] = {0xd2, 0x2b, 0xf1, 0xb3, 0x32, 0x48, 0x0c, 0xc9, 0xc8, 0x6e, 0x74, 0xbf, 0xe9, 0x40, 0x65, 0xe7, 0xf5, 0xe2, 0x83, 0xf0, 0xdb, 0xe4, 0x13, 0xb9, 0xb9, 0x65, 0x75, 0xbd, 0x9d, 0xc4, 0x59, 0xbe};
static const u8 KR_CONTENT_SHA[32] = {0x8b, 0xf8, 0x11, 0xaa, 0x0a, 0xc9, 0x34, 0x9b, 0xb2, 0x64, 0x8f, 0x22, 0x6e, 0xa4, 0x65, 0x71, 0x94, 0xdd, 0xdb, 0x19, 0xce, 0xf6, 0x48, 0xb0, 0xa0, 0xab, 0x71, 0xd0, 0xd6, 0x35, 0x00, 0x13}; /* the content as the server sends it */

/* 1 = the console surely lacks it. From the whole list, so that a console that does not answer never looks like that. */
static int font_absent(void) {
    u32 n = 0, got = 0;
    if (R_FAILED(AM_GetTitleCount(MEDIATYPE_NAND, &n)) || !n || n > 4096) return 0;
    u64 *t = malloc(n * sizeof *t);
    int out = t && R_SUCCEEDED(AM_GetTitleList(&got, MEDIATYPE_NAND, n, t)) && got == n;
    for (u32 i = 0; out && i < got; i++) if (t[i] == KR_FONT_TID) out = 0;
    free(t);
    return out;
}

static int power_low(void) {
    u8 level = 5, charging = 0;
    bool plug = false;
    if (R_FAILED(ptmuInit())) return 0; /* unknown */
    Result r = PTMU_GetBatteryLevel(&level);
    PTMU_GetBatteryChargeState(&charging), PTMU_GetAdapterState(&plug);
    ptmuExit();
    return R_SUCCEEDED(r) && level < 2 && !charging && !plug;
}

/* downloaded and checked. Kept while the console is without the font: no Wi-Fi is needed to try again. */
static u8 *g_kr, g_krhead[CIA_HEAD];
static size_t g_krnh; /* 0 = not there yet */
static u32 g_krsize;
static int g_seen; /* the font could be read before. If not, that it cannot be read now says nothing */

/* 0, or the id of a message */
static int kr_get(int i, Result *code) {
    static u8 tmd[0x2000], cetk[0x1000];
    char url[80];
    u8 h[32], k[32];
    u32 nt = 0, nk = 0, n = 0, ids[CIA_MAX];
    u64 sizes[CIA_MAX];
    int nc = 0;
    size_t nh;
    snprintf(url, sizeof url, "%016llX/tmd.%u", KR_FONT_TID, NEED[i].version);
    if (R_FAILED(*code = fetch(url, tmd, sizeof tmd, &nt, 0, 0, 0))) return T_E_NET;
    snprintf(url, sizeof url, "%016llX/cetk", KR_FONT_TID);
    if (R_FAILED(*code = fetch(url, cetk, sizeof cetk, &nk, 0, 0, 0))) return T_E_NET;
    sha256(tmd, nt, h), sha256(cetk, nk, k);
    if (memcmp(h, NEED[i].sha, 32) || memcmp(k, KR_TICKET_SHA, 32) || !(nh = cia_head(g_krhead, tmd, nt, cetk, nk, KR_FONT_TID, NEED[i].version, ids, sizes, &nc)) ||
        nc != 1 || sizes[0] != g_krsize) return T_E_SERVER;
    snprintf(url, sizeof url, "%016llX/%08lX", KR_FONT_TID, ids[0]);
    g_tlast = osGetTime(), g_glast = g_got;
    if (R_FAILED(*code = fetch(url, g_kr, g_krsize, &n, 0, 0, g_krsize))) return T_E_NET;
    if (n != g_krsize) { *code = (Result)0xE1050000u; return T_E_NET; }
    sha256(g_kr, g_krsize, h);
    if (memcmp(h, KR_CONTENT_SHA, 32)) { *code = (Result)0xE1080000u; return T_E_NET; } /* damaged on the way */
    g_krnh = nh;
    return 0;
}

/* Gives it to the system. over: with the call that replaces a title. */
static Result kr_put(int over) {
    Handle cia;
    u32 w = 0;
    Result r = over ? AM_StartCiaInstallOverwrite(&cia, MEDIATYPE_NAND) : AM_StartCiaInstall(MEDIATYPE_NAND, &cia);
    if (R_FAILED(r)) return r;
    r = FSFILE_Write(cia, &w, 0, g_krhead, g_krnh, 0);
    if (R_SUCCEEDED(r) && w != g_krnh) r = -3;
    for (u32 at = 0; R_SUCCEEDED(r) && at < g_krsize; at += CHUNK) {
        u32 k = g_krsize - at < CHUNK ? g_krsize - at : CHUNK;
        r = FSFILE_Write(cia, &w, g_krnh + at, g_kr + at, k, 0);
        if (R_SUCCEEDED(r) && w != k) r = -3;
    }
    if (R_FAILED(r)) { AM_CancelCIAInstall(cia); return r; }
    return AM_FinishCiaInstall(cia);
}

/* what the console has now. A list of titles alone does not say it: a title can be there and be damaged, or be listed late */
static int font_now(int (*look)(void)) {
    int s = look();
    for (int k = 0; !s && k < 2; k++) svcSleepThread(300000000LL), s = look();
    return s;
}

int restore_font(progress p, int (*look)(void), char *err, size_t cap) {
    int i = 0, m = 0, now;
    Result r = -1;
    while (NEED[i].tid != KR_FONT_TID) i++;
    if (!g_krnh) { /* not while the console is without the font: then only installing helps */
        if (power_low()) { snprintf(err, cap, "%s", T(T_E_POWER)); return -1; }
        void *room = malloc(0xC00000); /* so that a font that cannot be read below is not for want of memory */
        free(room);
        if (!room) { snprintf(err, cap, "%s", T(T_E_MEM)); return -1; }
        g_seen = font_now(look) != 0;
        g_krsize = NEED[i].size;
        if (nand_full(g_krsize)) { snprintf(err, cap, "%s", T(T_E_NAND2)); return -1; }
        if (!(g_kr = malloc(g_krsize))) { snprintf(err, cap, "%s", T(T_E_MEM)); return -1; }
        g_all = g_krsize, g_speed = 0, g_prog = p;
        snprintf(g_what, sizeof g_what, "%s", T(T_W_RESTORE));
        if (R_FAILED(r = net_open(p))) m = T_E_NET;
        else {
            for (int again = 0; again < 3; again++) { /* a weak connection: once more */
                if (again) svcSleepThread(1000000000LL);
                g_got = 0;
                p(0, g_what);
                m = kr_get(i, &r);
                if (!m || m == T_E_SERVER) break;
            }
            net_close();
        }
        if (m) { free(g_kr), g_kr = NULL, note("restore: %08lX", r), snprintf(err, cap, T(m), r); return -1; }
    }
    p(100, T(T_W_RESTORE));
    r = -1;
    now = 1;
    for (int k = 0; k < 5 && now != 2; k++) {
        if (k > 1 && (now == 1 || (!g_seen && !font_absent()))) break; /* the old font is still there and whole: both ways were tried */
        if (k) svcSleepThread(500000000LL);
        int over = !(k & 1) && !font_absent();
        r = kr_put(over), now = font_now(look);
        note("restore: %s: %08lX, font %s", over ? "overwrite" : "install", r, now == 2 ? "original" : now ? "another" : "missing or damaged");
        if (R_SUCCEEDED(r) && now != 2) r = (Result)0xE1090000u;
    }
    if (!now && (g_seen || font_absent())) { snprintf(err, cap, T(T_LOST), r); return -2; } /* what was downloaded stays in memory */
    free(g_kr), g_kr = NULL, g_krnh = 0;
    if (now != 2) { snprintf(err, cap, T(T_E_RESTORE), r); return -1; }
    return 0;
}
