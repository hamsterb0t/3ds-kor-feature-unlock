/* Installs the system apps that a Korean console lacks, straight from Nintendo's update server. */
#pragma once
#include "app.h"

int title_version(u64 tid); /* in the console's memory, -1 = not there */
int title_there(u64 tid);   /* installed, or saved on the SD Card for the GodMode9 script (the US System Settings) */
int on_emunand(void);       /* Luma3DS started the console from an EmuNAND: its number, 1 to 4 */
int install_missing(progress p, char *err, size_t cap); /* 0 = all there now, otherwise a message in err */
/* Installs the original Korean font over the one that is there: see do_restore() in app.h. All of it is downloaded and checked first,
 * and the system replaces the title itself: the app never deletes it. look(): 2 = the original can be
 * read, 1 = another font is there and whole, 0 = neither. 0 = done, -1 = not done, -2 = the console is without a font: call again. */
int restore_font(progress p, int (*look)(void), char *err, size_t cap);
int get_stock_font(progress p, char *err, size_t cap);  /* saves the original Korean font as KR_FONT_CIA. 0 = done */
/* The copy from an app that is saved on the SD Card only (the US System Settings) was not the original: saves that app again.
 * 1 = it is not such an app, 0 = done, -1 = a message in err */
int title_renew(u64 tid, progress p, char *err, size_t cap);
int titles_missing(int log); /* how many of the system apps to install are not there yet */
