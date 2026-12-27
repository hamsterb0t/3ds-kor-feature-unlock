/* Reads the console's own files and writes to the SD Card. New files are made in APP_DIR/new first. Only when all of them are ready
 * do they take the place of what was there; that goes to APP_DIR/backup and comes back with "Remove all patches". */
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>
#include "app.h"
#include "install.h"
#include "kit_bin.h"
#include "kor-feature-unlock_gm9.h"
#include "lumacfg.h"
#include "webfont.h"

#define SD "sdmc:/luma/"
#define NEW APP_DIR "/new/"
#define BACK APP_DIR "/backup/"
#define HOME_TID 0x000400300000A902ULL
#define MVS "titles/000400300000BD02"
#define MODULE "sysmodules/0004013000008002.ips"

static kit K;
int kit_start(void) { return kit_open(&K, kit_bin, kit_bin_size); }

/* what we put on the SD Card: whole folders, and one file (MODULE) */
static const char *const UNIT[] = {"titles/000400300000A902", MVS, "titles/000400100002C000", "titles/0004001000027000", "titles/0004003000008B02", "titles/000400300000E302", "titles/000400300000F602", MODULE};
#define UNITS (int)(sizeof UNIT / sizeof *UNIT)
#define IS_FILE(unit) (!strcmp(unit, MODULE))

/* titles of the Korean console whose program we change: only these versions */
static const struct { u64 tid; u16 version; } HAVE[] = {{HOME_TID, HOME_VERSION}, {0x0004001000027000ULL, 7168}, {0x000400300000E302ULL, 22530}, {0x0004013000008002ULL, 23553}};

static const u8 SYSFONT_SHA[4] = {0x8e, 0x45, 0xf1, 0x95}; /* start of the SHA-256 */

/* ---------------------------------------------------------------- files */
static u8 *load(const char *path, size_t *n) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long m = ftell(f);
    rewind(f);
    u8 *b = m >= 0 && m < 0x2000000 ? malloc((size_t)m + 1) : NULL;
    if (b && fread(b, 1, (size_t)m, f) != (size_t)m) free(b), b = NULL;
    fclose(f);
    if (b) b[m] = 0, *n = (size_t)m;
    return b;
}

static int exists(const char *p) { struct stat st; return !stat(p, &st); }

static void parents(const char *path) {
    char t[320];
    snprintf(t, sizeof t, "%s", path);
    for (char *q = t + 6; *q; q++) if (*q == '/') *q = 0, mkdir(t, 0777), *q = '/';
}

static int store(const char *path, const void *d, size_t n) {
    parents(path);
    FILE *f = fopen(path, "wb");
    if (!f) return -1;
    int ok = fwrite(d, 1, n, f) == n;
    return fclose(f) || !ok ? -1 : 0;
}

static int erase(const char *path) {
    DIR *d = opendir(path);
    if (!d) return unlink(path);
    char t[320];
    struct dirent *e;
    int bad = 0;
    while ((e = readdir(d))) {
        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
        if (snprintf(t, sizeof t, "%s/%s", path, e->d_name) >= (int)sizeof t) { bad = 1; continue; }
        bad |= e->d_type == DT_DIR ? erase(t) : unlink(t);
    }
    closedir(d);
    return bad | rmdir(path);
}

/* ---------------------------------------------------------------- files of the console
 * A real console does not let an app read the RomFS of another program, such as the HOME Menu (FS answers D9004676;
 * emulators do not check it). So the GodMode9 script gm9/kor-feature-unlock.gm9 copies the files once to
 * SRC/<title>/<path>, and they are read from there. Every file is checked against its SHA-256 before it is used.
 * Without a copy the title itself is tried: that works for titles that only hold data, and on emulators. */
static u64 g_mounted, g_unread; /* g_unread: the title of the file that could not be read */
static int g_sd;                /* the last file came from SRC */
static char g_why[12];          /* what the system answered when that title could not be opened */
static void unmount(void) { if (g_mounted) romfsUnmount("ksrc"), g_mounted = 0; }
static int mount(u64 tid) {
    unmount();
    Result rc = romfsMountFromTitle(tid, MEDIATYPE_NAND, "ksrc");
    if (R_SUCCEEDED(rc)) { g_mounted = tid; g_why[0] = 0; return 0; }
    snprintf(g_why, sizeof g_why, "%08lX", (u32)rc);
    return -1;
}

static u8 *console_file(u64 tid, const char *path, size_t *n) {
    char p[300];
    snprintf(p, sizeof p, SRC "%016llX/%s", tid, path);
    u8 *d = load(p, n);
    if ((g_sd = d != NULL)) return d;
    if (g_mounted == tid || !mount(tid)) {
        snprintf(p, sizeof p, "ksrc:/%s", path);
        if ((d = load(p, n))) return d;
    }
    g_unread = tid;
    return NULL;
}

/* ---------------------------------------------------------------- what is on the SD Card */
/* 1 = the file is exactly one that the kit makes for this path */
static int made_by_kit(const char *file, const char *path) {
    size_t n;
    u8 h[32], *b = load(file, &n);
    int yes = 0;
    if (!b) return 0;
    sha256(b, n, h);
    free(b);
    for (int i = 0; i < K.nout; i++) if (K.out[i].npath == strlen(path) && !memcmp(K.out[i].path, path, strlen(path))) yes |= !memcmp(h, K.out[i].sha, 32);
    return yes;
}

/* MARK says what we put there. For the HOME Menu and MODULE, where other mods put files as well, it has the SHA-256 of our file:
 * so a file of an older version of this app is known as ours too, and is not kept as the backup of another mod. */
static void mark_path(const char *root, const char *unit, char *out, size_t cap) {
    if (IS_FILE(unit)) snprintf(out, cap, "%ssysmodules/" MARK, root);
    else snprintf(out, cap, "%s%s/" MARK, root, unit);
}

static int file_hex(const char *file, char hex[65]) {
    size_t n;
    u8 h[32], *b = load(file, &n);
    if (!b) return -1;
    sha256(b, n, h);
    free(b);
    for (int i = 0; i < 32; i++) snprintf(hex + 2 * i, 3, "%02x", h[i]);
    return 0;
}

static int write_mark(const char *root, const char *unit, const char *file, int features) {
    char p[320], hex[65] = "", t[256];
    if (file && file_hex(file, hex)) return -1;
    int n = snprintf(t, sizeof t, "Made by 3DS KOR Feature Unlock. Use Remove all patches in the app to take it out.\n");
    if (file) n += snprintf(t + n, sizeof t - n, "sha256 %s\nfeatures %d\n", hex, features);
    mark_path(root, unit, p, sizeof p);
    return store(p, t, (size_t)n);
}

/* 0 = no, otherwise 1 + the features written there */
static int marked(const char *unit, const char *file) {
    char p[320], hex[65], *v;
    size_t n;
    mark_path(SD, unit, p, sizeof p);
    char *t = (char *)load(p, &n), *q = t ? strstr(t, "sha256 ") : NULL;
    int yes = q && !file_hex(file, hex) && !strncmp(q + 7, hex, 64);
    if (yes && (v = strstr(q, "features "))) yes += atoi(v + 9) & F_ALL;
    free(t);
    return yes;
}

static int ours(const char *unit) {
    char p[320], c[320];
    if (IS_FILE(unit)) { snprintf(p, sizeof p, SD "%s", unit); return exists(p) && (marked(unit, p) || made_by_kit(p, unit)); }
    mark_path(SD, unit, p, sizeof p);
    if (!exists(p)) return 0;
    if (strcmp(unit, UNIT[0])) return 1;
    /* the HOME Menu's folder: another mod may have been copied over ours */
    snprintf(p, sizeof p, SD "%s/code.ips", unit), snprintf(c, sizeof c, "%s/code.ips", unit);
    return marked(unit, p) || made_by_kit(p, c);
}

/* 1 = something else is there. Nimbus's own Miiverse file is expected and does not count. */
static int foreign(const char *unit) {
    char p[320];
    snprintf(p, sizeof p, SD "%s", unit);
    if (!exists(p) || ours(unit)) return 0;
    if (IS_FILE(unit)) return 1;
    DIR *d = opendir(p);
    struct dirent *e;
    int n = 0;
    while (d && (e = readdir(d)))
        if (strcmp(e->d_name, ".") && strcmp(e->d_name, "..") && (strcmp(unit, MVS) || strcasecmp(e->d_name, "code.ips"))) n = 1;
    if (d) closedir(d);
    return n;
}

/* Nimbus's own Miiverse code.ips: before us, or kept next to ours. *replaced = Nimbus has put it over ours since */
static u8 *nimbus_file(size_t *n, int *replaced) {
    size_t m, k, mine;
    int part = 0;
    u8 *p, *o, *b = load(SD MVS "/code.ips", &m);
    if (replaced) *replaced = 0;
    if (!b) return NULL;
    while (part < K.nout && !(K.out[part].group & G_JOIN)) part++;
    if (part == K.nout || kit_build(&K, part, console_file, &p, &mine, NULL)) { free(b); return NULL; }
    int joined = ips_has(b, m, p, mine);
    free(p);
    if (joined && (o = load(SD MVS "/nimbus_original.ips", &k))) { free(b); *n = k; return o; }
    if (!joined && replaced) *replaced = ours(MVS);
    *n = m;
    return b;
}

/* the features of our HOME Menu folder: its code.ips is made for exactly these */
static int home_features(void) {
    size_t n;
    u8 h[32], *b;
    int m = marked(UNIT[0], SD "titles/000400300000A902/code.ips"); /* also of another version of this app */
    if (m) return m - 1;
    if (!ours(UNIT[0]) || !(b = load(SD "titles/000400300000A902/code.ips", &n))) return 0;
    sha256(b, n, h);
    free(b);
    for (int i = 0; i < K.nout; i++) if (K.out[i].group & G_EXACT && !memcmp(h, K.out[i].sha, 32)) return K.out[i].group & F_ALL;
    return 0;
}

/* 1 = every title of the kit that is in the console has its copy on the SD Card: the GodMode9 script has run.
 * Titles that only hold data need none (the app reads them itself); titles that are not installed yet do not count. */
static int copies_ready(void) {
    char p[320];
    if (exists(SRC "emunand") != !!on_emunand()) return 0; /* copied from the other NAND */
    u64 seen[48];
    int n = 0;
    for (int i = 0; i < K.nsrc; i++) {
        const kit_src *c = &K.src[i];
        int k = 0;
        while (k < n && seen[k] != c->tid) k++;
        if (k < n || ((c->tid >> 32) & 3) == 3 || !title_there(c->tid)) continue;
        if (n < 48) seen[n++] = c->tid;
        snprintf(p, sizeof p, SRC "%016llX/%.*s", c->tid, c->npath, c->path);
        if (!exists(p)) return 0;
    }
    return 1;
}

void status_get(status *s) {
    memset(s, 0, sizeof *s);
    CFGU_SecureInfoGetRegion(&s->region);
    s->home = title_version(HOME_TID);
    s->korean = s->region == 5 && s->home >= 0;
    int home = home_features(), net = 1;
    s->any = ours(UNIT[0]);
    for (int i = 1; i < UNITS; i++) { int o = ours(UNIT[i]); net &= o, s->any |= o; }
    int again;
    size_t n;
    u8 *b = nimbus_file(&n, &again);
    s->nimbus = b != NULL;
    free(b);
    s->on = home & (F_THEME | F_BADGE);
    if (net && home & F_NET) s->on |= F_NET, s->again = again;
    else s->again = net || home & F_NET; /* only half of it is there */
    /* the HOME Menu's file of an older version of this app: the new one is made when the feature is turned on again */
    if (home & F_NET && !made_by_kit(SD "titles/000400300000A902/code.ips", "titles/000400300000A902/code.ips")) s->again = 1;
    for (int i = 0; i < UNITS; i++) s->foreign += foreign(UNIT[i]);
    s->foreign_home = foreign(UNIT[0]);
    if (exists(US_SET_COPY)) remove(US_SET_CIA); /* the banner is copied: the file is not needed any more */
    if (exists(KR_FONT_COPY)) remove(KR_FONT_CIA);
    s->ready = copies_ready();
    s->missing = titles_missing(0);
    char *ini = (char *)load(SD "config.ini", &n);
    s->patching = ini ? luma_on(ini, "enable_game_patching") : -1;
    s->modules = ini ? luma_on(ini, "enable_external_firm_and_modules") : -1;
    free(ini);
}

/* "Enable loading external FIRMs and modules" also starts what else is there: left alone when that is not only ours */
static int modules_ours(void) {
    static const char *const FIRM[] = {"native_firm.bin", "twl_firm.bin", "agb_firm.bin", "safe_firm.bin"};
    char p[64];
    for (int i = 0; i < 4; i++) { snprintf(p, sizeof p, SD "%s", FIRM[i]); if (exists(p)) return 0; }
    DIR *d = opendir(SD "sysmodules");
    struct dirent *e;
    int other = 0;
    while (d && (e = readdir(d))) other |= strcmp(e->d_name, ".") && strcmp(e->d_name, "..") && strcmp(e->d_name, MARK) && strcasecmp(e->d_name, MODULE + 11);
    if (d) closedir(d);
    return !other;
}

/* One character is changed in place, so the file is never half written. */
int luma_fix(int modules) {
    static const char *const KEY[] = {"enable_game_patching", "enable_external_firm_and_modules"};
    size_t n;
    int done = 0;
    char *ini = (char *)load(SD "config.ini", &n);
    for (int i = 0; ini && i < (modules && modules_ours() ? 2 : 1); i++) {
        long at = luma_off_at(ini, KEY[i]);
        FILE *f = at >= 0 ? fopen(SD "config.ini", "r+b") : NULL;
        if (!f) continue;
        int ok = !fseek(f, at, SEEK_SET) && fputc('1', f) == '1';
        done |= !fclose(f) && ok;
    }
    free(ini);
    return done;
}

void script_fix(void) {
    static const char *const P = "sdmc:/gm9/scripts/kor-feature-unlock.gm9";
    size_t n = 0;
    u8 *b = load(P, &n);
    if (!b || n != kor_feature_unlock_gm9_size || memcmp(b, kor_feature_unlock_gm9, n)) store(P, kor_feature_unlock_gm9, kor_feature_unlock_gm9_size);
    free(b);
}

/* ---------------------------------------------------------------- web font */
/* a file of the console could not be read: how to copy them with GodMode9, and what the system answered */
static void need_gm9(char *err, size_t cap) {
    char code[32];
    snprintf(code, sizeof code, "%016llX%s%s", g_unread, g_why[0] ? " " : "", g_why);
    snprintf(err, cap, T(T_NEED_GM9), code);
}

static progress g_fprog;
static void font_step(int a, int b) { g_fprog(a * 35 / (b ? b : 1), T(T_W_FONT)); }

/* A font that is not the original one, but can be used: Nintendo's of the older title version, or one that somebody installed. */
#define SYSFONT_SIZE 1400192
static u8 *g_other;
static size_t g_nother;
static int g_wrong; /* the title itself, not only a copy, was read and is not the original */
static int g_keep; /* the user keeps that one */

static u8 *font_of(u8 *lz, size_t n, size_t *m) { /* unpacked if it is the original; frees lz */
    u8 h[32], *f = n > 0x80 && !memcmp(lz, "CFNT", 4) ? lz : lz11_unpack(lz, n, m); /* some put it there as it is */
    if (f == lz) *m = n;
    else free(lz);
    if (!f) return NULL;
    sha256(f, *m, h);
    if (!memcmp(h, SYSFONT_SHA, 4)) return f;
    if (*m > 0x80 && !memcmp(f, "CFNT", 4)) free(g_other), g_other = f, g_nother = *m;
    else free(f);
    return NULL;
}
static void drop_other(void) { free(g_other), g_other = NULL, g_nother = 0; }

/* The console's Korean font: the original one got from the server, the copy of the GodMode9 script, or the title itself (it only
 * holds data, so the console lets us read it). A copy that is not the original is of no use and goes; g_other has it then. */
static u8 *stock_font(size_t *m) {
    size_t n;
    u8 *f, *lz = load(KR_FONT_COPY, &n);
    drop_other(), g_wrong = 0;
    if (lz && (f = font_of(lz, n, m))) return f;
    if (lz) remove(KR_FONT_COPY), drop_other();
    for (;;) {
        if (!(lz = console_file(0x0004009B00014202ULL, "cbf_ko-Hang-KR.bcfnt.lz", &n))) return NULL;
        int sd = g_sd;
        if ((f = font_of(lz, n, m))) { drop_other(); return f; }
        g_wrong = !sd;
        if (!sd || remove(SRC "0004009B00014202/cbf_ko-Hang-KR.bcfnt.lz")) return NULL;
    }
}

static void font_note(const char *what) {
    FILE *f = fopen(APP_DIR "/log.txt", "a");
    if (f) fprintf(f, "  font: %s, %lu bytes\n", what, (u32)g_nother), fclose(f);
}

int font_replaced(progress p) {
    size_t m;
    p(0, T(T_W_CHECK));
    if (g_keep) return 0;
    void *room = malloc(0xC00000); /* else the original one could look like another, for want of memory */
    free(room);
    if (!room) return 0;
    u8 *f = stock_font(&m);
    int other = !f && (g_other || g_wrong);
    if (other && g_nother == SYSFONT_SIZE) other = 0, g_keep = 1; /* the older version of the original: nothing to ask */
    if (!f) font_note(other ? "not the original" : g_keep ? "original size" : "not read");
    free(f), drop_other();
    unmount();
    return other;
}
void font_keep(void) { g_keep = 1; }

/* the title itself, not a copy on the SD Card: 2 = the original, 1 = another font, whole, 0 = none, or it cannot be read */
static int font_back(void) {
    size_t n, m;
    u8 *f = NULL, *lz = NULL;
    unmount();
    if (!mount(KR_FONT_TID) && (lz = load("ksrc:/cbf_ko-Hang-KR.bcfnt.lz", &n))) f = font_of(lz, n, &m); /* frees lz */
    int out = f ? 2 : lz != NULL;
    free(f), drop_other(), unmount();
    return out;
}
int do_restore(progress p, char *err, size_t cap) {
    unmount(), drop_other();
    return restore_font(p, font_back, err, cap);
}

/* 0, or -1 and a message */
static int make_font(progress p, char *err, size_t cap) {
    size_t m = 0, nb, nw = 0;
    u8 *font, *base, *web = NULL;
    void *room = malloc(0xC00000); /* so that a failure below is not for want of memory */
    free(room);
    if (!room) { snprintf(err, cap, "%s", T(T_E_MEM)); return -1; }
    g_fprog = p;
    font = stock_font(&m);
    int original = font != NULL;
    if (!font && g_keep && g_other) font = g_other, m = g_nother, g_other = NULL;
    drop_other();
    if (font) {
        if (!(base = console_file(0x0004001B00018202ULL, "font/nintendo.ttf", &nb))) { free(font), need_gm9(err, cap); return -1; }
        web = webfont_make(font, m, base, nb, &nw, font_step, original); /* of the Western font it needs the names only: it may be another one */
        free(base), free(font);
        if (!web && original) { snprintf(err, cap, "%s", T(T_E_FONT)); return -1; }
    }
    if (!web) { /* cannot be read or used: the original one from the server, through the GodMode9 script */
        unmount();
        if (!get_stock_font(p, err, cap)) snprintf(err, cap, "%s", T(T_FONT_GM9));
        return -1;
    }
    int bad = store(NEW "titles/000400100002C000/romfs/font/nintendo.ttf", web, nw) || store(NEW MVS "/romfs/font/nintendo.ttf", web, nw);
    if (bad) snprintf(err, cap, T(T_E_WRITE), "nintendo.ttf");
    free(web);
    return bad ? -1 : 0;
}

/* ---------------------------------------------------------------- putting things in place */
static void backup_name(const char *unit, int i, char *out, size_t cap) {
    const char *b = strrchr(unit, '/') + 1;
    if (i < 2) snprintf(out, cap, BACK "%s", b);
    else snprintf(out, cap, BACK "%s-%d", b, i);
}
static int backups(const char *unit) {
    char p[320];
    int i = 0;
    while (i < 99) { backup_name(unit, i + 1, p, sizeof p); if (!exists(p)) break; i++; }
    return i;
}

/* Takes ours out and brings the newest backup back. */
static int take_out(const char *unit) {
    char p[320], b[320];
    if (!ours(unit)) return 0;
    size_t n = 0;
    u8 *nim = !strcmp(unit, MVS) ? nimbus_file(&n, NULL) : NULL; /* Nimbus may have renewed its file since */
    int bad = 0, k = backups(unit);
    snprintf(p, sizeof p, SD "%s", unit);
    if (erase(p) && exists(p)) bad = 1;
    if (!bad && IS_FILE(unit)) mark_path(SD, unit, b, sizeof b), unlink(b);
    if (!bad && k) backup_name(unit, k, b, sizeof b), bad = rename(b, p) != 0;
    if (!bad && nim) bad = store(SD MVS "/code.ips", nim, n) != 0;
    free(nim);
    return bad;
}

static int put_in(const char *unit) {
    char p[320], q[320], b[320];
    int moved = 0;
    snprintf(p, sizeof p, SD "%s", unit);
    if (ours(unit)) { if (erase(p) && exists(p)) return -1; }
    else if (exists(p)) {
        snprintf(q, sizeof q, SD "%s/" MARK, unit);
        if (!IS_FILE(unit)) unlink(q); /* ours with another mod copied over it: from now on the other's */
        backup_name(unit, backups(unit) + 1, b, sizeof b);
        parents(b);
        if (rename(p, b)) return -1;
        moved = 1;
    }
    parents(p);
    snprintf(q, sizeof q, NEW "%s", unit);
    if (!rename(q, p)) {
        if (IS_FILE(unit)) write_mark(SD, unit, p, F_NET); /* a folder brought its own along */
        return 0;
    }
    if (moved) rename(b, p);
    return -1;
}

/* 1 = output o goes on the SD Card when these features are on. The folders of NNID and Miiverse are made only when net. */
static int wanted(const kit_out *o, int features, int net) {
    size_t k = strlen(UNIT[0]);
    if (o->npath > k && !memcmp(o->path, UNIT[0], k) && o->path[k] == '/') return o->group & G_EXACT ? (o->group & F_ALL) == features : (o->group & features) != 0;
    return net && o->group & F_NET;
}

/* kit_build(), and what can be put right when it fails: a copy on the SD Card that is not the original goes (then the title itself
 * is read, where the console allows it), and an app that is only saved on the SD Card is fetched again. *own = such a copy was
 * of an app of the Korean system. 1 = the message is in err already */
static int build_one(int i, u8 **d, size_t *m, const kit_src **bad, const kit_src **own, progress p, char *err, size_t cap) {
    static u64 renewed[8];
    static int nr;
    char path[320];
    int mem = 0, r;
    *own = NULL;
    for (;;) {
        *bad = NULL;
        r = kit_build(&K, i, console_file, d, m, bad);
        if (r == KIT_MEM && !mem++) { kit_forget(); continue; }
        if (r != KIT_CHANGED || !*bad) return r;
        u64 tid = (*bad)->tid;
        int sd = g_sd, k = 0;
        if (sd) {
            snprintf(path, sizeof path, SRC "%016llX/%.*s", tid, (*bad)->npath, (*bad)->path);
            if (remove(path)) return r;
            if (((tid >> 32) & 3) == 3) continue; /* only data: the title itself comes next */
        }
        while (k < nr && renewed[k] != tid) k++;
        if (k == nr && nr < 8) {
            unmount();
            int x = title_renew(tid, p, err, cap);
            if (x < 0) return 1;
            if (!x) { renewed[nr++] = tid; continue; }
        }
        if (!sd) return r;
        *own = *bad;
    }
}

/* -1 = the message is in err */
static int build_files(int features, int net, const u8 *nim, size_t nnim, progress p, char *err, size_t cap) {
    int n = 0, done = 0;
    char path[320], why[200];
    if (net && make_font(p, err, cap)) return -1; /* first: it is the most likely to need something from the user */
    for (int i = 0; i < K.nout; i++) n += wanted(&K.out[i], features, net);
    for (int i = 0; i < K.nout; i++) {
        const kit_out *o = &K.out[i];
        if (!wanted(o, features, net)) continue;
        u8 *d;
        size_t m;
        const kit_src *bad, *own;
        if (!(done & 3)) p(net ? 35 + done * 60 / n : done * 95 / n, T(T_W_FILES));
        done++;
        int r = build_one(i, &d, &m, &bad, &own, p, err, cap);
        if (r > 0) return -1;
        if (r) {
            if (own) bad = own;
            if (bad) snprintf(why, sizeof why, "%016llX %.*s", bad->tid, bad->npath, bad->path);
            if (r == KIT_NOREAD && bad && !own) need_gm9(err, cap);
            else if (own || (r == KIT_CHANGED && bad && g_sd)) snprintf(err, cap, T(T_E_DUMP), why);
            else if (r == KIT_CHANGED && bad && bad->tid == HOME_TID) snprintf(err, cap, "%s", T(T_E_HOME));
            else if (bad && r != KIT_MEM) snprintf(err, cap, T(T_E_CHANGED), why);
            else snprintf(err, cap, "%s", T(r == KIT_MEM ? T_E_MEM : T_E_KIT));
            return -1;
        }
        snprintf(path, sizeof path, NEW "%.*s", o->npath, o->path);
        int x;
        if (o->group & G_JOIN) { /* Luma3DS reads one code.ips for each title: Nimbus's and ours become one */
            u8 *j;
            size_t nj, nkept;
            x = ips_join(d, m, nim, nnim, &j, &nj);
            u8 *kept = x == -1 ? load(SD MVS "/nimbus_original.ips", &nkept) : NULL; /* Nimbus's file is damaged: the one we kept */
            if (kept && !(x = ips_join(d, m, kept, nkept, &j, &nj))) nim = kept, nnim = nkept;
            free(d);
            if (x) { free(kept), snprintf(err, cap, "%s", T(x == -3 ? T_E_MEM : x == -1 ? T_E_NIMBUS : T_E_NIMBUS2)); return -1; }
            x = store(NEW MVS "/code.ips", j, nj) || store(NEW MVS "/nimbus_original.ips", nim, nnim);
            free(j), free(kept);
        } else x = store(path, d, m), free(d);
        if (x) { snprintf(err, cap, T(T_E_WRITE), path); return -1; }
    }
    for (int i = 0; i < (net ? UNITS : 1); i++) {
        snprintf(path, sizeof path, NEW "%s", UNIT[i]);
        if (!IS_FILE(UNIT[i]) && write_mark(NEW, UNIT[i], i ? NULL : NEW "titles/000400300000A902/code.ips", features)) { snprintf(err, cap, T(T_E_WRITE), path); return -1; }
    }
    return 0;
}

int do_set(int features, int net, progress p, char *err, size_t cap) {
    u8 *nim = NULL;
    size_t nnim = 0;
    int rc = -1;
    net = net && features & F_NET;
    p(0, T(T_W_CHECK));
    for (int i = 0; i < (net ? 4 : 1); i++) {
        int v = title_version(HAVE[i].tid);
        if (v != HAVE[i].version) { char t[24]; snprintf(t, sizeof t, "%016llX", HAVE[i].tid); snprintf(err, cap, T(T_E_VERSION), t, v, HAVE[i].version); return -1; }
    }
    if (exists(APP_DIR "/new")) erase(APP_DIR "/new"); /* left by a run that was cut off */
    remove(APP_DIR "/0004001000021000.part"), remove(APP_DIR "/0004009B00014202.part");
    FS_ArchiveResource res;
    if (R_SUCCEEDED(FSUSER_GetArchiveResource(&res, SYSTEM_MEDIATYPE_SD)) && (u64)res.freeClusters * res.clusterSize < 0x1000000) { snprintf(err, cap, "%s", T(T_E_SD)); return -1; }
    if (net) {
        if (!(nim = nimbus_file(&nnim, NULL))) { snprintf(err, cap, "%s", T(T_NEED_NIMBUS)); return -1; }
        if (install_missing(p, err, cap)) goto end;
    }
    if (build_files(features, net, nim, nnim, p, err, cap)) goto end;
    rc = 0;
    for (int i = 0; i < UNITS && !rc; i++) {
        p(96 + i / 2, T(T_W_SWAP));
        if (i && !net && features & F_NET) continue; /* NNID and Miiverse stay as they are */
        int bad = 1;
        for (int t = 0; t < 3 && bad; t++) {
            if (t) svcSleepThread(300000000LL);
            bad = net || !i ? put_in(UNIT[i]) : take_out(UNIT[i]);
        }
        if (bad) {
            for (int k = 0; k < i; k++) take_out(UNIT[k]); /* half of it would not work */
            snprintf(err, cap, T(T_E_SWAP), UNIT[i]);
            rc = -2;
        }
    }
end:
    unmount(), kit_forget(), free(nim);
    if (exists(APP_DIR "/new")) erase(APP_DIR "/new");
    return rc;
}

int do_prepare(progress p, char *err, size_t cap) {
    p(0, T(T_W_CHECK));
    int r = install_missing(p, err, cap) ? -1 : 0;
    titles_missing(1);
    return r;
}

int do_undo(progress p, char *err, size_t cap) {
    int rc = 0;
    for (int i = 0; i < UNITS; i++) {
        p(i * 100 / UNITS, T(T_W_UNDO));
        if (take_out(UNIT[i])) snprintf(err, cap, T(T_E_SWAP), UNIT[i]), rc = -2;
    }
    unmount(), kit_forget();
    return rc;
}
