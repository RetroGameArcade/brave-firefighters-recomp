#pragma once
/* Brave Firefighters hose controls, shared by the frontends.
 * JVS: 1P analog 0 = aim X, analog 1 = aim Y (2P: 2/3), absolute coordinates,
 * low = left/up (0x0000), centre 0x8000, right/down 0xffff.
 * Switches per player: PUSH1 0x0200 = WATER, PUSH2 0x0100 = OUT OF SCREEN,
 * PUSH3 0x0080 = FOG, START 0x8000, SERVICE 0x4000.
 * Outputs: 0x40 = 1P nozzle vibration, 0x08 = 2P nozzle vibration. */
#include "mie.h"
enum { BFF_BTN_WATER = 0x0200, BFF_BTN_OFFSCREEN = 0x0100, BFF_BTN_FOG = 0x0080,
       BFF_BTN_START = 0x8000, BFF_BTN_SERVICE = 0x4000 };
enum { BFF_OUT_1P_VIB = 0x40, BFF_OUT_2P_VIB = 0x08 };

typedef struct {
    float u, v;            /* aim position in picture coordinates, 0..1 (may exceed = offscreen) */
    float pad_u, pad_v;    /* last gamepad aim (movement detection) */
    int owner;             /* 0 none, 1 mouse, 2 pad, 3 keys: last mover owns the aim */
    int offscreen;         /* send OUT OF SCREEN this frame */
    int init;
} BffAim;

/* Window/client point -> 4:3 picture coordinates, honouring letterbox/pillarbox
 * and the widescreen centre crop (854 wide, 640 picture centred). Returns 1 when
 * the point is on the picture. */
static inline int bff_picture_point(float mx, float my, float ww, float wh, int wide,
                                    float *u, float *v) {
    float dw = ww, dh = wide ? ww * 9.0f / 16.0f : ww * 3.0f / 4.0f;
    if (dh > wh) { dh = wh; dw = wide ? wh * 16.0f / 9.0f : wh * 4.0f / 3.0f; }
    float dx = (ww - dw) / 2, dy = (wh - dh) / 2;
    float pu = (mx + 0.5f - dx) / dw, pv = (my + 0.5f - dy) / dh;
    if (wide) pu = (pu * 854.0f - 107.0f) / 640.0f;
    *u = pu; *v = pv;
    return pu >= 0 && pu < 1 && pv >= 0 && pv < 1;
}

/* Window/client point -> UI canvas coordinates, 0..1: the menu canvas is stretched over the
 * whole letterboxed picture (960x720, or 1280x720 when wide), so unlike bff_picture_point
 * there is no 640-wide centre crop to undo. Returns 1 when the point is on the canvas. */
static inline int bff_canvas_point(float mx, float my, float ww, float wh, int wide,
                                   float *u, float *v) {
    float dw = ww, dh = wide ? ww * 9.0f / 16.0f : ww * 3.0f / 4.0f;
    if (dh > wh) { dh = wh; dw = wide ? wh * 16.0f / 9.0f : wh * 4.0f / 3.0f; }
    float dx = (ww - dw) / 2, dy = (wh - dh) / 2;
    *u = (mx + 0.5f - dx) / dw; *v = (my + 0.5f - dy) / dh;
    return *u >= 0 && *u < 1 && *v >= 0 && *v < 1;
}

static inline uint16_t bff_analog(float u) {
    if (u < 0) u = 0; if (u > 1) u = 1;
    return (uint16_t)(u * 65535.0f + 0.5f);
}

static inline void bff_aim_init(BffAim *a) {
    if (!a->init) { a->u = a->v = a->pad_u = a->pad_v = 0.5f; a->init = 1; }
}

/* Mouse moved to picture point (u,v); on_picture from bff_picture_point. */
static inline void bff_aim_mouse(BffAim *a, float u, float v, int on_picture) {
    bff_aim_init(a);
    float du = u - a->u, dv = v - a->v;
    if (du < 0) du = -du; if (dv < 0) dv = -dv;
    if (a->owner != 1 || du > 0.001f || dv > 0.001f) { a->owner = 1; a->u = u; a->v = v; }
    a->offscreen = a->owner == 1 && !on_picture;
}

/* Gamepad absolute aim (u,v in 0..1); takes over when it moves. */
static inline void bff_aim_pad(BffAim *a, float u, float v) {
    bff_aim_init(a);
    float du = u - a->pad_u, dv = v - a->pad_v;
    if (du < 0) du = -du; if (dv < 0) dv = -dv;
    a->pad_u = u; a->pad_v = v;
    if (du > 0.02f || dv > 0.02f) { a->owner = 2; a->u = u; a->v = v; a->offscreen = 0; }
    else if (a->owner == 2) { a->u = u; a->v = v; }
}

/* Keyboard/d-pad: move the retained aim at speed 1..10 (full width ~0.9 s at 5). */
static inline void bff_aim_keys(BffAim *a, int kx, int ky, int speed) {
    bff_aim_init(a);
    if (!kx && !ky) return;
    float d = 0.004f * (float)speed;
    a->owner = 3; a->offscreen = 0;
    a->u += kx * d; a->v -= ky * d;
    if (a->u < 0) a->u = 0; if (a->u > 1) a->u = 1;
    if (a->v < 0) a->v = 0; if (a->v > 1) a->v = 1;
}

static inline void bff_apply(int player, BffAim *a, uint16_t buttons) {
    bff_aim_init(a);
    if (a->offscreen) buttons |= BFF_BTN_OFFSCREEN;
    g_input.p[player] = buttons;
    g_input.analog[player * 2] = bff_analog(a->u);
    g_input.analog[player * 2 + 1] = bff_analog(a->v);
}

static inline int bff_rumble(int player) {
    return (g_input.outputs & (player ? BFF_OUT_2P_VIB : BFF_OUT_1P_VIB)) != 0;
}
