#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>
#include <curses.h>


#define cols 20
#define rows 20
#define foods 20

char board[cols * rows];
int isGameOver = 0;

void fill_board() {
    int x,y;

    for(y=0; y<rows; y++) {
        for(x=0; x<cols; x++) {
            if(x==0||y==0||x==cols-1||y==rows-1) {
                board[y*cols + x] = '#';
            }else{
                board[y*cols + x] = ' ';
            }
        }
    }

}

void clear_screen(){
    refresh();
}

void print_board() {
    int x,y;

    for(y=0; y<rows; y++) {
        for(x=0; x<cols; x++) {
            addch(board[y*cols + x]);
        }
        addch('\n'); // used pdcurses version of putch()
    }

}

#define SNAKE_MAX_LEN 256
struct SnakePart {
    int x,y;
};

struct Snake {
    int length;
    struct SnakePart part[SNAKE_MAX_LEN];
};

struct Snake snake;

struct Food {
    int x,y;
    int consumed;
};

struct Food food[foods];

void draw_snake() {
    int i;

    for (i=snake.length-1; i>0; i--){
        board[snake.part[i].y*cols + snake.part[i].x] = '*';
    }
    board[snake.part[0].y*cols + snake.part[0].x] = '@';

}

void move_snake(int deltaX, int deltaY) {
    int i;

    for (i=snake.length-1; i>0; i--){
        snake.part[i] = snake.part[i-1];
    }

    snake.part[0].x += deltaX;
    snake.part[0].y += deltaY;

}

void read_keyboard() {

    int ch = getch();
    static int deltaX = 0, deltaY = 0;

    switch(ch) {
        case 'w': deltaX =  0; deltaY = -1; break; //x axis is left and right
        case 's': deltaX =  0; deltaY =  1; break;
        case 'a': deltaX = -1; deltaY =  0; break; //y axis is up and down
        case 'd': deltaX =  1; deltaY =  0; break;

    }

    move_snake(deltaX ,deltaY);

}

void draw_food (){
    int i;

    for(i=0; i<foods; i++) {
        if(!food[i].consumed) {
            board[food[i].y*cols + food[i].x] = '+';
        }
    }

}

void setup_food() {
    int i;

    for(i=0; i<foods; i++) {
        food[i].x = 1 + rand() % (cols-2);
        food[i].y = 1 + rand() % (rows-2);
        food[i].consumed = 0;
    }
}

void setup_snake() {
    snake.length = 1;
    snake.part[0].x = 1 + rand() % (cols-2);
    snake.part[0].y = 1 + rand() % (rows-2);
}

void game_rules() {
    int i;

    for(i=0; i<foods; i++){
        if(!food[i].consumed) {
            if(food[i].x == snake.part[0].x &&
               food[i].y == snake.part[0].y) {
                    food[i].consumed = 1;
                    snake.length++;
            }
        }
    }


    if(snake.part[0].x == 0 || snake.part[0].x == cols-1 ||
       snake.part[0].y == 0 || snake.part[0].y == rows-1) {
            isGameOver = 1;
    }

    for(i=1; i<snake.length; i++) {
        if(snake.part[0].x == snake.part[i].x &&
           snake.part[0].y == snake.part[i].y) {
                isGameOver = 1;
        }
    }

}

int main()
{
    srand(time(0));
    initscr();
    noecho();
    timeout(100);

    setup_snake();
    setup_food();

    while(!isGameOver) {
        move(0,0);
        fill_board();
        draw_food();
        draw_snake();
        game_rules();
        clear_screen();
        printw("Snake Game, Score: %d\n", snake.length * 100);
        print_board();
        if (!isGameOver) read_keyboard();
    }

    printw("Game Over, Finale Score: %d\n", snake.length * 100);

    while(1) getch();

    endwin();

    return 0;
}
