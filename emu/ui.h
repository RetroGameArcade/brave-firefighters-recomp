/* Menus drawn on an RGBA canvas (premultiplied alpha) that the Vulkan renderer lays over the picture
 * (vkr_ui_upload): the launcher shown before the game and the pause menu with its pages. Shared by the
 * Linux (SDL) and Windows frontends; they translate their input into UI_KEY_* / UI_MOUSE_* and act on
 * the UI_* results. While the menu is open the mouse belongs to it (hover selects, click activates);
 * the frontends suspend mouse aiming then and resume it when the menu closes. */
#pragma once
#include <stdint.h>

typedef struct {
    int scale, wide, msaa, fullscreen;          /* video */
    int pillarbox;                              /* widescreen: black sides on full-screen 4:3 pictures (title screen) */
    int backface_cull;                          /* do not draw the far side of opaque polygons (as the board does) */
    int stick_speed, pad_mode, invert_y;        /* controls: key stick speed 1..10, gamepad on/off, up/down swapped */
    int lang;                                   /* 0 auto, 1 Traditional Chinese, 2 Japanese, 3 English */
    int region;                                 /* 0 Japan, 1 USA, 2 Export, 3 Australia, 4 Korea */
    int show_launcher;                          /* show the launcher when the program starts */
    int mouse_aim;                              /* the mouse moves the stick (centre of the window = centre), buttons fire */
    int slot;                                   /* save-state slot 1..4 */
    int speed;                                  /* game speed in percent: 100, 50, 25, 10 (slow motion) */
} UiOptions;

typedef struct {
    const char *version;                        /* "0.5" */
    const char *platform;                       /* "Linux", "Steam Deck", "Windows" */
    const char *gpu;                            /* Vulkan device name */
    int blocks;                                 /* recompiled blocks loaded (0 = interpreter) */
    int msaa_gpu;                               /* samples the GPU gave (0 = unknown) */
    const char *pad_name;                       /* connected gamepad, 0 = none */
    const char *rom;                            /* ROM file name, 0 = not found */
    int (*lang)(void);                          /* resolved interface language: 0 zh-TW, 1 ja, 2 en */
    int nbind;                                  /* controls page: action / key pairs */
    const char *bind_act[24], *bind_key[24];
    int slot_used[5];                           /* save-state slots that hold a state (index 1..4) */
    char slot_label[5][64];                     /* per slot: save date/time + frame (language-neutral), empty if none */
} UiInfo;

enum { UI_KEY_UP, UI_KEY_DOWN, UI_KEY_LEFT, UI_KEY_RIGHT, UI_KEY_OK, UI_KEY_BACK, UI_KEY_PREV, UI_KEY_NEXT };
enum { UI_MOUSE_MOVE, UI_MOUSE_LEFT, UI_MOUSE_RIGHT, UI_MOUSE_WHEEL_UP, UI_MOUSE_WHEEL_DOWN };
enum { UI_NONE, UI_START, UI_RESUME, UI_RESET, UI_LAUNCHER, UI_QUIT, UI_VIDEO, UI_FULLSCREEN, UI_REGION, UI_SCREENSHOT, UI_SAVE, UI_SAVESTATE, UI_LOADSTATE, UI_SPEED };
enum { UI_SCREEN_LAUNCHER, UI_SCREEN_PAUSE };

void ui_open(int screen, UiOptions *o, UiInfo *info);   /* the options are edited in place */
void ui_close(void);
int  ui_is_open(void);
int  ui_screen(void);
int  ui_key(int key);                                   /* one UI_* result */
/* Mouse over the menu: (u, v) = position on the UI canvas, 0..1 (the canvas covers the whole
 * letterboxed picture; see bff_canvas_point), aspect = canvas width/height (4:3 or 16:9).
 * Hover selects, left click activates / steps a value forward, right click steps it back
 * (elsewhere: back), wheel adjusts the hovered value or moves the selection. One UI_* result. */
int  ui_mouse(float u, float v, float aspect, int ev);
void ui_render(uint32_t *rgba, int w, int h, double t); /* t = seconds, for the animation */
