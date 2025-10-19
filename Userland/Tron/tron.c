#include <stdio.h>
#include <system.h>
#include <syscalls.h>

#define GRID_WIDTH 80
#define GRID_HEIGHT 50
#define CELL_SIZE 10

#define COLOR_P1 0x0000FFFF
#define COLOR_P2 0x00FF0000
#define COLOR_BG 0x00000000
#define COLOR_WALL 0x00FFFFFF

#define DIR_UP 0
#define DIR_RIGHT 1
#define DIR_DOWN 2
#define DIR_LEFT 3

typedef struct {
    int x;
    int y;
    int dir;
    int alive;
    uint32_t color;
} Bike;

static char grid[GRID_HEIGHT][GRID_WIDTH];
static Bike p1;
static Bike p2;
static int game_running = 1;

void draw_pixel_block(int x, int y, uint32_t color) {
    for (int dy = 0; dy < CELL_SIZE; dy++) {
        for (int dx = 0; dx < CELL_SIZE; dx++) {
            sys_put_pixel(color, x * CELL_SIZE + dx, y * CELL_SIZE + dy);
        }
    }
}

void init_game(void) {
    for (int i = 0; i < GRID_HEIGHT; i++) {
        for (int j = 0; j < GRID_WIDTH; j++) {
            grid[i][j] = 0;
        }
    }

    p1.x = GRID_WIDTH / 4;
    p1.y = GRID_HEIGHT / 2;
    p1.dir = DIR_RIGHT;
    p1.alive = 1;
    p1.color = COLOR_P1;
    grid[p1.y][p1.x] = 1;

    p2.x = (GRID_WIDTH * 3) / 4;
    p2.y = GRID_HEIGHT / 2;
    p2.dir = DIR_LEFT;
    p2.alive = 1;
    p2.color = COLOR_P2;
    grid[p2.y][p2.x] = 2;

    draw_pixel_block(p1.x, p1.y, p1.color);
    draw_pixel_block(p2.x, p2.y, p2.color);
}

void draw_borders(void) {
    int screen_w = sys_get_screen_width();
    int screen_h = sys_get_screen_height();

    for (int x = 0; x < GRID_WIDTH * CELL_SIZE; x++) {
        sys_put_pixel(COLOR_WALL, x, 0);
        sys_put_pixel(COLOR_WALL, x, 1);
        sys_put_pixel(COLOR_WALL, x, (GRID_HEIGHT * CELL_SIZE) - 1);
        sys_put_pixel(COLOR_WALL, x, (GRID_HEIGHT * CELL_SIZE) - 2);
    }

    for (int y = 0; y < GRID_HEIGHT * CELL_SIZE; y++) {
        sys_put_pixel(COLOR_WALL, 0, y);
        sys_put_pixel(COLOR_WALL, 1, y);
        sys_put_pixel(COLOR_WALL, (GRID_WIDTH * CELL_SIZE) - 1, y);
        sys_put_pixel(COLOR_WALL, (GRID_WIDTH * CELL_SIZE) - 2, y);
    }
}

void move_bike(Bike *bike, int player_num) {
    if (!bike->alive) return;

    int new_x = bike->x;
    int new_y = bike->y;

    if (bike->dir == DIR_UP) new_y--;
    else if (bike->dir == DIR_DOWN) new_y++;
    else if (bike->dir == DIR_LEFT) new_x--;
    else if (bike->dir == DIR_RIGHT) new_x++;

    if (new_x < 0 || new_x >= GRID_WIDTH || new_y < 0 || new_y >= GRID_HEIGHT) {
        bike->alive = 0;
        return;
    }

    if (grid[new_y][new_x] != 0) {
        bike->alive = 0;
        return;
    }

    bike->x = new_x;
    bike->y = new_y;
    grid[bike->y][bike->x] = player_num;
    draw_pixel_block(bike->x, bike->y, bike->color);
}

void handle_input(void) {
    char c = sys_get_char_nonblocking();

    if (c == 0) return;

    if (c == 'w' && p1.dir != DIR_DOWN) p1.dir = DIR_UP;
    else if (c == 's' && p1.dir != DIR_UP) p1.dir = DIR_DOWN;
    else if (c == 'a' && p1.dir != DIR_RIGHT) p1.dir = DIR_LEFT;
    else if (c == 'd' && p1.dir != DIR_LEFT) p1.dir = DIR_RIGHT;

    else if (c == 'i' && p2.dir != DIR_DOWN) p2.dir = DIR_UP;
    else if (c == 'k' && p2.dir != DIR_UP) p2.dir = DIR_DOWN;
    else if (c == 'j' && p2.dir != DIR_RIGHT) p2.dir = DIR_LEFT;
    else if (c == 'l' && p2.dir != DIR_LEFT) p2.dir = DIR_RIGHT;

    else if (c == 'q') game_running = 0;
}

int main(void) {
    clear_screen();

    set_text_color(0x00FFFFFF);
    printf("=== TRON LIGHT CYCLES ===\n\n");
    printf("Two players race on light cycles.\n");
    printf("Don't crash into walls or trails!\n\n");

    set_text_color(COLOR_P1);
    printf("Player 1 (CYAN):  W/A/S/D to turn\n");
    set_text_color(COLOR_P2);
    printf("Player 2 (RED):   I/J/K/L to turn\n");
    set_text_color(0x00FFFFFF);
    printf("\nPress Q anytime to quit\n\n");
    printf("Press ENTER to start...\n");

    while (getchar() != '\n');

    sys_draw_rect(COLOR_BG, sys_get_screen_width(), 0, 0, sys_get_screen_height());

    init_game();
    draw_borders();

    uint64_t last_tick = get_ticks();
    int speed = 2;

    while (game_running && p1.alive && p2.alive) {
        handle_input();

        uint64_t current_tick = get_ticks();
        if (current_tick - last_tick >= speed) {
            last_tick = current_tick;

            move_bike(&p1, 1);
            move_bike(&p2, 2);

            if (!p1.alive || !p2.alive) {
                break;
            }
        }
    }

    sleep_ms(500);
    clear_screen();

    printf("\n=== GAME OVER ===\n\n");
    if (!p1.alive && !p2.alive) {
        printf("DRAW! Both players crashed simultaneously!\n");
    } else if (!p1.alive) {
        set_text_color(COLOR_P2);
        printf("PLAYER 2 (RED) WINS!\n");
    } else if (!p2.alive) {
        set_text_color(COLOR_P1);
        printf("PLAYER 1 (CYAN) WINS!\n");
    } else {
        set_text_color(0x00FFFFFF);
        printf("Game quit.\n");
    }

    set_text_color(0x00FFFFFF);
    printf("\nPress ENTER to return to shell...\n");
    while (getchar() != '\n');

    return 0;
}
