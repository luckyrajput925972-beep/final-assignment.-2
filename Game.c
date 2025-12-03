
/*
  Tic-Tac-Toe in C
  - Dev-C++ / Windows compatible
  - Menu: 1) Two-player  2) Play vs Computer
  - Computer strategy: win if possible -> block -> center -> corner -> side
  - Author: ChatGPT (example)
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

char board[9];

void initBoard() {
    for (int i = 0; i < 9; i++) board[i] = ' ';
}

void printBoard() {
    printf("\n");
    printf(" %c | %c | %c \n", board[0], board[1], board[2]);
    printf("---+---+---\n");
    printf(" %c | %c | %c \n", board[3], board[4], board[5]);
    printf("---+---+---\n");
    printf(" %c | %c | %c \n\n", board[6], board[7], board[8]);
}

int checkWin(char p) {
    // rows
    for (int r = 0; r < 3; r++)
        if (board[r*3] == p && board[r*3+1] == p && board[r*3+2] == p) return 1;
    // cols
    for (int c = 0; c < 3; c++)
        if (board[c] == p && board[c+3] == p && board[c+6] == p) return 1;
    // diagonals
    if (board[0] == p && board[4] == p && board[8] == p) return 1;
    if (board[2] == p && board[4] == p && board[6] == p) return 1;
    return 0;
}

int isFull() {
    for (int i = 0; i < 9; i++) if (board[i] == ' ') return 0;
    return 1;
}

int validMove(int pos) {
    return (pos >= 1 && pos <= 9 && board[pos-1] == ' ');
}

void playerMove(char p) {
    int pos;
    do {
        printf("Player %c, enter position (1-9): ", p);
        if (scanf("%d", &pos) != 1) {
            // clear invalid input
            while (getchar() != '\n');
            pos = 0;
        }
    } while (!validMove(pos));
    board[pos-1] = p;
}

int tryFindWinningMove(char p) {
    // Return index (0-8) of a winning move for p, or -1 if none
    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') {
            board[i] = p;
            int win = checkWin(p);
            board[i] = ' ';
            if (win) return i;
        }
    }
    return -1;
}

int pickRandomFromList(const int list[], int size) {
    int available[9];
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (board[list[i]] == ' ') available[count++] = list[i];
    }
    if (count == 0) return -1;
    int r = rand() % count;
    return available[r];
}

void computerMove(char comp, char human) {
    // 1) Win if possible
    int idx = tryFindWinningMove(comp);
    if (idx != -1) {
        board[idx] = comp; return;
    }
    // 2) Block opponent win
    idx = tryFindWinningMove(human);
    if (idx != -1) {
        board[idx] = comp; return;
    }
    // 3) Take center
    if (board[4] == ' ') { board[4] = comp; return; }
    // 4) Take a corner
    const int corners[] = {0,2,6,8};
    idx = pickRandomFromList(corners, 4);
    if (idx != -1) { board[idx] = comp; return; }
    // 5) Take a side
    const int sides[] = {1,3,5,7};
    idx = pickRandomFromList(sides, 4);
    if (idx != -1) { board[idx] = comp; return; }
    // Fallback (shouldn't happen)
    for (int i = 0; i < 9; i++) if (board[i] == ' ') { board[i] = comp; return; }
}

void twoPlayerGame() {
    initBoard();
    char turn = 'X';
    while (1) {
        printBoard();
        playerMove(turn);
        if (checkWin(turn)) {
            printBoard();
            printf("Player %c WINS!\n", turn);
            return;
        }
        if (isFull()) {
            printBoard();
            printf("It's a draw!\n");
            return;
        }
        turn = (turn == 'X') ? 'O' : 'X';
    }
}

void vsComputerGame() {
    initBoard();
    char human, comp;
    int choice;
    printf("Choose your symbol: 1) X (play first)  2) O (play second)\n");
    do {
        printf("Enter 1 or 2: ");
        if (scanf("%d", &choice) != 1) { while (getchar() != '\n'); choice = 0; }
    } while (choice != 1 && choice != 2);
    if (choice == 1) { human = 'X'; comp = 'O'; }
    else { human = 'O'; comp = 'X'; }

    char turn = 'X'; // X always starts
    while (1) {
        printBoard();
        if (turn == human) {
            playerMove(human);
            if (checkWin(human)) {
                printBoard();
                printf("You WIN! :)\n");
                return;
            }
        } else {
            printf("Computer (%c) is making a move...\n", comp);
            computerMove(comp, human);
            if (checkWin(comp)) {
                printBoard();
                printf("Computer WINS. :(\n");
                return;
            }
        }
        if (isFull()) {
            printBoard();
            printf("It's a draw!\n");
            return;
        }
        turn = (turn == 'X') ? 'O' : 'X';
    }
}

int main() {
    srand((unsigned int)time(NULL));
    int menu;
    printf("=== TIC-TAC-TOE (C) ===\n");
    do {
        printf("\nMenu:\n");
        printf("1) Two-player\n");
        printf("2) Play vs Computer\n");
        printf("3) Exit\n");
        printf("Choose an option: ");
        if (scanf("%d", &menu) != 1) { while (getchar() != '\n'); menu = 0; }

        switch (menu) {
            case 1:
                twoPlayerGame();
                break;
            case 2:
                vsComputerGame();
                break;
            case 3:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid option. Try again.\n");
        }
    } while (menu != 3);

    return 0;
}
