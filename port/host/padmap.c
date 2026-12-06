/* Controller mapping. See padmap.h. */
#include "padmap.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static const struct { const char *name; uint32_t bit; } PSP[PADMAP_BUTTONS] = {
    { "up", 0x0010u },      { "down", 0x0040u },  { "left", 0x0080u },     { "right", 0x0020u },
    { "circle", 0x2000u },  { "cross", 0x4000u }, { "square", 0x8000u },   { "triangle", 0x1000u },
    { "start", 0x0008u },   { "select", 0x0001u },{ "l", 0x0100u },        { "r", 0x0200u },
};

static const char *const SOURCE[PS_COUNT] = {
    "a", "b", "x", "y", "back", "start", "lb", "rb", "lt", "rt", "ls",
    "dpup", "dpdown", "dpleft", "dpright",
    "ls_up", "ls_down", "ls_left", "ls_right",
    "rs_up", "rs_down", "rs_left", "rs_right",
};

void padmap_default(padmap *m) {
    static const uint32_t def[PADMAP_BUTTONS] = {
        PS_BIT(PS_DPUP), PS_BIT(PS_DPDOWN), PS_BIT(PS_DPLEFT), PS_BIT(PS_DPRIGHT),
        PS_BIT(PS_B), PS_BIT(PS_A), PS_BIT(PS_X), PS_BIT(PS_Y),           /* by position */
        PS_BIT(PS_START), PS_BIT(PS_BACK),
        PS_BIT(PS_LB) | PS_BIT(PS_LT), PS_BIT(PS_RB) | PS_BIT(PS_RT),
    };
    memcpy(m->sources, def, sizeof def);
    m->analog = PADMAP_ANALOG_LEFT;
}

/* The next word of *p (up to a separator), lower case, into w. */
static int word(const char **p, char *w, size_t cap) {
    while (**p == ' ' || **p == '\t' || **p == ',') (*p)++;
    size_t n = 0;
    while (**p && **p != ',' && **p != '=' && !isspace((unsigned char)**p)) {
        if (n + 1 < cap) w[n++] = (char)tolower((unsigned char)**p);
        (*p)++;
    }
    w[n] = '\0';
    return n != 0;
}

int padmap_line(padmap *m, const char *line) {
    const char *p = line;
    while (isspace((unsigned char)*p)) p++;
    if (!*p || *p == ';' || *p == '#') return 0;
    char name[32], w[32];
    if (!word(&p, name, sizeof name)) return -1;
    while (*p == ' ' || *p == '\t') p++;
    if (*p++ != '=') return -1;
    if (!strcmp(name, "analog")) {
        if (!word(&p, w, sizeof w)) return -1;
        if (!strcmp(w, "left")) m->analog = PADMAP_ANALOG_LEFT;
        else if (!strcmp(w, "right")) m->analog = PADMAP_ANALOG_RIGHT;
        else if (!strcmp(w, "none")) m->analog = PADMAP_ANALOG_NONE;
        else return -1;
        return 0;
    }
    int b = 0;
    while (b < PADMAP_BUTTONS && strcmp(name, PSP[b].name)) b++;
    if (b == PADMAP_BUTTONS) return -1;
    uint32_t mask = 0;
    int bad = 0;
    for (;;) {
        while (isspace((unsigned char)*p) || *p == ',') p++;
        if (!*p) break;
        if (!word(&p, w, sizeof w)) { bad = -1; break; }
        if (!strcmp(w, "none")) continue;
        int s = 0;
        while (s < PS_COUNT && strcmp(w, SOURCE[s])) s++;
        if (s == PS_COUNT) bad = -1;
        else mask |= PS_BIT(s);
    }
    if (!bad || mask) m->sources[b] = mask;    /* a wholly unreadable line changes nothing */
    return bad;
}

int padmap_load(padmap *m, const char *path) {
    padmap_default(m);
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    char line[256];
    int first = 1;
    while (fgets(line, sizeof line, f)) {
        const char *s = line;
        if (first && !strncmp(s, "\xEF\xBB\xBF", 3)) s += 3;      /* a UTF-8 byte order mark */
        first = 0;
        if (padmap_line(m, s) != 0)
            fprintf(stderr, "input: %s: line not fully understood: %s", path, line);
    }
    fclose(f);
    return 1;
}

uint32_t padmap_buttons(const padmap *m, uint32_t pressed) {
    uint32_t bits = 0;
    for (int b = 0; b < PADMAP_BUTTONS; b++)
        if (m->sources[b] & pressed) bits |= PSP[b].bit;
    return bits;
}

int padmap_uses_right_stick(const padmap *m) {
    const uint32_t rs = PS_BIT(PS_RS_UP) | PS_BIT(PS_RS_DOWN) | PS_BIT(PS_RS_LEFT) | PS_BIT(PS_RS_RIGHT);
    if (m->analog == PADMAP_ANALOG_RIGHT) return 1;
    for (int b = 0; b < PADMAP_BUTTONS; b++)
        if (m->sources[b] & rs) return 1;
    return 0;
}
