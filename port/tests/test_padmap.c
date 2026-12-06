/* Controller mapping (host/padmap.c): defaults, the file's lines, the buttons. */
#include "padmap.h"

#include <stdio.h>

static int checks, failed;
#define CHECK(x) do { checks++; if (!(x)) { failed++; printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); } } while (0)

enum { UP = 0x10, DOWN = 0x40, LEFT = 0x80, RIGHT = 0x20, CIRCLE = 0x2000, CROSS = 0x4000,
       SQUARE = 0x8000, TRIANGLE = 0x1000, START = 0x08, SELECT = 0x01, L = 0x100, R = 0x200 };

int main(void) {
    padmap m;
    padmap_default(&m);
    CHECK(padmap_buttons(&m, PS_BIT(PS_A)) == CROSS && padmap_buttons(&m, PS_BIT(PS_B)) == CIRCLE);
    CHECK(padmap_buttons(&m, PS_BIT(PS_LT)) == L && padmap_buttons(&m, PS_BIT(PS_RB)) == R);
    CHECK(padmap_buttons(&m, PS_BIT(PS_RS_UP)) == 0 && !padmap_uses_right_stick(&m));

    static const char *const user[] = {
        "; comment\n", "\n", "up=dpup,rs_up\r\n", "down = dpdown, rs_down\n", "left=dpleft,rs_left\n",
        "right=dpright,rs_right\n", "circle=a\n", "cross=b\n", "square=x\n", "triangle=y\n",
        "start=start\n", "select=back\n", "l=lb\n", "r=rb\n", "analog=left\n",
    };
    for (size_t i = 0; i < sizeof user / sizeof user[0]; i++) CHECK(padmap_line(&m, user[i]) == 0);
    CHECK(padmap_buttons(&m, PS_BIT(PS_A)) == CIRCLE && padmap_buttons(&m, PS_BIT(PS_B)) == CROSS);
    CHECK(padmap_buttons(&m, PS_BIT(PS_X)) == SQUARE && padmap_buttons(&m, PS_BIT(PS_Y)) == TRIANGLE);
    CHECK(padmap_buttons(&m, PS_BIT(PS_DPUP)) == UP && padmap_buttons(&m, PS_BIT(PS_RS_UP)) == UP);
    CHECK(padmap_buttons(&m, PS_BIT(PS_RS_DOWN)) == DOWN && padmap_buttons(&m, PS_BIT(PS_RS_LEFT)) == LEFT);
    CHECK(padmap_buttons(&m, PS_BIT(PS_RS_RIGHT)) == RIGHT);
    CHECK(padmap_buttons(&m, PS_BIT(PS_LB)) == L && padmap_buttons(&m, PS_BIT(PS_LT)) == 0);
    CHECK(padmap_buttons(&m, PS_BIT(PS_START) | PS_BIT(PS_BACK)) == (START | SELECT));
    CHECK(padmap_uses_right_stick(&m));

    CHECK(padmap_line(&m, "l=none\n") == 0 && padmap_buttons(&m, PS_BIT(PS_LB)) == 0);
    CHECK(padmap_line(&m, "r=banana\n") == -1 && padmap_buttons(&m, PS_BIT(PS_RB)) == R);
    CHECK(padmap_line(&m, "nonsense\n") == -1 && padmap_line(&m, "jump=a\n") == -1);
    CHECK(padmap_line(&m, "analog=right\n") == 0 && m.analog == PADMAP_ANALOG_RIGHT);

    CHECK(padmap_load(&m, "no-such-file.ini") == 0 && padmap_buttons(&m, PS_BIT(PS_A)) == CROSS);

    printf("test_padmap: %d checks, %d failed\n", checks, failed);
    return failed != 0;
}
