#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// game field size
#define WIDTH 80
#define HEIGHT 20

// symbols for game painting
#define BORDER_CHAR '_'
#define SIDE_BORDER_CHAR '|'
#define MIDDLE_LINE_CHAR '|'
#define PADDLE_CHAR '|'
#define EMPTY_CHAR ' '
#define BALL_CHAR 'O'

// code colors ANSI
#define RED "\033[1;31m"
#define BLUE "\033[1;36m"
#define YELLOW "\033[1;33m"
#define RESET "\033[0m"

// paddle structure
typedef struct {
    int x;          // position X
    int y;          // position Y (top of paddle)
    int height;     // height paddle
} Paddle;

// ball structure
typedef struct {
    int x;          // position X
    int y;          // position Y
    int dx;         // direction X (1 = right, -1 = left)
    int dy;         // direction Y (1 = down, -1 = up)
    int active;     // is ball active
} Ball;

// clear terminal screen
void clear_screen() {
    printf("\033[2J\033[H");
}

// ball initialization function
void init_ball(Ball *ball) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dx = 1;  // start moving right
    ball->dy = 1;  // start moving down
    ball->active = 1;
}

// ball movement function
void move_ball(Ball *ball) {
    if (!ball->active) return;
    
    // move ball
    ball->x += ball->dx;
    ball->y += ball->dy;
    
    // check collision with top and bottom borders
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dy = -ball->dy; // reverse vertical direction
    }
    
    // check collision with left and right borders
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->active = 0; // deactivate ball
    }
}

// field painting function
void draw_field(Paddle *left_paddle, Paddle *right_paddle, Ball *ball) {
    // painting top border
    printf("    ");
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("%c", BORDER_CHAR);
    }
    printf("\n");
    
    // painting main field
    for (int y = 0; y < HEIGHT; y++) {
        printf("    %c", SIDE_BORDER_CHAR); // left border
        
        for (int x = 0; x < WIDTH; x++) {
            // checking and painting ball
            if (ball->active && x == ball->x && y == ball->y) {
                printf(YELLOW "%c" RESET, BALL_CHAR);
            }
            // painting middle line
            else if (x == WIDTH / 2) {
                if (y % 2 == 0) {
                    printf("%c", MIDDLE_LINE_CHAR);
                } else {
                    printf("%c", EMPTY_CHAR);
                }
            }
            // checking and painting left paddle (red)
            else if (x == left_paddle->x && 
                y >= left_paddle->y && 
                y < left_paddle->y + left_paddle->height) {
                printf(RED "%c" RESET, PADDLE_CHAR);
            }
            // checking a and painting right paddle (blue)
            else if (x == right_paddle->x && 
                     y >= right_paddle->y && 
                     y < right_paddle->y + right_paddle->height) {
                printf(BLUE "%c" RESET, PADDLE_CHAR);
            }
            // paint empty 
            else {
                printf("%c", EMPTY_CHAR);
            }
        }
        
        printf("%c\n", SIDE_BORDER_CHAR); // right border
    }
    
    // painting bottom border
    printf("    ");
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("%c", BORDER_CHAR);
    }
    printf("\n");
    
    // display ball status
    if (!ball->active) {
        printf("    Ball disappeared! ");
        if (ball->x <= 0) {
            printf("Left player lost!\n");
        } else {
            printf("Right player lost!\n");
        }
    }
}

// paddle inicialization function
void init_paddles(Paddle *left, Paddle *right) {
    // left paddle
    left->x = 2;
    left->y = HEIGHT / 2 - 2;
    left->height = 4;
    
    // right paddle
    right->x = WIDTH - 3;
    right->y = HEIGHT / 2 - 2;
    right->height = 4;
}

int main() {
    Paddle left_paddle, right_paddle;
    Ball ball;
    
    // inicialization game objects
    init_paddles(&left_paddle, &right_paddle);
    init_ball(&ball);
    
    // game loop
    while (ball.active) {
        clear_screen();
        move_ball(&ball);
        draw_field(&left_paddle, &right_paddle, &ball);
        usleep(100000); // delay for 100ms
    }
    
    // final frame
    clear_screen();
    draw_field(&left_paddle, &right_paddle, &ball);
    
    return 0;
}