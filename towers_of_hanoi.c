#include "towers_of_hanoi.h"
#include "animation.h"
#include <stdio.h>
#include <stdlib.h>

TowersOfHanoi* init_towers(int num_disks)
{
    TowersOfHanoi* hanoi = (TowersOfHanoi*)malloc(sizeof(TowersOfHanoi));
    hanoi->num_disks = num_disks;

    // Initialize the rods
    for (int i = num_disks; i > 0; --i)
    {
        hanoi->rods[0][num_disks - i] = i; // Rod A
    }
    hanoi->sizes[0] = num_disks;
    hanoi->sizes[1] = 0;
    hanoi->sizes[2] = 0;

    return hanoi;
}

void free_towers(TowersOfHanoi* hanoi)
{
    free(hanoi);
}
