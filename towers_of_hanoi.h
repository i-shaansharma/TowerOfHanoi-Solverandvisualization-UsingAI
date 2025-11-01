#ifndef TOWERS_OF_HANOI_H
#define TOWERS_OF_HANOI_H

#define MAX_DISKS 10

typedef struct {
    int rods[3][MAX_DISKS]; // 3 rods with a maximum of MAX_DISKS disks
    int sizes[3];           // Sizes of each rod
    int num_disks;          // Total number of disks
} TowersOfHanoi;

// Core functions
TowersOfHanoi* init_towers(int num_disks);
void free_towers(TowersOfHanoi* hanoi);
void a_star_search(TowersOfHanoi* hanoi, char heuristic);
void rbfs_search(TowersOfHanoi* hanoi, char heuristic);

// New helper declarations
int is_goal_state(TowersOfHanoi* hanoi);
int heuristic(TowersOfHanoi* hanoi, char h_type);

#endif

