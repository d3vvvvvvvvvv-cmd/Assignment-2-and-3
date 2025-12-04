#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

#define WIDTH 40
#define HEIGHT 16
#define MAX_LEN 200


char playerName[60] = "Player";
char bestName[60]   = "None";
int bestScore = 0, score = 0;

typedef struct { int x, y; } Point;

typedef struct {
    Point body[MAX_LEN];
    int length;
    int dx, dy;
} Snake;

typedef struct { Point pos; } Food;

Snake snake;
Food food;


void setColor(int c){
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void gotoXY(int x, int y){
    COORD c = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void hideCursor(){
    CONSOLE_CURSOR_INFO c = {1, 0};
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &c);
}

void loadBest(){
    FILE *f = fopen("snake_best.txt", "r");
    if(!f) return;

    fscanf(f, "%d\n", &bestScore);
    fgets(bestName, sizeof(bestName), f);

    int len = strlen(bestName);
    if(len && bestName[len - 1] == '\n') bestName[len - 1] = 0;

    fclose(f);
}

void saveBest(){
    FILE *f = fopen("snake_best.txt", "w");
    if(!f) return;

    fprintf(f, "%d\n%s\n", bestScore, bestName);
    fclose(f);
}

// ---------- GAME ----------
int isSnake(int x, int y){
    for(int i = 0; i < snake.length; i++)
        if(snake.body[i].x == x && snake.body[i].y == y)
            return 1;
    return 0;
}

void newFood(){
    do {
        food.pos.x = rand() % WIDTH;
        food.pos.y = rand() % HEIGHT;
    } while(isSnake(food.pos.x, food.pos.y));
}

void initGame(){
    score = 0;
    snake.length = 5;

    int cx = WIDTH / 2;
    int cy = HEIGHT / 2;

    for(int i = 0; i < snake.length; i++){
        snake.body[i].x = cx - i;
        snake.body[i].y = cy;
    }

    snake.dx = 1;
    snake.dy = 0;

    newFood();
}

void draw(int level, int speed){
    int x, y;

    gotoXY(0,0);
    setColor(7);
    printf("Player: %s   Score: %d   Best: %d (%s)\n",
            playerName, score, bestScore, bestName);

    setColor(11);
    printf("+");
    for(int i = 0; i < WIDTH; i++) printf("-");
    printf("+\n");

    for(y = 0; y < HEIGHT; y++){
        printf("|");
        for(x = 0; x < WIDTH; x++){
            if(snake.body[0].x == x && snake.body[0].y == y){
                setColor(9); printf("@"); setColor(11);
            }
            else if(isSnake(x, y)){
                setColor(10); printf("o"); setColor(11);
            }
            else if(food.pos.x == x && food.pos.y == y){
                setColor(12); printf("*"); setColor(11);
            }
            else printf(" ");
        }
        printf("|\n");
    }

    printf("+");
    for(int i = 0; i < WIDTH; i++) printf("-");
    printf("+\n");

    setColor(7);
    printf("Arrows=Move   P=Pause   Q=Menu\nLevel: %d   Speed: %d\n",
           level, speed);
}

int gameLoop(){
    int paused = 0, level = 1, speed = 120;
    int running = 1;

    initGame();

    while(running){
        if(_kbhit()){
            int c = getch();

            if(c == 0 || c == 224){
                c = getch();
                if(c == 72 && snake.dy != 1){ snake.dx = 0; snake.dy = -1; } // up
                if(c == 80 && snake.dy != -1){ snake.dx = 0; snake.dy = 1; } // down
                if(c == 75 && snake.dx != 1){ snake.dx = -1; snake.dy = 0; } // left
                if(c == 77 && snake.dx != -1){ snake.dx = 1; snake.dy = 0; } // right
            }
            else if(c == 'p' || c == 'P'){
                paused = !paused;
            }
            else if(c == 'q' || c == 'Q'){
                return 0;
            }
        }

        if(!paused){
            Point prev = snake.body[0];

            snake.body[0].x += snake.dx;
            snake.body[0].y += snake.dy;

            for(int i = 1; i < snake.length; i++){
                Point tmp = snake.body[i];
                snake.body[i] = prev;
                prev = tmp;
            }


            if(snake.body[0].x < 0 || snake.body[0].x >= WIDTH ||
               snake.body[0].y < 0 || snake.body[0].y >= HEIGHT)
                running = 0;

        
            for(int i = 1; i < snake.length; i++)
                if(snake.body[0].x == snake.body[i].x &&
                   snake.body[0].y == snake.body[i].y)
                    running = 0;

            if(!running) break;

            
            if(snake.body[0].x == food.pos.x && snake.body[0].y == food.pos.y){
                if(snake.length < MAX_LEN) snake.length++;
                score += 10;

                int newLevel = 1 + score / 50;
                if(newLevel > level){
                    level = newLevel;
                    if(speed > 30) speed -= 10;
                    Beep(1200, 60);
                }

                newFood();

                if(score > bestScore){
                    bestScore = score;
                    strcpy(bestName, playerName);
                    saveBest();
                }
            }
        }

        draw(level, speed);
        Sleep(speed);
    }

    setColor(13);
    printf("\n\n=== GAME OVER ===\n");
    setColor(7);
    printf("Score: %d\nBest: %d (%s)\nPress any key...\n",
           score, bestScore, bestName);
    getch();
    return 1;
}

void menu(){
    while(1){
        system("cls");
        setColor(14);
        printf("=== SNAKE ===\n\n");
        setColor(7);
        printf("Player: %s\nBest Score: %d (%s)\n\n",
               playerName, bestScore, bestName);

        printf("1. Play\n2. Instructions\n3. Change Name\n4. Reset Best\n5. Exit\n\n");
        printf("Choice: ");

        int c = getch();

        if(c == '1'){
            system("cls");
            hideCursor();
            if(!gameLoop()) return;
        }
        else if(c == '2'){
            system("cls");
            printf("Use arrow keys to move.\nEat * to grow.\nAvoid walls/body.\nP = Pause\nQ = Menu\n\nPress any key...");
            getch();
        }
        else if(c == '3'){
            system("cls");
            printf("New name: ");
            scanf("%59s", playerName);
            getchar();
        }
        else if(c == '4'){
            bestScore = 0;
            strcpy(bestName, "None");
            saveBest();
            printf("Best score reset.\nPress any key...");
            getch();
        }
        else if(c == '5'){
            return;
        }
    }
}


int main(){
    srand((unsigned)time(NULL));
    loadBest();

    system("cls");
    printf("Enter your name: ");
    scanf("%59s", playerName);
    getchar();

    menu();
    return 0;
}

