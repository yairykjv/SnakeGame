#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <pthread.h>
#define SIZE 20

void food(char board[SIZE][SIZE]);
void* movesnake(void*);
void mainsnake(char [SIZE][SIZE]);

 char board[SIZE][SIZE];
 int hX = SIZE / 2, hY = SIZE / 2;
 int Direction = 0;
 int gameover = 0;

  void food(char board[SIZE][SIZE]) {
    int x = rand() % SIZE;
    int y = rand() % SIZE;
    while (board[y][x] != ' ') {
        x = rand() % SIZE;
        y = rand() % SIZE;
    }

    board[y][x] = '*';
}

void* movesnake(void* a) {
  int  numspid=300;
    int numqq=0;
    while (!gameover) {
            board[hY][hX] = ' ';
        if (Direction == 0) hX++;
        if (Direction == 1) hY--;
        if (Direction == 2) hX--;
        if (Direction == 3) hY++;
        if (board[hY][hX] != ' ' && board[hY][hX] != '*') {
            gameover = 1;
            break;
        }

        if (board[hY][hX] == '*') {
                numqq++;
            food(board);
        }
        if(numqq==5){
            numspid-=50;
            numqq=0;
        }
        board[hY][hX] = '@';
        system("cls");
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                printf("%c", board[i][j]);
            }
            printf("\n");
        }

        Sleep(numspid);
    }

    return NULL;
}


void mainsnake(char arr[SIZE][SIZE]) {
    char x = ' ';
    char v = 'o';
    for (int i = 0; i < SIZE; i++) {
        for (int g = 0; g < SIZE; g++) {
            if (i == 0 || g == 0 || i ==SIZE - 1 || g == SIZE - 1)
                arr[i][g] = v;
            else
                arr[i][g] = x;
        }
    }
}

int main() {
    pthread_t t;
    mainsnake(board);
    food(board);
    pthread_create(&t, NULL, movesnake, NULL);
    while (!gameover) {
        if (GetAsyncKeyState('W') ) Direction = 1;
        if (GetAsyncKeyState('A') ) Direction = 2;
        if (GetAsyncKeyState('S') ) Direction = 3;
        if (GetAsyncKeyState('D') ) Direction = 0;

        Sleep(50);
    }
    pthread_join(t, NULL);
    return 0;
}

