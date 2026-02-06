#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>



// Function Names
void randomize(int **, int, int);
int **createboard(int);
void deallocateboard(int **, int);
void displayboard(int **, int);
int findempty(int **, int);
int move(int **, int, char *);
int validmove(char *);
void play(int);

// Mixes up the board before the game
void randomize(int **board, int dim, int count) {
    char *moves[] = {"u","d","l","r"};

    for (int i = 0; i < count; i++) {
        int mi = rand() % 4;
        move(board, dim, moves[mi]);
    }
}


// Creates the puzzle board
int **createboard(int d) {
    int **b = malloc(d * sizeof(int *));
    for (int i = 0; i < d; i++) {
        b[i] = malloc(d * sizeof(int));
    }

    for (int r = 0; r < d; r++) {
        for (int c = 0; c < d; c++) {
            b[r][c] = r * d + c;
        }
    }

  
    randomize(b, d, 1000);

    return b;
}


void deallocateboard(int **b, int d) {
    for (int i = 0; i < d; i++) {
        free(b[i]);
    }
    free(b);
}

// Shows the board on the screen
void displayboard(int **b, int d) {
    printf("\n");
    for (int r = 0; r < d; r++) {
        for (int c = 0; c < d; c++) {
            if (b[r][c] == 0) {
                printf("%3c", '_');
            } else {
                printf("%3d", b[r][c]);
            }
        }
        printf("\n");
    }
}

// Finds where the empty spot is
int findempty(int **b, int d) {
    for (int r = 0; r < d; r++) {
        for (int c = 0; c < d; c++) {
            if (b[r][c] == 0) {
                return r * d + c;
            }
        }
    }
    return -1;
}

// checks to see if the player made a real move
int validmove(char *cmd) {
    return (strcmp(cmd,"u") == 0 ||
            strcmp(cmd,"d") == 0 ||
            strcmp(cmd,"l") == 0 ||
            strcmp(cmd,"r") == 0);
}

// Finds the tile to move based on the command given
int move(int **b, int d, char *m) {
    int e = findempty(b, d);
    int er = e / d;
    int ec = e % d;

    int tr = er;
    int tc = ec;

    if (strcmp(m, "u") == 0) tr = er + 1;
    else if (strcmp(m, "d") == 0) tr = er - 1;
    else if (strcmp(m, "l") == 0) tc = ec + 1;
    else if (strcmp(m, "r") == 0) tc = ec - 1;

    if (tr >= 0 && tr < d && tc >= 0 && tc < d) {
        int temp = b[tr][tc];
        b[tr][tc] = 0;
        b[er][ec] = temp;
        return 1;   
    }

    return 0;  
}

// runs the game and reads the users command
void play(int d) {
    srand(time(NULL));

    int **board = createboard(d);
    displayboard(board, d);

    char cmd[20];

    while (1) {
        printf("> ");
        scanf("%s", cmd);
// Quits the game
        if (strcmp(cmd, "q") == 0) {
            printf("Goodbye!\n");
            break;
        }
// shows the board 
        else if (strcmp(cmd, "s") == 0) {
            displayboard(board, d);
        }
// solves the problem if a player makes a move that can't be executed        
        else if (validmove(cmd)) {
            int result = move(board, d, cmd);
            if (!result) {
                printf("illegal move\n");
            }
            displayboard(board, d);
        }
// any other input thats not a command        
        else {
            printf("Unrecognized command\n");
        }
    }

    deallocateboard(board, d);
}

// Starts the game
int main(void) {
    play(3);
    return 0;
}