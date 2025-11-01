#ifndef PEG_STACK_H  // <- Added missing #
#define PEG_STACK_H

typedef struct DiscNode
{
    int disc;
    struct DiscNode* next;
} DiscNode;

typedef struct
{
    char pegLabel;
    DiscNode* top;
} PegStack;

// Function prototypes
void initPegStack(PegStack* pegStack, char label);
void destroyPegStack(PegStack* pegStack);
void push(PegStack* pegStack, int disc);
int pop(PegStack* pegStack);
int isEmpty(PegStack* pegStack);
int getTopDisc(PegStack* pegStack);

#endif // PEG_STACK_H