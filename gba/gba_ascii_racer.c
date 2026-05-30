// ASCII Racer for Game Boy Advance: all visible game graphics are keyboard symbols.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define REG_DISPCNT (*(volatile u16*)0x04000000)
#define REG_VCOUNT  (*(volatile u16*)0x04000006)
#define REG_KEYINPUT (*(volatile u16*)0x04000130)
#define VRAM ((volatile u16*)0x06000000)

#define MODE3 0x0003
#define BG2_ENABLE 0x0400
#define KEY_A 0x0001
#define KEY_LEFT 0x0020
#define KEY_RIGHT 0x0010
#define KEY_START 0x0008

#define RGB(r,g,b) ((u16)((r) | ((g) << 5) | ((b) << 10)))
#define BLACK RGB(0,0,0)
#define WHITE RGB(31,31,31)
#define GRAY RGB(12,12,12)
#define GREEN RGB(5,22,6)
#define YELLOW RGB(31,28,3)
#define RED RGB(31,4,4)
#define CYAN RGB(5,25,28)

#define COLS 30
#define ROWS 20
#define CELL_W 8
#define CELL_H 8

enum GameState { TITLE, PLAYING, CRASHED };

static enum GameState state;
static int car_x;
static int frame;
static int score;
static int best_score;
static int road_offset;
static int speed_counter;
static int obstacle_x;
static int obstacle_y;
static u32 rng;
static u16 previous_keys;

static const u8* glyph(char c) {
    static const u8 space[7] = {0,0,0,0,0,0,0};
    static const u8 bang[7] = {4,4,4,4,4,0,4};
    static const u8 hash[7] = {10,31,10,10,31,10,0};
    static const u8 dot[7] = {0,0,0,0,0,6,6};
    static const u8 colon[7] = {0,6,6,0,6,6,0};
    static const u8 dash[7] = {0,0,0,31,0,0,0};
    static const u8 slash[7] = {1,2,2,4,8,8,16};
    static const u8 backslash[7] = {16,8,8,4,2,2,1};
    static const u8 pipe[7] = {4,4,4,4,4,4,4};
    static const u8 caret[7] = {4,10,17,0,0,0,0};
    static const u8 underscore[7] = {0,0,0,0,0,0,31};
    static const u8 equal[7] = {0,0,31,0,31,0,0};
    static const u8 left[7] = {2,4,8,16,8,4,2};
    static const u8 right[7] = {8,4,2,1,2,4,8};
    static const u8 lparen[7] = {2,4,8,8,8,4,2};
    static const u8 rparen[7] = {8,4,2,2,2,4,8};
    static const u8 zero[7] = {14,17,19,21,25,17,14};
    static const u8 one[7] = {4,12,4,4,4,4,14};
    static const u8 two[7] = {14,17,1,2,4,8,31};
    static const u8 three[7] = {30,1,1,14,1,1,30};
    static const u8 four[7] = {2,6,10,18,31,2,2};
    static const u8 five[7] = {31,16,16,30,1,1,30};
    static const u8 six[7] = {6,8,16,30,17,17,14};
    static const u8 seven[7] = {31,1,2,4,8,8,8};
    static const u8 eight[7] = {14,17,17,14,17,17,14};
    static const u8 nine[7] = {14,17,17,15,1,2,12};
    static const u8 a[7] = {14,17,17,31,17,17,17};
    static const u8 b[7] = {30,17,17,30,17,17,30};
    static const u8 letter_c[7] = {14,17,16,16,16,17,14};
    static const u8 d[7] = {30,17,17,17,17,17,30};
    static const u8 e[7] = {31,16,16,30,16,16,31};
    static const u8 f[7] = {31,16,16,30,16,16,16};
    static const u8 g[7] = {14,17,16,23,17,17,15};
    static const u8 h[7] = {17,17,17,31,17,17,17};
    static const u8 i[7] = {14,4,4,4,4,4,14};
    static const u8 j[7] = {7,2,2,2,2,18,12};
    static const u8 k[7] = {17,18,20,24,20,18,17};
    static const u8 l[7] = {16,16,16,16,16,16,31};
    static const u8 m[7] = {17,27,21,21,17,17,17};
    static const u8 n[7] = {17,25,21,19,17,17,17};
    static const u8 o[7] = {14,17,17,17,17,17,14};
    static const u8 p[7] = {30,17,17,30,16,16,16};
    static const u8 q[7] = {14,17,17,17,21,18,13};
    static const u8 r[7] = {30,17,17,30,20,18,17};
    static const u8 s[7] = {15,16,16,14,1,1,30};
    static const u8 t[7] = {31,4,4,4,4,4,4};
    static const u8 u[7] = {17,17,17,17,17,17,14};
    static const u8 v[7] = {17,17,17,17,17,10,4};
    static const u8 w[7] = {17,17,17,21,21,21,10};
    static const u8 x[7] = {17,17,10,4,10,17,17};
    static const u8 y[7] = {17,17,10,4,4,4,4};
    static const u8 z[7] = {31,1,2,4,8,16,31};

    switch (c) {
        case '!': return bang; case '#': return hash; case '.': return dot; case ':': return colon;
        case '-': return dash; case '/': return slash; case '\\': return backslash; case '|': return pipe;
        case '^': return caret; case '_': return underscore; case '=': return equal; case '<': return left;
        case '>': return right; case '(': return lparen; case ')': return rparen;
        case '0': return zero; case '1': return one; case '2': return two; case '3': return three;
        case '4': return four; case '5': return five; case '6': return six; case '7': return seven;
        case '8': return eight; case '9': return nine;
        case 'A': return a; case 'B': return b; case 'C': return letter_c; case 'D': return d; case 'E': return e;
        case 'F': return f; case 'G': return g; case 'H': return h; case 'I': return i; case 'J': return j;
        case 'K': return k; case 'L': return l; case 'M': return m; case 'N': return n; case 'O': return o;
        case 'P': return p; case 'Q': return q; case 'R': return r; case 'S': return s; case 'T': return t;
        case 'U': return u; case 'V': return v; case 'W': return w; case 'X': return x; case 'Y': return y;
        case 'Z': return z;
        default: return space;
    }
}

static void wait_vblank(void) {
    while (REG_VCOUNT >= 160) {}
    while (REG_VCOUNT < 160) {}
}

static void rect(int x, int y, int w, int h, u16 color) {
    for (int row = 0; row < h; row++) {
        volatile u16* dst = VRAM + (y + row) * 240 + x;
        for (int col = 0; col < w; col++) dst[col] = color;
    }
}

static void clear_screen(u16 color) {
    rect(0, 0, 240, 160, color);
}

static void draw_char(int col, int row, char c, u16 fg, u16 bg) {
    int x = col * CELL_W;
    int y = row * CELL_H;
    rect(x, y, CELL_W, CELL_H, bg);
    const u8* g = glyph(c);
    for (int gy = 0; gy < 7; gy++) {
        for (int gx = 0; gx < 5; gx++) {
            if (g[gy] & (1 << (4 - gx))) {
                rect(x + 1 + gx, y + gy, 1, 1, fg);
            }
        }
    }
}

static void draw_text(int col, int row, const char* text, u16 fg, u16 bg) {
    while (*text) draw_char(col++, row, *text++, fg, bg);
}

static int take_digit(int* value, int divisor) {
    int digit = 0;
    while (*value >= divisor) {
        *value -= divisor;
        digit++;
    }
    return digit;
}

static void draw_number(int col, int row, int value, int width, u16 fg, u16 bg) {
    int divisor = 1;
    for (int i = 1; i < width; i++) divisor *= 10;
    for (int i = 0; i < width; i++) {
        int digit = take_digit(&value, divisor);
        draw_char(col + i, row, (char)('0' + digit), fg, bg);
        if (divisor > 1) divisor = take_digit(&divisor, 10);
    }
}

static u32 random_next(void) {
    rng = rng * 1664525u + 1013904223u;
    return rng;
}

static int random_lane(void) {
    u32 value = random_next() >> 16;
    while (value >= 14) value -= 14;
    return 8 + (int)value;
}

static int speed_for_score(void) {
    int remaining = score;
    int speed = 7;
    while (remaining >= 250 && speed > 2) {
        remaining -= 250;
        speed--;
    }
    return speed;
}

static void reset_game(void) {
    car_x = 14;
    frame = 0;
    score = 0;
    road_offset = 0;
    speed_counter = 0;
    obstacle_x = random_lane();
    obstacle_y = -4;
    state = PLAYING;
}

static void draw_title(void) {
    clear_screen(BLACK);
    draw_text(6, 3, "ASCII RACER", CYAN, BLACK);
    draw_text(4, 6, "<#> A KEYBOARD ROAD", WHITE, BLACK);
    draw_text(4, 8, "< > MOVE   A START", YELLOW, BLACK);
    draw_text(3, 11, "DODGE XXX AND SCORE", WHITE, BLACK);
    draw_text(6, 15, "PRESS START OR A", GREEN, BLACK);
    draw_text(7, 17, "BEST", WHITE, BLACK);
    draw_number(12, 17, best_score, 5, YELLOW, BLACK);
}

static int road_left_for_row(int row) {
    int wiggle = ((row + road_offset) / 4) & 3;
    if (wiggle == 0) return 6;
    if (wiggle == 1) return 7;
    if (wiggle == 2) return 6;
    return 5;
}

static void draw_world(void) {
    for (int row = 0; row < ROWS; row++) {
        int left = road_left_for_row(row);
        int right = left + 18;
        for (int col = 0; col < COLS; col++) {
            char ch = '.';
            u16 fg = GREEN;
            u16 bg = GREEN;
            if (col >= left && col <= right) {
                ch = ' ';
                fg = WHITE;
                bg = GRAY;
                if (col == left || col == right) ch = '|';
                if (col == left + 6 || col == left + 12) ch = (((row + road_offset) & 3) < 2) ? ':' : ' ';
            }
            draw_char(col, row, ch, fg, bg);
        }
    }

    if (obstacle_y >= 0 && obstacle_y < ROWS - 1) {
        draw_text(obstacle_x - 1, obstacle_y, "XXX", RED, GRAY);
        if (obstacle_y + 1 < ROWS) draw_text(obstacle_x - 1, obstacle_y + 1, "XXX", RED, GRAY);
    }

    draw_char(car_x, 16, '^', YELLOW, GRAY);
    draw_text(car_x - 1, 17, "/#\\", YELLOW, GRAY);
    draw_text(car_x - 1, 18, "|#|", YELLOW, GRAY);

    draw_text(1, 0, "SCORE", WHITE, GREEN);
    draw_number(7, 0, score, 5, YELLOW, GREEN);
    draw_text(18, 0, "BEST", WHITE, GREEN);
    draw_number(23, 0, best_score, 5, YELLOW, GREEN);
}

static void draw_crash(void) {
    draw_text(8, 7, "!!! CRASH !!!", RED, BLACK);
    draw_text(5, 10, "A OR START RESTART", WHITE, BLACK);
    draw_text(8, 12, "SCORE", WHITE, BLACK);
    draw_number(14, 12, score, 5, YELLOW, BLACK);
}

static void update_playing(u16 keys, u16 pressed) {
    (void)pressed;
    if ((keys & KEY_LEFT) && car_x > 8) car_x--;
    if ((keys & KEY_RIGHT) && car_x < 22) car_x++;

    int speed = speed_for_score();
    speed_counter++;
    if (speed_counter >= speed) {
        speed_counter = 0;
        obstacle_y++;
        road_offset++;
        if (obstacle_y > ROWS) {
            obstacle_y = -2;
            obstacle_x = random_lane();
        }
    }

    if ((frame & 3) == 0) score++;
    if (obstacle_y >= 16 && obstacle_y <= 18 && car_x >= obstacle_x - 2 && car_x <= obstacle_x + 2) {
        state = CRASHED;
        if (score > best_score) best_score = score;
    }
    frame++;
}

int main(void) {
    REG_DISPCNT = MODE3 | BG2_ENABLE;
    rng = 0x41534349u;
    state = TITLE;
    previous_keys = 0;
    best_score = 0;

    for (;;) {
        wait_vblank();
        u16 keys = (u16)(~REG_KEYINPUT & 0x03ff);
        u16 pressed = (u16)(keys & ~previous_keys);
        previous_keys = keys;

        if (state == TITLE) {
            if (pressed & (KEY_A | KEY_START)) reset_game();
            draw_title();
        } else if (state == PLAYING) {
            update_playing(keys, pressed);
            draw_world();
        } else {
            if (pressed & (KEY_A | KEY_START)) reset_game();
            clear_screen(BLACK);
            draw_world();
            draw_crash();
        }
    }
}
