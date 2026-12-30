/* Windows frontend settings (braveff.ini next to the exe) and the modal settings window (F10):
 * video (internal resolution, MSAA, 16:9, fullscreen), game (country), stick and gamepad, key bindings. */
#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

enum {
    ACT_UP, ACT_DOWN, ACT_LEFT, ACT_RIGHT,     /* analog stick (the keys move it gradually) */
    ACT_SHOT, ACT_MISSILE, ACT_BOMB,           /* trigger (bullet), lock-on missile, bomb */
    ACT_VR_L, ACT_VR_R,                        /* view-change buttons */
    ACT_START, ACT_COIN, ACT_TEST, ACT_SERVICE, ACT_PAUSE,
    ACT_N
};

typedef struct {
    int scale;          /* internal resolution multiplier, 1..8 */
    int wide;           /* 16:9 */
    int pillarbox;      /* widescreen: black side bars on 4:3-only screens (title) instead of stretched edges */
    int cull;           /* back-face culling of opaque polygons */
    int msaa;           /* antialiasing samples 1 (off), 2, 4, 8 */
    int fullscreen;     /* start in fullscreen (F11 toggles and remembers) */
    int stick_speed;    /* how fast the keys move the stick, 1..10 */
    int pad_mode;       /* gamepad: 0 off, 1 on */
    int invert_y;       /* 1 = up and down swapped (flight-stick style) */
    int lang;           /* interface language: 0 follow Windows, 1 zh-TW, 2 ja, 3 en */
    int launcher;       /* show the launcher at start */
    int mouse_aim;      /* the mouse moves the stick, its buttons fire */
    int slot;           /* save-state slot 1..4 */
    int region;         /* country written to the EEPROM: 0 Japan, 1 USA, 2 Export, 3 Australia, 4 Korea */
    int keys[ACT_N];    /* virtual-key codes */
} Settings;

extern Settings g_set;
extern const char *g_act_names[ACT_N];

void settings_defaults(Settings *s);
void settings_load(void);
int settings_save(void);                 /* 0 = ok */
const wchar_t *settings_dir(void);      /* folder for braveff.ini / braveff.nv / screenshots (ends in \\) */
/* modal settings window; returns 1 if the user accepted (g_set updated and saved).
 * *restart is set when an option needs the program to restart (country). */
int settings_dialog(HINSTANCE hi, HWND parent, int *restart);
extern const wchar_t *g_region_names[5];
int ph_lang(void);                      /* resolved interface language: 0 zh-TW, 1 ja, 2 en */
const wchar_t *TR(const wchar_t *es);   /* legacy Spanish UI string -> current language */
#define T3(zh, ja, en) (ph_lang() == 0 ? (zh) : ph_lang() == 1 ? (ja) : (en))
