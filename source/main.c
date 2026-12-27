/* The two screens. Touch, or D-pad and A; B = back, START = exit. */
#include <stdlib.h>
#include <citro2d.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "app.h"
#include "install.h"

#define RGB(r, g, b) C2D_Color32(r, g, b, 255)
#define INK RGB(40, 44, 52)
#define GREY RGB(130, 134, 142)
#define SLATE RGB(96, 100, 112)
#define GOOD RGB(34, 140, 70)
#define BAD RGB(200, 60, 40)
#define BLUE RGB(40, 92, 190)
#define PAPER RGB(247, 247, 243)
#define WHITE RGB(255, 255, 255)

enum { MAIN, ASK, INFO, DONE, FAIL, FONT, LOST };
enum { A_NONE, A_ALL, A_THEME, A_BADGE, A_NET, A_UNDO, A_LANG, A_EXIT, A_GO, A_BACK, A_REBOOT, A_PREP, A_GM9, A_KEEP, A_RESTORE };
static const int FEAT[] = {[A_ALL] = F_ALL, [A_THEME] = F_THEME, [A_BADGE] = F_BADGE, [A_NET] = F_NET}, NAME[] = {[A_THEME] = T_THEME, [A_BADGE] = T_BADGE, [A_NET] = T_NNID};
static C3D_RenderTarget *top, *bot;
static C2D_TextBuf tb;
static status st;
static int page, sel, want, warned, working, pct;
static int target, net, off; /* what the chosen button does: the features afterwards, NNID and Miiverse made again, it turns one off */
static int restored; /* the original Korean font was put back: a restart is needed */
static int luma_set; /* this run turned Luma3DS settings on */
static char msg[1400], work[320]; /* work: the first line goes above the bar, the rest below it */

/* text that is made narrower when it is wider than max; align 1 = centred in a box of height boxh */
static void text(float x, float y, float s, float max, u32 c, const char *str, float boxh) {
    C2D_Text t;
    float w = 0, h = 0;
    C2D_TextParse(&t, tb, str);
    C2D_TextGetDimensions(&t, s, s, &w, &h);
    float k = w > max ? max / w : 1;
    C2D_TextOptimize(&t);
    if (boxh > 0) C2D_DrawText(&t, C2D_WithColor | C2D_AlignCenter, x + max / 2, y + (boxh - h) / 2, 0.5f, s * k, s, c);
    else C2D_DrawText(&t, C2D_WithColor, x, y, 0.5f, s * k, s, c);
}
static void row(float y, const char *name, int id, u32 c) { text(16, y, 0.5f, 236, INK, name, 0), text(260, y, 0.5f, 130, c, T(id), 0); }
static void luma_row(float y, int name, int v) { row(y, T(name), v < 0 ? T_UNKNOWN : v ? T_ON : T_OFF, v < 0 ? GREY : v ? GOOD : BAD); }

/* 1 = this feature is on and needs nothing more */
static int is_on(int f) { return (st.on & f) == f && !(f & F_NET && st.again); }

typedef struct { int act, x, y, w, h; const char *s; u32 c; } btn;
static int buttons(btn *b) {
    static char label[3][64];
    int n = 0, korean = st.korean;
    if (working) return 0;
    if (page == MAIN) {
        if (korean && st.home == HOME_VERSION && !st.ready) { /* the first time: system apps, then GodMode9 */
            if (st.missing) b[n++] = (btn){A_PREP, 16, 8, 288, 42, T(T_B_PREP), GOOD};
            b[n++] = (btn){A_GM9, 16, st.missing ? 58 : 8, 288, 42, T(T_B_GM9), BLUE};
        } else if (korean && st.home == HOME_VERSION) {
            b[n++] = (btn){A_ALL, 16, 8, 288, 42, T(T_B_ALL), GOOD};
            for (int i = 0; i < 3; i++) {
                int a = A_THEME + i, on = is_on(FEAT[a]);
                snprintf(label[i], sizeof label[i], "%s\n%s", T(NAME[a]), T(on ? T_B_OFF : T_B_ON));
                b[n++] = (btn){a, 16 + i * 98, 58, 92, 58, label[i], on ? SLATE : BLUE};
            }
        }
        if (korean && (st.ready || st.any)) b[n++] = (btn){A_UNDO, 16, 124, 288, 34, T(T_B_UNDO), SLATE};
        if (korean) b[n++] = (btn){A_LANG, 16, 166, 141, 34, T(T_B_LANG), SLATE};
        b[n++] = korean ? (btn){A_EXIT, 163, 166, 141, 34, T(T_B_EXIT), SLATE} : (btn){A_EXIT, 16, 200, 288, 32, T(T_B_EXIT), SLATE};
    } else if (page == ASK) b[n++] = (btn){A_GO, 16, 56, 288, 56, T(T_B_GO), GOOD}, b[n++] = (btn){A_BACK, 16, 128, 288, 56, T(T_B_CANCEL), SLATE};
    else if (page == DONE) b[n++] = (btn){A_REBOOT, 16, 56, 288, 56, T(T_B_REBOOT), GOOD}, b[n++] = (btn){A_BACK, 16, 128, 288, 56, T(T_B_OK), SLATE};
    else if (page == FONT) {
        b[n++] = (btn){A_KEEP, 16, 24, 288, 56, T(T_B_KEEP), GOOD}, b[n++] = (btn){A_RESTORE, 16, 92, 288, 56, T(T_B_RESTORE), BLUE};
        b[n++] = (btn){A_BACK, 16, 160, 288, 56, T(T_B_CANCEL), SLATE};
    } else if (page == LOST) b[n++] = (btn){A_RESTORE, 16, 92, 288, 56, T(T_B_AGAIN), GOOD}; /* nothing else until the console has its font again */
    else b[n++] = (btn){A_BACK, 16, 92, 288, 56, T(T_B_OK), BLUE};
    return n;
}

/* the button above or below (dy), or the next one (dx) */
static int step(const btn *b, int n, int dx, int dy) {
    if (dx) return (sel + n + dx) % n;
    int best = -1, cost = 1 << 30, cx = b[sel].x + b[sel].w / 2;
    for (int i = 0; i < n; i++) {
        int d = (b[i].y - b[sel].y) * dy, c = d * 4 + abs(b[i].x + b[i].w / 2 - cx);
        if (d > 0 && c < cost) cost = c, best = i;
    }
    return best >= 0 ? best : dy > 0 ? 0 : n - 1;
}

static void draw_main(void) {
    int v = st.home == HOME_VERSION;
    text(16, 46, 0.45f, 368, GREY, T(T_SUB), 0);
    if (!st.korean) { text(16, 80, 0.5f, 368, BAD, T(T_REGION_NO), 0); return; }
    char region[80];
    snprintf(region, sizeof region, "%s%s", T(T_REGION_OK), on_emunand() ? " (EmuNAND)" : "");
    text(16, 66, 0.5f, 368, INK, region, 0);
    text(16, 84, 0.5f, 368, v ? INK : BAD, T(v ? T_HOME_OK : T_HOME_NO), 0);
    if (v && !st.ready) {
        text(16, 104, 0.5f, 368, BLUE, T(T_PREP), 0);
        row(120, T(T_P_DL), st.missing ? T_NEEDED : T_DONE_SHORT, st.missing ? BAD : GOOD);
        row(136, T(T_P_GM9), T_NEEDED, BAD);
    } else {
        row(104, T(T_THEME), st.on & F_THEME ? T_ON : T_OFF, st.on & F_THEME ? GOOD : GREY);
        row(120, T(T_BADGE), st.on & F_BADGE ? T_ON : T_OFF, st.on & F_BADGE ? GOOD : GREY);
        row(136, T(T_NNID), st.again ? T_AGAIN : st.on & F_NET ? T_ON : T_OFF, st.again ? BAD : st.on & F_NET ? GOOD : GREY);
    }
    row(158, T(T_NIMBUS), st.nimbus ? T_THERE : T_MISSING, st.nimbus ? GOOD : GREY);
    luma_row(174, T_PATCHING, st.patching);
    luma_row(190, T_MODULES, st.modules);
    if (st.foreign) text(16, 212, 0.5f, 368, BAD, T(T_FOREIGN), 0);
}

static void draw(void) {
    btn b[8];
    int n = buttons(b);
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C2D_TextBufClear(tb);
    C2D_TargetClear(top, PAPER), C2D_TargetClear(bot, RGB(30, 32, 38));
    C2D_SceneBegin(top);
    C2D_DrawRectSolid(0, 0, 0, 400, 40, BLUE);
    text(12, 7, 0.75f, 376, WHITE, "3DS KOR Feature Unlock", 0);
    if (working) {
        char first[128];
        const char *more = strchr(work, '\n');
        snprintf(first, sizeof first, "%.*s", more ? (int)(more - work) : (int)strlen(work), work);
        text(16, 66, 0.6f, 368, INK, first, 0);
        C2D_DrawRectSolid(16, 96, 0, 368, 18, RGB(214, 216, 220));
        C2D_DrawRectSolid(16, 96, 0, 368.0f * pct / 100, 18, GOOD);
        if (more) text(16, 124, 0.5f, 368, SLATE, more + 1, 0);
        text(16, 200, 0.5f, 368, BAD, T(T_KEEP_ON), 0);
    } else if (page == MAIN) draw_main();
    else {
        if (page == FAIL) text(16, 48, 0.65f, 368, BAD, T(T_E), 0);
        text(16, page == FAIL ? 78 : 52, 0.5f, 372, page == LOST ? BAD : INK, msg, 0);
        if (restored && (page == DONE || page == FAIL)) text(16, 218, 0.5f, 372, GOOD, T(T_RESTORED), 0);
        int p = !st.patching, m = target & F_NET && !st.modules; /* off, not merely unknown */
        if (page == DONE && target && (p || m)) {
            text(16, 136, 0.5f, 372, BAD, T(T_LUMA), 0);
            if (p) text(28, 174, 0.5f, 360, INK, "Enable game patching", 0);
            if (m) text(28, p ? 192 : 174, 0.5f, 360, INK, "Enable loading external FIRMs and modules", 0);
        } else if (page == DONE && luma_set) text(16, 150, 0.5f, 372, GOOD, T(T_LUMA_SET), 0);
    }
    C2D_SceneBegin(bot);
    for (int i = 0; i < n; i++) {
        if (i == sel) C2D_DrawRectSolid(b[i].x - 3, b[i].y - 3, 0, b[i].w + 6, b[i].h + 6, RGB(255, 210, 90));
        C2D_DrawRectSolid(b[i].x, b[i].y, 0, b[i].w, b[i].h, b[i].c);
        text(b[i].x + 5, b[i].y, b[i].w < 150 ? 0.52f : 0.6f, b[i].w - 10, WHITE, b[i].s, b[i].h);
    }
    C3D_FrameEnd(0);
}

static void on_progress(int p, const char *what) {
    static u64 last;
    u64 now = osGetTime();
    if (now - last < 60 && !strcmp(work, what)) return;
    last = now, pct = p < 0 ? 0 : p > 100 ? 100 : p;
    if (work != what) snprintf(work, sizeof work, "%s", what);
    aptMainLoop(); /* answers the system; HOME and sleep are off while files are written */
    draw();
}

static void go(int p) { page = p, sel = 0; }
static void say(int p, int id) { snprintf(msg, sizeof msg, "%s", T(id)), go(p); }

static void ask(int act) {
    if (act == A_PREP) { want = act, warned = 2, say(ASK, T_Q_PREP); return; }
    if (act == A_GM9) { snprintf(msg, sizeof msg, "%s%s", T(T_GM9_STEPS), st.missing ? T(T_GM9_FIRST) : ""), go(INFO); return; }
    int f = act == A_UNDO ? F_ALL : FEAT[act];
    want = act;
    off = act == A_UNDO || (act != A_ALL && is_on(f));
    target = act == A_UNDO ? 0 : off ? st.on & ~f : st.on | f;
    net = !off && f & F_NET;
    if (act == A_UNDO && !st.any) say(INFO, T_NOTHING);
    else if (net && !st.nimbus) say(INFO, T_NEED_NIMBUS);
    else if (!off && !warned && (net ? st.foreign : st.foreign_home)) warned = 1, say(ASK, T_Q_FOREIGN);
    else if (off) { /* one feature, or everything */
        warned = 2;
        if (act == A_UNDO) snprintf(msg, sizeof msg, "%s", T(T_Q_UNDO));
        else snprintf(msg, sizeof msg, T(f == F_NET ? T_Q_OFF_NET : T_Q_OFF), T(NAME[act]));
        size_t k = strlen(msg);
        if (st.on & f & F_BADGE) snprintf(msg + k, sizeof msg - k, "%s", T(T_BADGE_OFF));
        go(ASK);
    }
    else warned = 2, say(ASK, act == A_ALL ? T_Q_ALL : act == A_THEME ? T_Q_THEME : act == A_BADGE ? T_Q_BADGE : T_Q_NET);
}

static void run(void) {
    char err[900] = "";
    static const char *const WHAT[] = {[A_ALL] = "everything", [A_THEME] = "themes", [A_BADGE] = "badges", [A_NET] = "nnid and miiverse", [A_UNDO] = "remove all"};
    working = 1, pct = 0, work[0] = 0;
    aptSetHomeAllowed(false), aptSetSleepAllowed(false);
    if (want == A_PREP) {
        int r = do_prepare(on_progress, err, sizeof err);
        aptSetSleepAllowed(true), aptSetHomeAllowed(true);
        working = 0;
        status_get(&st);
        if (!r) st.missing = 0; /* all installed: the system may list them only after a restart (the emulator does) */
        if (!r) snprintf(msg, sizeof msg, "%s%s", T(T_PREP_OK), T(T_GM9_STEPS)), go(INFO);
        else snprintf(msg, sizeof msg, "%s\n\n%s", err, T(T_SAFE)), go(FAIL);
        FILE *f = fopen(APP_DIR "/log.txt", "a");
        if (f) fprintf(f, "prepare: %s %s\n", r ? "failed" : "ok", err), fclose(f);
        return;
    }
    if (target && net && font_replaced(on_progress)) { /* asked once; both answers come back here */
        aptSetSleepAllowed(true), aptSetHomeAllowed(true);
        working = 0;
        say(FONT, T_Q_FONT);
        return;
    }
    int r = !target ? do_undo(on_progress, err, sizeof err) : do_set(target, net, on_progress, err, sizeof err);
    /* a folder could not be replaced: everything out, then once more. Not without Nimbus's file, which must come back first */
    if (r == -2 && target && !do_undo(on_progress, err, sizeof err)) {
        if (target & F_NET && !net && font_replaced(on_progress)) font_keep(); /* not asked before: the answer that changes nothing in the console */
        if ((r = do_set(target, target & F_NET, on_progress, err, sizeof err))) r = -2; /* what was on is off now */
    }
    luma_set = !r && target && luma_fix(target & F_NET);
    aptSetSleepAllowed(true), aptSetHomeAllowed(true);
    working = 0;
    status_get(&st);
    if (!r && want == A_UNDO && st.foreign) snprintf(msg, sizeof msg, "%s%s", T(T_DONE_UNDO), T(T_PUT_BACK)), go(DONE);
    else if (!r) say(DONE, want == A_UNDO ? T_DONE_UNDO : off ? T_DONE_OFF : want == A_ALL ? T_DONE_ALL : want == A_THEME ? T_DONE_THEME : want == A_BADGE ? T_DONE_BADGE : T_DONE_NET);
    else snprintf(msg, sizeof msg, "%s%s%s", err, r == -1 ? "\n\n" : "", r == -1 ? T(T_SAFE) : ""), go(FAIL);
    FILE *f = fopen(APP_DIR "/log.txt", "a");
    if (f) fprintf(f, "%s%s: %s %s\n", WHAT[want], off && want != A_UNDO ? " off" : "", r ? "failed" : "ok", err), fclose(f);
}

/* the original font first, then what was asked for */
static void restore(void) {
    char err[900] = "";
    working = 1, pct = 0, work[0] = 0;
    aptSetHomeAllowed(false), aptSetSleepAllowed(false);
    int r = do_restore(on_progress, err, sizeof err);
    working = 0;
    if (r == -2) { snprintf(msg, sizeof msg, "%s", err), go(LOST); return; } /* HOME and sleep stay off */
    aptSetSleepAllowed(true), aptSetHomeAllowed(true);
    FILE *f = fopen(APP_DIR "/log.txt", "a");
    if (f) fprintf(f, "restore the font: %s %s\n", r ? "failed" : "ok", err), fclose(f);
    if (r) { snprintf(msg, sizeof msg, "%s\n\n%s", err, T(T_SAFE)), go(FAIL); return; }
    restored = 1;
    run();
}

int main(void) {
    gfxInitDefault();
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE), C2D_Init(C2D_DEFAULT_MAX_OBJECTS), C2D_Prepare();
    top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT), bot = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);
    tb = C2D_TextBufNew(4096);
    cfguInit(), amInit();
    mkdir("sdmc:/3ds", 0777), mkdir(APP_DIR, 0777);
    u8 lang = CFG_LANGUAGE_KO;
    CFGU_GetSystemLanguage(&lang);
    int bad = kit_start();
    int emu = on_emunand();
    FILE *f = emu ? fopen(EMU_MARK, "w") : NULL;
    if (f) fputc('0' + emu, f), fclose(f);
    else if (!emu) remove(EMU_MARK);
    status_get(&st);
    if (st.korean) script_fix();
    g_lang = lang != CFG_LANGUAGE_KO || !st.korean; /* other consoles have no Korean letters */
    if (bad) st.home = -1, say(FAIL, T_E_KIT);
    while (aptMainLoop()) {
        hidScanInput();
        u32 k = hidKeysDown();
        btn b[8];
        int n = buttons(b), act = A_NONE;
        if (k & KEY_START && page != LOST) break;
        if (k & KEY_DDOWN) sel = step(b, n, 0, 1);
        if (k & KEY_DUP) sel = step(b, n, 0, -1);
        if (k & KEY_DRIGHT) sel = step(b, n, 1, 0);
        if (k & KEY_DLEFT) sel = step(b, n, -1, 0);
        if (k & KEY_A) act = b[sel].act;
        if (k & KEY_B && page != MAIN && page != LOST) act = A_BACK;
        if (k & KEY_TOUCH) {
            touchPosition t;
            hidTouchRead(&t);
            for (int i = 0; i < n; i++) if (t.px >= b[i].x && t.px < b[i].x + b[i].w && t.py >= b[i].y && t.py < b[i].y + b[i].h) act = b[i].act, sel = i;
        }
        if (act == A_EXIT) break;
        if (act == A_LANG) g_lang ^= 1;
        if ((act >= A_ALL && act <= A_UNDO) || act == A_PREP || act == A_GM9) warned = 0, ask(act);
        if (act == A_GO) { if (warned == 1) ask(want); else run(); }
        if (act == A_KEEP) font_keep(), run();
        if (act == A_RESTORE) restore();
        if (act == A_BACK) go(MAIN);
        if (act == A_REBOOT) { APT_HardwareResetAsync(); break; }
        draw();
    }
    amExit(), cfguExit();
    C2D_TextBufDelete(tb), C2D_Fini(), C3D_Fini(), gfxExit();
    return 0;
}
