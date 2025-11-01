#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_DISKS 10
#define SLEEP_TIME 1

typedef struct {
    int disks[MAX_DISKS];
    int top;
} Peg;

void initPeg(Peg* peg) {
    if (!peg) return;
    peg->top = -1;
}

static void push(Peg* peg, int disk) {
    if (!peg || peg->top == MAX_DISKS - 1) {
        fprintf(stderr, "Error: Peg overflow\n");
        exit(EXIT_FAILURE);
    }
    peg->disks[++peg->top] = disk;
}

static int pop(Peg* peg) {
    if (!peg || peg->top == -1) {
        fprintf(stderr, "Error: Peg underflow\n");
        exit(EXIT_FAILURE);
    }
    return peg->disks[peg->top--];
}

void drawTowers(Peg* A, Peg* B, Peg* C, int n) {
#if defined(_WIN32) || defined(_WIN64)
    system("cls");
#else
    system("clear");
#endif
    printf("\nTower of Hanoi\n\n");

    for (int level = n - 1; level >= 0; level--) {
        int aDisk = (level <= A->top) ? A->disks[level] : 0;
        int bDisk = (level <= B->top) ? B->disks[level] : 0;
        int cDisk = (level <= C->top) ? C->disks[level] : 0;

        printf("  %s  %s  %s\n",
               aDisk ? "===" : " | ",
               bDisk ? "===" : " | ",
               cDisk ? "===" : " | ");
    }
    printf("  A     B     C\n");
    sleep(SLEEP_TIME);
}

void moveDisk(Peg* source, Peg* target, char sourceLabel, char targetLabel, Peg* A, Peg* B, Peg* C, int n) {
    int disk = pop(source);
    push(target, disk);
    drawTowers(A, B, C, n);
    printf("Move disk %d from %c to %c\n", disk, sourceLabel, targetLabel);
}

void solveHanoi(int n, Peg* source, Peg* target, Peg* helper, char sourceLabel, char targetLabel, char helperLabel, Peg* A, Peg* B, Peg* C) {
    if (n == 1) {
        moveDisk(source, target, sourceLabel, targetLabel, A, B, C, n);
        return;
    }
    solveHanoi(n - 1, source, helper, target, sourceLabel, helperLabel, targetLabel, A, B, C);
    moveDisk(source, target, sourceLabel, targetLabel, A, B, C, n);
    solveHanoi(n - 1, helper, target, source, helperLabel, targetLabel, sourceLabel, A, B, C);
}

int main() {
    int n;
    Peg A, B, C;

    printf("Enter the number of disks (1-%d): ", MAX_DISKS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_DISKS) {
        printf("Invalid number of disks.\n");
        return EXIT_FAILURE;
    }

    initPeg(&A);
    initPeg(&B);
    initPeg(&C);

    for (int i = n; i >= 1; i--) {
        push(&A, i);
    }

    drawTowers(&A, &B, &C, n);
    solveHanoi(n, &A, &C, &B, 'A', 'C', 'B', &A, &B, &C);

    printf("Puzzle Solved!\n");
    return EXIT_SUCCESS;
}
