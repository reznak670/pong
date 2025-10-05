#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Размеры игрового поля
#define WIDTH 80
#define HEIGHT 20

// Символы для отрисовки
#define BORDER_CHAR '_'
#define SIDE_BORDER_CHAR '|'
#define MIDDLE_LINE_CHAR '|'
#define PADDLE_CHAR '|'
#define EMPTY_CHAR ' '
#define BALL_CHAR 'O'

// ANSI коды цветов
#define RED "\033[1;31m"
#define BLUE "\033[1;36m"
#define YELLOW "\033[1;33m"
#define RESET "\033[0m"

// Структура ракетки
typedef struct {
    int x;          // позиция X
    int y;          // позиция Y (верх ракетки)
    int height;     // высота ракетки
} Paddle;

// Структура мяча
typedef struct {
    int x;          // позиция X
    int y;          // позиция Y
    int dx;         // направление X (1 = вправо, -1 = влево)
    int dy;         // направление Y (1 = вниз, -1 = вверх)
    int active;     // активен ли мяч
} Ball;

// Очистка экрана
void clear_screen() {
    printf("\033[2J\033[H");
}

// Инициализация мяча
void init_ball(Ball *ball) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dx = 1;   // начальное движение вправо
    ball->dy = 1;   // начальное движение вниз
    ball->active = 1;
}

// Сброс мяча в исходное положение
void reset_ball(Ball *ball) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dx = (rand() % 2 == 0) ? 1 : -1;  // случайное направление по X
    ball->dy = (rand() % 2 == 0) ? 1 : -1;  // случайное направление по Y
    ball->active = 1;
}

// Движение мяча
void move_ball(Ball *ball) {
    if (!ball->active) return;
    
    // Перемещение мяча
    ball->x += ball->dx;
    ball->y += ball->dy;
    
    // Столкновение с верхней и нижней границами
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dy = -ball->dy; // отражение по вертикали
    }
    
    // Столкновение с левой и правой границами - сброс мяча
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        reset_ball(ball); // сброс мяча в центр
        return;
    }
}

// Отрисовка поля
void draw_field(Paddle *left_paddle, Paddle *right_paddle, Ball *ball) {
    // Верхняя граница
    printf("    ");
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("%c", BORDER_CHAR);
    }
    printf("\n");
    
    // Основное поле
    for (int y = 0; y < HEIGHT; y++) {
        printf("    %c", SIDE_BORDER_CHAR); // левая граница
        
        for (int x = 0; x < WIDTH; x++) {
            // Отрисовка мяча
            if (ball->active && x == ball->x && y == ball->y) {
                printf(YELLOW "%c" RESET, BALL_CHAR);
            }
            // Центральная линия
            else if (x == WIDTH / 2) {
                if (y % 2 == 0) {
                    printf("%c", MIDDLE_LINE_CHAR);
                } else {
                    printf("%c", EMPTY_CHAR);
                }
            }
            // Левая ракетка (красная)
            else if (x == left_paddle->x && 
                y >= left_paddle->y && 
                y < left_paddle->y + left_paddle->height) {
                printf(RED "%c" RESET, PADDLE_CHAR);
            }
            // Правая ракетка (синяя)
            else if (x == right_paddle->x && 
                     y >= right_paddle->y && 
                     y < right_paddle->y + right_paddle->height) {
                printf(BLUE "%c" RESET, PADDLE_CHAR);
            }
            // Пустое пространство
            else {
                printf("%c", EMPTY_CHAR);
            }
        }
        
        printf("%c\n", SIDE_BORDER_CHAR); // правая граница
    }
    
    // Нижняя граница
    printf("    ");
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("%c", BORDER_CHAR);
    }
    printf("\n");
    
    // Статус мяча
    if (!ball->active) {
        printf("    Мяч улетел! ");
        if (ball->x <= 0) {
            printf("Левый игрок проиграл!\n");
        } else {
            printf("Правый игрок проиграл!\n");
        }
    }
}

// Инициализация ракеток
void init_paddles(Paddle *left, Paddle *right) {
    // Левая ракетка
    left->x = 2;
    left->y = HEIGHT / 2 - 2;
    left->height = 4;
    
    // Правая ракетка
    right->x = WIDTH - 3;
    right->y = HEIGHT / 2 - 2;
    right->height = 4;
}

int main() {
    Paddle left_paddle, right_paddle;
    Ball ball;
    
    // Инициализация игровых объектов
    init_paddles(&left_paddle, &right_paddle);
    init_ball(&ball);
    
    // Игровой цикл
    while (1) {
        clear_screen();
        move_ball(&ball);
        draw_field(&left_paddle, &right_paddle, &ball);
        usleep(100000); // задержка 100мс
    }
    
    return 0;
}