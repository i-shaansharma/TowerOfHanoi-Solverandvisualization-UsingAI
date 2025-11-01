#include "animation.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Clears the screen and draws the tower
void animate_towers(TowersOfHanoi* hanoi) {
    draw_towers(hanoi);  // Call the draw_towers function to show the current state
    usleep(500000000);      // Pause for 500 milliseconds for animation effect
}

void draw_towers(TowersOfHanoi* hanoi) {
    if (!hanoi) return;

    int max_height = hanoi->num_disks;
    int max_width = max_height * 2 + 1;

#if defined(_WIN32) || defined(_WIN64)
    system("cls");
#else
    system("clear");
#endif

    // Draw container box top
    for (int i = 0; i < max_width * 3 + 6; ++i) printf("=");
    printf("\n");

    // Print centered title
    int title_padding = (max_width * 3 + 6 - 16) / 2;
    for (int i = 0; i < title_padding; ++i) printf(" ");
    printf("TOWER OF HANOI\n");

    // Draw top border
    for (int i = 0; i < max_width * 3 + 6; ++i) printf("=");
    printf("\n");

    for (int level = max_height - 1; level >= 0; --level) {
        printf("|");
        for (int rod = 0; rod < 3; ++rod) {
            int disk_size = (level < hanoi->sizes[rod]) ? hanoi->rods[rod][level] : 0;
            int padding = max_height - disk_size;

            for (int i = 0; i < padding; ++i) printf(" ");
            if (disk_size == 0) {
                printf("|");
            } else {
                for (int i = 0; i < disk_size; ++i) printf("=");
                printf("|");
                for (int i = 0; i < disk_size; ++i) printf("=");
            }
            for (int i = 0; i < padding; ++i) printf(" ");
            printf(" ");
        }
        printf("|\n");
    }

    // Draw base
    printf("|");
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < max_width; ++j) printf("-");
        printf(" ");
    }
    printf("|\n");

    // Draw peg labels
    printf("|");
    for (int i = 0; i < 3; ++i) {
        int pad = (max_width - 1) / 2;
        for (int j = 0; j < pad; ++j) printf(" ");
        printf("%c", 'A' + i);
        for (int j = 0; j < pad; ++j) printf(" ");
        printf(" ");
    }
    printf("|\n");

    // Draw bottom border
    for (int i = 0; i < max_width * 3 + 6; ++i) printf("=");
    printf("\n");
}
