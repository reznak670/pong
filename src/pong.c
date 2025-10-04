#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_HEIGHT 3

// Структуры для хранения состояния игры
typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int y;
} Paddle;

// Глобальные переменные состояния игры
Ball ball;
Paddle left_paddle, right_paddle;
int game_over = 0;
int score_left = 0;
int score_right = 0;

// Функция для настройки терминала
void setup_terminal() {
    struct termios term;
    tcgetattr(STDIN_FILENO, &term);
    term.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &term);
}

// Функция для восстановления терминала
void restore_terminal() {
    struct termios term;
    tcgetattr(STDIN_FILENO, &term);
    term.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &term);
}

// Инициализация игры
void init_game() {
    // Инициализация мяча в центре поля
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1;
    ball.dy = 1;
    
    // Инициализация ракеток
    left_paddle.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    right_paddle.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

// Отрисовка игрового поля
void draw() {
    system("clear");
    
    // Верхняя граница
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");
    
    // Игровое поле
    for (int y = 0; y < HEIGHT; y++) {
        printf("#"); // Левая граница
        
        for (int x = 0; x < WIDTH; x++) {
            // Отрисовка мяча
            if (x == ball.x && y == ball.y) {
                printf("o");
            }
            // Отрисовка левой ракетки
            else if (x == 0 && y >= left_paddle.y && y < left_paddle.y + PADDLE_HEIGHT) {
                printf("|");
            }
            // Отрисовка правой ракетки
            else if (x == WIDTH - 1 && y >= right_paddle.y && y < right_paddle.y + PADDLE_HEIGHT) {
                printf("|");
            }
            // Пустое пространство
            else {
                printf(" ");
            }
        }
        
        printf("#\n"); // Правая граница
    }
    
    // Нижняя граница
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");
    
    // Счет и управление
    printf("Счет: Левый %d - %d Правый\n", score_left, score_right);
    printf("Управление: A-влево вверх, Z-влево вниз, K-вправо вверх, M-вправо вниз, Q-выход\n");
    printf("Введите команду и нажмите ENTER: ");
}

// Обработка ввода пользователя
void process_input() {
    char c = getchar();
    getchar(); // Считываем символ новой строки после ENTER
    
    // Обработка движения левой ракетки
    if (c == 'a' || c == 'A') {
        if (left_paddle.y > 0) {
            left_paddle.y--;
        }
    }
    else if (c == 'z' || c == 'Z') {
        if (left_paddle.y < HEIGHT - PADDLE_HEIGHT) {
            left_paddle.y++;
        }
    }
    // Обработка движения правой ракетки
    else if (c == 'k' || c == 'K') {
        if (right_paddle.y > 0) {
            right_paddle.y--;
        }
    }
    else if (c == 'm' || c == 'M') {
        if (right_paddle.y < HEIGHT - PADDLE_HEIGHT) {
            right_paddle.y++;
        }
    }
    // Выход из игры
    else if (c == 'q' || c == 'Q') {
        game_over = 1;
    }
}

// Обновление состояния игры (движение мяча)
void update() {
    // Движение мяча
    ball.x += ball.dx;
    ball.y += ball.dy;
    
    // Отскок от верхней и нижней границ
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball.dy = -ball.dy;
    }
    
    // Проверка столкновения с левой ракеткой
    if (ball.x == 1 && 
        ball.y >= left_paddle.y && 
        ball.y < left_paddle.y + PADDLE_HEIGHT) {
        ball.dx = 1;
    }
    
    // Проверка столкновения с правой ракеткой
    if (ball.x == WIDTH - 2 && 
        ball.y >= right_paddle.y && 
        ball.y < right_paddle.y + PADDLE_HEIGHT) {
        ball.dx = -1;
    }
    
    // Проверка гола (мяч вышел за левую границу)
    if (ball.x < 0) {
        score_right++;
        // Сброс мяча в центр
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
        ball.dx = 1;
    }
    
    // Проверка гола (мяч вышел за правую границу)
    if (ball.x >= WIDTH) {
        score_left++;
        // Сброс мяча в центр
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
        ball.dx = -1;
    }
    
    // Проверка конца игры (до 21 очка)
    if (score_left >= 21 || score_right >= 21) {
        game_over = 1;
    }
}

int main() {
    setup_terminal();
    init_game();
    
    printf("Добро пожаловать в пошаговый Пинг-Понг!\n");
    printf("После ввода команды и нажатия ENTER мячик и ракетки сдвинутся на один шаг.\n");
    printf("Нажмите ENTER для начала...\n");
    getchar();
    
    while (!game_over) {
        draw();
        process_input();
        update();
    }
    
    // Финальное сообщение
    system("clear");
    printf("Игра окончена!\n");
    printf("Финальный счет: Левый %d - %d Правый\n", score_left, score_right);
    if (score_left > score_right) {
        printf("Победил левый игрок!\n");
    } else {
        printf("Победил правый игрок!\n");
    }
    
    restore_terminal();
    return 0;
}