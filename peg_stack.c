#include "peg_stack.h"
#include <stdio.h>
#include <stdlib.h>

void initPegStack(PegStack* pegStack, char label) {
    if (!pegStack) return;
    pegStack->pegLabel = label;
    pegStack->top = NULL;
}

void destroyPegStack(PegStack* pegStack) {
    if (!pegStack) return;
    DiscNode* current = pegStack->top;
    while (current) {
        DiscNode* temp = current;
        current = current->next;
        free(temp);
    }
    pegStack->top = NULL;
}

void push(PegStack* pegStack, int disc) {
    if (!pegStack) return;

    DiscNode* newDisc = (DiscNode*)malloc(sizeof(DiscNode));
    if (!newDisc) {
        fprintf(stderr, "Error: Memory allocation failed in push()\n");
        exit(EXIT_FAILURE);
    }

    newDisc->disc = disc;
    newDisc->next = pegStack->top;
    pegStack->top = newDisc;
}

int pop(PegStack* pegStack) {
    if (!pegStack || !pegStack->top) {
        fprintf(stderr, "The peg is empty.\n");
        return -1;
    }

    DiscNode* temp = pegStack->top;
    int disc = temp->disc;
    pegStack->top = temp->next;
    free(temp);
    return disc;
}

int isEmpty(PegStack* pegStack) {
    return pegStack && pegStack->top == NULL;
}

int getTopDisc(PegStack* pegStack) {
    return (pegStack && pegStack->top) ? pegStack->top->disc : 0;
}
