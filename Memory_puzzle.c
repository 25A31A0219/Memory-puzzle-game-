#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 4

char symbols[8] = {'A','A','B','B','C','C','D','D'};
char board[SIZE][SIZE];
int revealed[SIZE][SIZE] = {0};

void shuffleSymbols() {
    for (int i = 7; i > 0; i--) {
        int j = rand() % (i + 1);

        char temp = symbols[i];
        symbols[i] = symbols[j];
        symbols[j] = temp;
    }
}

void initializeBoard() {
    int index = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {

            if(index < 8)
                board[i][j] = symbols[index++];
            else
                board[i][j] = symbols[index - 8];
        }
    }
}

void displayBoard() {

    int count = 1;

    printf("\n");

    for (int i = 0; i < SIZE; i++) {

        for (int j = 0; j < SIZE; j++) {

            if (revealed[i][j])
                printf(" %c ", board[i][j]);
            else
                printf(" %2d ", count);

            count++;
        }

        printf("\n");
    }
}

void getPosition(int pos, int *row, int *col) {

    pos--;

    *row = pos / SIZE;
    *col = pos % SIZE;
}

int allMatched() {

    for (int i = 0; i < SIZE; i++) {

        for (int j = 0; j < SIZE; j++) {

            if (!revealed[i][j])
                return 0;
        }
    }

    return 1;
}

int main() {

    srand(time(NULL));

    shuffleSymbols();
    initializeBoard();

    int p1, p2;
    int r1, c1, r2, c2;
    int moves = 0;

    printf("===== MEMORY PUZZLE GAME =====\n");

    while (!allMatched()) {

        displayBoard();

        printf("\nEnter first position: ");
        scanf("%d", &p1);

        printf("Enter second position: ");
        scanf("%d", &p2);

        getPosition(p1, &r1, &c1);
        getPosition(p2, &r2, &c2);

        if (revealed[r1][c1] || revealed[r2][c2] || p1 == p2) {

            printf("\nInvalid selection! Try again.\n");
            continue;
        }

        revealed[r1][c1] = 1;
        revealed[r2][c2] = 1;

        displayBoard();

        if (board[r1][c1] == board[r2][c2]) {

            printf("\nMatch Found!\n");

        } else {

            printf("\nNot a Match!\n");

            revealed[r1][c1] = 0;
            revealed[r2][c2] = 0;
        }

        moves++;
    }

    printf("\nCongratulations! You completed the game in %d moves.\n", moves);

    return 0;
}
