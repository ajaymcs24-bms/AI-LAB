#include <stdio.h>
#include <stdbool.h>

#define SIZE 9
#define MAX_DEPTH 30

// Goal state
int goal[SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 0};

// Check whether two states are equal
bool isGoal(int state[]) {
    for (int i = 0; i < SIZE; i++) {
        if (state[i] != goal[i])
            return false;
    }
    return true;
}

// Print puzzle state
void printState(int state[]) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", state[i]);

        if ((i + 1) % 3 == 0)
            printf("\n");
    }
    printf("\n");
}

// Check whether state was already visited in current path
bool isVisited(int state[][SIZE], int depth, int current[]) {
    for (int i = 0; i < depth; i++) {
        bool same = true;

        for (int j = 0; j < SIZE; j++) {
            if (state[i][j] != current[j]) {
                same = false;
                break;
            }
        }

        if (same)
            return true;
    }

    return false;
}

// Depth Limited DFS
bool DLS(int puzzle[], int depth, int limit,
         int path[][SIZE], int pathLength) {

    // Store current state in path
    for (int i = 0; i < SIZE; i++)
        path[pathLength][i] = puzzle[i];

    // Goal check
    if (isGoal(puzzle)) {
        printf("\nSolution found!\n");
        printf("Moves: %d\n\n", pathLength);

        for (int i = 0; i <= pathLength; i++) {
            printf("Step %d:\n", i);
            printState(path[i]);
        }

        return true;
    }

    // Depth limit reached
    if (depth == limit)
        return false;

    // Find blank position
    int zero = 0;

    while (puzzle[zero] != 0)
        zero++;

    int row = zero / 3;
    int col = zero % 3;

    // Up, Down, Left, Right
    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    for (int move = 0; move < 4; move++) {

        int newRow = row + dr[move];
        int newCol = col + dc[move];

        // Check valid move
        if (newRow >= 0 && newRow < 3 &&
            newCol >= 0 && newCol < 3) {

            int newZero = newRow * 3 + newCol;

            // Make new state
            int newPuzzle[SIZE];

            for (int i = 0; i < SIZE; i++)
                newPuzzle[i] = puzzle[i];

            // Swap blank with tile
            newPuzzle[zero] = newPuzzle[newZero];
            newPuzzle[newZero] = 0;

            // Avoid going back to a state in current path
            if (!isVisited(path, pathLength + 1, newPuzzle)) {

                if (DLS(newPuzzle, depth + 1,
                        limit, path, pathLength + 1)) {
                    return true;
                }
            }
        }
    }

    return false;
}

// Iterative Deepening DFS
void IDDFS(int start[]) {

    int path[MAX_DEPTH + 1][SIZE];

    for (int depthLimit = 0;
         depthLimit <= MAX_DEPTH;
         depthLimit++) {

        printf("Searching with depth limit = %d\n",
               depthLimit);

        if (DLS(start, 0, depthLimit, path, 0))
            return;
    }

    printf("\nNo solution found within depth %d.\n",
           MAX_DEPTH);
}

// Main function
int main() {

    int start[SIZE];

    printf("Enter initial state (0 represents blank):\n");

    for (int i = 0; i < SIZE; i++)
        scanf("%d", &start[i]);

    IDDFS(start);

    return 0;
}
