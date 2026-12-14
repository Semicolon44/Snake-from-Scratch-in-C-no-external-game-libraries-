#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include<time.h>
#include<unistd.h>
#include<termios.h>
#include<sys/select.h>

typedef struct {
    int x;
    int y;
}Snake;

int kbhit(void) {
    struct timeval tv = {0, 0};
    fd_set readfds;

    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);

    return select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv) > 0;
}

int main() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // Raw mode
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    struct  timespec req = {0,200000000L};
    struct  timespec req2 = {0,100000000L};

    int size = 3;
    Snake *snake = malloc(size*sizeof(Snake));
    snake[0].x = 5;snake[0].y = 12;
    snake[1].x = 5;snake[1].y = 11;
    snake[2].x = 5;snake[2].y = 10;

    int rows = 35;
    int columns = 80;
    int n=0;
    char direction = 'd';
    printf("\033[2J\033[?25l"); // Clear screen and hide cursor


    srand(time(NULL));
    int foodx = (rand()%(rows-4))+4;
    int foody = (rand()%(columns-2))+2;
    int score = 0;
    bool running = true;

    while (running) {
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'q') break;
            else if (ch == 'w'||ch=='a'||ch=='s'||ch=='d') {
                if ((direction=='a'&&ch=='d')||(direction=='d'&&ch=='a')){continue;}
                else if ((direction=='w'&&ch=='s')||(direction=='s'&&ch=='w')){continue;}
                else{direction = ch;}
            }
        }
        printf("\033[H");
        for (int i =1; i <= rows+2; i++) {
            for (int j = 1; j <= columns; j++) {
                char ch = ' ';
                if (i==3||j==1||i==rows||j==columns) {
                    if (i>rows||i<3){continue;}
                    else{ch = '#';}
                }
                else if (i==foodx&&j==foody) {
                    ch = '*';
                }
                else {
                    for (int k = 0; k < size; k++) {
                        if (i==snake[k].x&&j==snake[k].y) {
                            ch = (k==0)?'@':'0';
                            break;
                        }
                    }
                }
                putchar(ch);
            }
            printf("\n");
        }
        printf("                                   Score=%d\n",score);

        if (snake[0].x==foodx&&snake[0].y==foody) {
            foodx = (rand()%(rows-4))+4;
            foody = (rand()%(columns-2))+2;
            size+=2;score++;
            Snake *temp = realloc(snake,size*sizeof(Snake));
            if (temp!=NULL){
                snake = temp;
                snake[size-2].x = snake[size-3].x;
                snake[size-2].y = snake[size-3].y;
                snake[size-1].x = snake[size-2].x;
                snake[size-1].y = snake[size-2].y;
            }
        }

        for (int m=1;m<size;m++) {
            if (snake[0].x==snake[m].x&&snake[0].y==snake[m].y) {
                running = false;
                printf("GAME OVER GAME OVER GAME OVER TOTAL SCORE===%d",score);
            }
        }

        if (snake[0].x>=rows) {
            snake[0].x=4;}
        else if (snake[0].x<=3) {
            snake[0].x=rows-1;}
        else if (snake[0].y>=columns) {
            snake[0].y=2;}
        else if (snake[0].y<=0) {
            snake[0].y=columns-1;}

        for (int k=size-1; k>0; k--) {
            snake[k] = snake[k-1];
        }
        switch (direction) {
            case 'd':
                snake[0].y++;break;
            case 'a':
                snake[0].y--;break;
            case 'w':
                snake[0].x--;break;
            case 's':
                snake[0].x++;break;
        }
        n++;
        if (direction=='a'||direction=='d') {
            nanosleep(&req2,NULL);}
        else {
            nanosleep(&req, NULL);}
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    free(snake);
    printf("\033[?25h"); // Restore cursor visibility
    return 0;
}