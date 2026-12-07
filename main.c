#include <ncurses.h>
#include <stdbool.h>
#include <unistd.h>

#define BORDER_LEFT 10
#define BORDER_RIGHT 10
#define BORDER_TOP 5
#define BORDER_BOTTOM 1

#define ENEMY_X_POSITION
#define ENEMY_X_POSITION

struct Ball {
  int posY, posX;
  int vY, vX;
} typedef Ball;

struct Rectangle {
  int posY;
  int height;
  int score;
} typedef Rectangle;

void initialize() {
  // Inicializar la librería
  initscr();
  // Desactiva el búfer de linea, captura teclas inmediatamente sin presionar
  // Enter
  cbreak();
  // Impide que se impriman los caracteres que teclee
  noecho();
  // Habilita teclas especiales
  keypad(stdscr, TRUE);
  // Convierte getch en no bloqueante, si no hay entrada devuelve Err
  // inmediatamente
  nodelay(stdscr, TRUE);
  // Cambia la visibilidad del cursor: 0 | 1 | 2
  curs_set(0);
}

int main() {
  initialize();
  int y, x;
  getmaxyx(stdscr, y, x);
  int enemy_x_position = x - 20;
  int player_x_position = 20;
  Ball ball = {y / 2, x / 2, 1, 1};
  Rectangle rectangle1 = {y / 2 - 2, 5, 0};
  Rectangle enemy = {y / 2 - 2, 5, 0};
  // Macro que almacena en las variables y & x la altura y ancho máximos de la
  // terminal

  int vyEnemy = 1;
  int isReceiving = 0;
  while (TRUE) {
    char c = getch();
    erase();
    mvaddstr(BORDER_TOP, x / 2 - 20,
             "Bienvenido a Ping Pong Sahur - 'E' para salir");
    mvprintw(BORDER_TOP, 10, "You - %d", rectangle1.score);
    mvprintw(BORDER_TOP, x - 20, "Enemy - %d", enemy.score);
    // Marco
    mvvline(6, 10, ACS_VLINE, y - BORDER_TOP - BORDER_BOTTOM - 1);
    mvvline(6, x - 10, ACS_VLINE, y - BORDER_TOP - BORDER_BOTTOM - 1);
    mvhline(6, 10, ACS_HLINE, x - 20 + 1);
    mvhline(y - BORDER_BOTTOM, 10, ACS_HLINE, x - 20 + 1);

    // Players
    mvvline(rectangle1.posY, player_x_position, ACS_VLINE, rectangle1.height);
    mvvline(enemy.posY, enemy_x_position, ACS_VLINE, enemy.height);

    // Ball
    mvaddch(ball.posY, ball.posX, ACS_BLOCK);

    if (c == 'e' || c == 'E')
      break;
    if ((c == 'w' || c == 'W') && rectangle1.posY > BORDER_TOP + 2)
      rectangle1.posY--;
    if ((c == 's' || c == 'S') &&
        rectangle1.posY < y - rectangle1.height - BORDER_BOTTOM)
      rectangle1.posY++;

    // Update enemy position
    // Top -> BORDER_TOP + 2
    // Bottom -> enemy.height - BORDER_BOTTOM
    if (enemy_x_position - ball.posX <= 40 &&
        enemy_x_position - ball.posX >= 0) {
      isReceiving = 1;
      int Ydiff = ball.posY - enemy.posY;
      if (Ydiff == 0)
        vyEnemy = 0;
      if (Ydiff > 0)
        vyEnemy = 1;
      if (Ydiff < 0)
        vyEnemy = -1;
    } else
      isReceiving = 0;

    if (enemy.posY >= y - enemy.height - BORDER_BOTTOM && !isReceiving)
      vyEnemy = -1;
    else if (enemy.posY <= BORDER_TOP + 2 && !isReceiving)
      vyEnemy = 1;

    if (ball.posX >= x - BORDER_RIGHT)
      ball.vX = -1;
    if (ball.posX <= BORDER_LEFT)
      ball.vX = 1;
    if (ball.posY >= y - BORDER_BOTTOM - 1)
      ball.vY = -1;
    if (ball.posY <= BORDER_TOP + 1)
      ball.vY = 1;

    if (ball.posX <= 20 && ball.posY >= rectangle1.posY &&
        ball.posY <= rectangle1.posY + rectangle1.height)
      ball.vX *= -1;
    if (ball.posX >= x - 20 && ball.posY >= enemy.posY &&
        ball.posY <= enemy.posY + enemy.height)
      ball.vX *= -1;

    // Score validations

    if (ball.posX < 20) {
      ball.posX = x / 2;
      ball.posY = y / 2;
      ball.vX = 1;
      ball.vY = 1;
      enemy.score++;
    }
    if (ball.posX > x - 20) {
      ball.posX = x / 2;
      ball.posY = y / 2;
      ball.vX = 1;
      ball.vY = 1;
      rectangle1.score++;
    }

    if (enemy.score == 5 || rectangle1.score == 5) {
      break;
    }

    ball.posX += ball.vX;
    ball.posY += ball.vY;
    enemy.posY += vyEnemy;
    refresh();
    napms(30);
  }

  erase();
  printw("Ha terminado el juego - presiona cualquier tecla para salir");
  refresh();
  // Vuelve getch a modo bloqueante y espera una tecla
  nodelay(stdscr, FALSE);
  getch();
  curs_set(1);
  // Restaura la terminal (eco, modo de línea, etc.) antes de salir
  endwin();
  return 0;
}
