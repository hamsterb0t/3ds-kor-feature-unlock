/* 3DS KOR Feature Unlock: turns on themes, badges, the NNID settings and Miiverse on a Korean 3DS. */
#pragma once
#include <3ds.h>
#include "kit.h"

#define APP_DIR "sdmc:/3ds/kor-feature-unlock"
#define SRC APP_DIR "/source/"
/* The US System Settings are only saved here, never installed: the GodMode9 script takes their banner out of this file */
#define US_SET_TID 0x0004001000021000ULL
#define US_SET_CIA APP_DIR "/0004001000021000.cia"
#define US_SET_COPY SRC "0004001000021000/exefs/banner"
/* The original Korean system font, for a console whose own one was replaced or is gone: saved here only, like the US settings.
 * The copy has a place of its own, which the script never clears */
#define KR_FONT_TID 0x0004009B00014202ULL
#define KR_FONT_CIA APP_DIR "/0004009B00014202.cia"
#define KR_FONT_COPY SRC "stock/cbf_ko-Hang-KR.bcfnt.lz"
#define EMU_MARK APP_DIR "/emunand" /* there while the app runs on an EmuNAND, with its number (1 to 4) in it: the GodMode9 script then copies from that one */
#define MARK "kor-feature-unlock.txt" /* in every title folder that is ours */

/* ---- text.c: Korean and English */
enum {
    T_SUB, T_REGION_OK, T_REGION_NO, T_HOME_OK, T_HOME_NO, T_THEME, T_BADGE, T_NNID, T_ON, T_OFF, T_UNKNOWN, T_AGAIN, T_NIMBUS, T_THERE, T_MISSING, T_PATCHING, T_MODULES, T_FOREIGN,
    T_B_ALL, T_B_ON, T_B_OFF, T_B_UNDO, T_B_PREP, T_B_GM9, T_PREP, T_P_DL, T_P_GM9, T_NEEDED, T_DONE_SHORT, T_B_LANG, T_B_EXIT, T_B_GO, T_B_CANCEL, T_B_OK, T_B_REBOOT,
    T_Q_ALL, T_Q_THEME, T_Q_BADGE, T_Q_NET, T_Q_OFF /* %s */, T_Q_OFF_NET, T_Q_UNDO, T_Q_FOREIGN, T_NEED_NIMBUS, T_NOTHING,
    T_W_CHECK, T_W_CONNECT, T_W_DOWNLOAD /* %d %d */, T_W_DL_DETAIL /* %s %s %d %s %s %lu %s */, T_W_MIN /* %lu %lu */, T_W_SEC /* %lu */, T_W_ETA, T_W_FILES, T_W_FONT, T_W_SWAP, T_W_UNDO, T_KEEP_ON,
    T_Q_PREP, T_PREP_OK, T_GM9_STEPS, T_GM9_FIRST, T_DONE_ALL, T_DONE_THEME, T_DONE_BADGE, T_DONE_NET, T_DONE_OFF, T_DONE_UNDO, T_PUT_BACK, T_BADGE_OFF, T_LUMA,
    T_E, T_E_NAND, T_E_SD, T_E_NET /* %08lX */, T_E_SERVER, T_E_INSTALL /* %08lX */, T_E_VERSION /* %s %d %d */, T_NEED_GM9 /* %s */, T_E_DUMP /* %s */, T_E_CHANGED /* %s */, T_E_HOME,
    T_E_MEM, T_E_WRITE /* %s */, T_E_NIMBUS, T_E_NIMBUS2, T_E_FONT, T_E_SWAP /* %s */, T_E_KIT, T_SAFE, T_FONT_GM9, T_LUMA_SET,
    T_Q_FONT, T_B_KEEP, T_B_RESTORE, T_W_RESTORE, T_E_RESTORE, T_E_POWER, T_E_NAND2, T_RESTORED, T_LOST, T_B_AGAIN, T_N
};
extern int g_lang; /* 0 Korean, 1 English */
const char *T(int id);

/* ---- console.c */
enum { F_THEME = 1, F_BADGE = 2, F_NET = 4 /* NNID and Miiverse */, F_ALL = 7,
       G_EXACT = 8 /* in the kit: the HOME Menu's code.ips for exactly these features */, G_JOIN = 16 /* our part of Miiverse's code.ips */ };
typedef struct {
    u8 region;
    int korean;            /* Korean region and the Korean HOME Menu: the Korean firmware */
    int home;              /* version of the HOME Menu, -1 = not there */
    int on;                /* features that are on */
    int again;             /* NNID and Miiverse must be turned on again: Nimbus has replaced its Miiverse file, half of it is there, or an older version of this app made it */
    int any;               /* something of ours is on the SD Card */
    int nimbus;            /* its Miiverse file is there */
    int patching, modules; /* Luma3DS settings, -1 = no settings file on the SD Card */
    int foreign;           /* places we need that hold files of something else */
    int foreign_home;      /* one of them is the HOME Menu's: themes or custom HOME Menus */
    int ready;             /* the GodMode9 copies are there for every title of the console that the app reads */
    int missing;           /* system apps for NNID and Miiverse still to install */
} status;
void status_get(status *s);
int luma_fix(int modules); /* turns the Luma3DS settings on that are off. 1 = it changed something */
void script_fix(void);     /* puts the GodMode9 script of this version on the SD Card if it is missing or another one */

#define HOME_VERSION 15361
typedef void (*progress)(int percent, const char *what);
/* err: a message for the user. 0 = all done, -1 = the SD Card is as before (system apps may have been installed), -2 = in between */
/* Puts the files of these features on the SD Card and takes the others out. net = make the NNID and Miiverse files again
 * (installs what is missing); without it they stay as they are. */
int do_set(int features, int net, progress p, char *err, size_t cap);
/* The Korean font that the NNID and Miiverse files are made from: 1 = the console has another one than Nintendo's (a Korean and
 * Japanese font installed over it), and there is no copy of the original on the SD Card. Then the user chooses: */
int font_replaced(progress p);
void font_keep(void);      /* do_set() makes them from the font that is there */
/* puts Nintendo's own font back into the console. 0 = done, -1 = the message is in err, -2 = the console has no Korean font now:
 * it must stay on and this be called again (nothing is downloaded then) */
int do_restore(progress p, char *err, size_t cap);
int do_undo(progress p, char *err, size_t cap);
int do_prepare(progress p, char *err, size_t cap); /* step 1 of the first time: only installs the system apps */
int kit_start(void);
