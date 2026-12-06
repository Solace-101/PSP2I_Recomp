/* Which controller inputs press which PSP buttons: psp2i_controls.ini next to
 * the exe. Without the file the port's positional mapping applies. */
#ifndef PSP2I_PADMAP_H
#define PSP2I_PADMAP_H

#include <stdint.h>

/* Controller inputs (Xbox names); each is one bit of a "pressed" mask. The
 * right stick click and Guide are not here: they open the port's menu. */
enum {
    PS_A, PS_B, PS_X, PS_Y, PS_BACK, PS_START, PS_LB, PS_RB, PS_LT, PS_RT, PS_LS_CLICK,
    PS_DPUP, PS_DPDOWN, PS_DPLEFT, PS_DPRIGHT,
    PS_LS_UP, PS_LS_DOWN, PS_LS_LEFT, PS_LS_RIGHT,
    PS_RS_UP, PS_RS_DOWN, PS_RS_LEFT, PS_RS_RIGHT,
    PS_COUNT
};
#define PS_BIT(s) (1u << (s))

enum { PADMAP_ANALOG_LEFT, PADMAP_ANALOG_RIGHT, PADMAP_ANALOG_NONE };

#define PADMAP_BUTTONS 12
typedef struct {
    uint32_t sources[PADMAP_BUTTONS];   /* PS_BIT mask per PSP button (padmap_psp_bit order) */
    int      analog;                    /* PADMAP_ANALOG_*: the stick that is the PSP's */
} padmap;

void padmap_default(padmap *m);

/* One "name=input,input" line (name: a PSP button or "analog"); a button's line
 * replaces its inputs, "none" or nothing unbinds it. Comments and blank lines
 * are accepted. 0, or -1 if something on the line was not understood. */
int  padmap_line(padmap *m, const char *line);

/* The defaults, changed by the file's lines. 1 if the file was read. */
int  padmap_load(padmap *m, const char *path);

/* The PSP button bits for the inputs held down. */
uint32_t padmap_buttons(const padmap *m, uint32_t pressed);

/* The right stick is bound (to a button or as the analog stick), so it must
 * not also turn the port's camera. */
int  padmap_uses_right_stick(const padmap *m);

#endif /* PSP2I_PADMAP_H */
