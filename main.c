#include "towers_of_hanoi.h"
#include "animation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct Node {
    TowersOfHanoi state;
    int g_cost;
    int h_cost;
    int f_cost;
    struct Node* parent;
} Node;

// ---------- Helper Functions ----------

int is_goal_state(TowersOfHanoi* hanoi) {
    if (hanoi->sizes[2] != hanoi->num_disks) return 0;
    for (int i = 0; i < hanoi->num_disks; i++) {
        if (hanoi->rods[2][i] != hanoi->num_disks - i) return 0;
    }
    return 1;
}

int heuristic(TowersOfHanoi* hanoi, char h_type) {
    int h = 0;
    switch (h_type) {
        case '1':
            for (int i = 0; i < hanoi->num_disks; i++) {
                int found = 0;
                for (int r = 2; r < 3 && !found; r++) {
                    for (int j = 0; j < hanoi->sizes[r]; j++) {
                        if (hanoi->rods[r][j] == hanoi->num_disks - i) {
                            found = 1;
                            break;
                        }
                    }
                }
                if (!found) h++;
            }
            break;
        case '2':
            for (int r = 0; r < 3; r++) {
                for (int j = 0; j < hanoi->sizes[r]; j++) {
                    int disk = hanoi->rods[r][j];
                    if (disk != 0)
                        h += abs(2 - r); // distance from rod r to rod C
                }
            }
            break;
        case '3':
        default:
            h = 1;
            break;
    }
    return h;
}

void copy_state(TowersOfHanoi* dest, TowersOfHanoi* src) {
    memcpy(dest, src, sizeof(TowersOfHanoi));
}

int states_equal(TowersOfHanoi* a, TowersOfHanoi* b) {
    return memcmp(a, b, sizeof(TowersOfHanoi)) == 0;
}

void push_disk(TowersOfHanoi* hanoi, int rod, int disk) {
    hanoi->rods[rod][hanoi->sizes[rod]++] = disk;
}

int pop_disk(TowersOfHanoi* hanoi, int rod) {
    if (hanoi->sizes[rod] == 0) return -1;
    return hanoi->rods[rod][--hanoi->sizes[rod]];
}

// ---------- A* Core Logic ----------

#define MAX_NODES 10000

typedef struct {
    Node* nodes[MAX_NODES];
    int size;
} PriorityQueue;

void pq_push(PriorityQueue* pq, Node* node) {
    int i = pq->size++;
    while (i > 0 && pq->nodes[i - 1]->f_cost > node->f_cost) {
        pq->nodes[i] = pq->nodes[i - 1];
        i--;
    }
    pq->nodes[i] = node;
}

Node* pq_pop(PriorityQueue* pq) {
    return pq->size > 0 ? pq->nodes[--pq->size] : NULL;
}

int pq_contains(PriorityQueue* pq, TowersOfHanoi* state) {
    for (int i = 0; i < pq->size; i++) {
        if (states_equal(&pq->nodes[i]->state, state)) return 1;
    }
    return 0;
}

void generate_moves(TowersOfHanoi* current, TowersOfHanoi children[], int* count) {
    *count = 0;
    for (int from = 0; from < 3; from++) {
        if (current->sizes[from] == 0) continue;
        int top_disk = current->rods[from][current->sizes[from] - 1];
        for (int to = 0; to < 3; to++) {
            if (from == to) continue;
            if (current->sizes[to] == 0 || current->rods[to][current->sizes[to] - 1] > top_disk) {
                TowersOfHanoi child;
                copy_state(&child, current);
                int disk = pop_disk(&child, from);
                push_disk(&child, to, disk);
                children[(*count)++] = child;
            }
        }
    }
}

void print_solution(Node* goal) {
    if (goal == NULL) return;
    print_solution(goal->parent);
    animate_towers(&goal->state);
}

// ---------- A* Search Implementation ----------

void a_star_search(TowersOfHanoi* start_state, char heuristic_type) {
    PriorityQueue open = { .size = 0 };

    Node* start = (Node*)malloc(sizeof(Node));
    copy_state(&start->state, start_state);
    start->g_cost = 0;
    start->h_cost = heuristic(&start->state, heuristic_type);
    start->f_cost = start->g_cost + start->h_cost;
    start->parent = NULL;

    pq_push(&open, start);

    while (open.size > 0) {
        Node* current = pq_pop(&open);
        if (is_goal_state(&current->state)) {
            printf("Goal reached!\n");
            print_solution(current);
            return;
        }

        TowersOfHanoi children[10];
        int child_count;
        generate_moves(&current->state, children, &child_count);

        for (int i = 0; i < child_count; i++) {
            if (pq_contains(&open, &children[i])) continue;

            Node* child = (Node*)malloc(sizeof(Node));
            copy_state(&child->state, &children[i]);
            child->g_cost = current->g_cost + 1;
            child->h_cost = heuristic(&child->state, heuristic_type);
            child->f_cost = child->g_cost + child->h_cost;
            child->parent = current;

            pq_push(&open, child);
        }
    }

    printf("No solution found.\n");
}

// ---------- RBFS Search Implementation ----------

#define INF 1000000

Node* create_node(TowersOfHanoi* state, int g, char heuristic_type, Node* parent) {
    Node* node = (Node*)malloc(sizeof(Node));
    copy_state(&node->state, state);
    node->g_cost = g;
    node->h_cost = heuristic(state, heuristic_type);
    node->f_cost = g + node->h_cost;
    node->parent = parent;
    return node;
}

int rbfs(Node* node, int f_limit, char heuristic_type, Node** result) {
    if (is_goal_state(&node->state)) {
        *result = node;
        return 0;
    }

    TowersOfHanoi children_states[10];
    int child_count = 0;
    generate_moves(&node->state, children_states, &child_count);

    if (child_count == 0) return INF;

    Node* children[10];
    for (int i = 0; i < child_count; i++) {
        children[i] = create_node(&children_states[i], node->g_cost + 1, heuristic_type, node);
        if (children[i]->f_cost < node->f_cost)
            children[i]->f_cost = node->f_cost;
    }

    while (1) {
        // Sort children by f-cost
        for (int i = 0; i < child_count - 1; i++) {
            for (int j = i + 1; j < child_count; j++) {
                if (children[i]->f_cost > children[j]->f_cost) {
                    Node* tmp = children[i];
                    children[i] = children[j];
                    children[j] = tmp;
                }
            }
        }

        Node* best = children[0];
        if (best->f_cost > f_limit) return best->f_cost;

        int alternative = (child_count > 1) ? children[1]->f_cost : INF;

        int new_limit = (alternative < f_limit) ? alternative : f_limit;

        int result_f = rbfs(best, new_limit, heuristic_type, result);
        if (*result != NULL) return 0;

        best->f_cost = result_f;
    }
}

void rbfs_search(TowersOfHanoi* start_state, char heuristic_type) {
    Node* start = create_node(start_state, 0, heuristic_type, NULL);
    Node* result = NULL;

    int status = rbfs(start, INF, heuristic_type, &result);
    if (result != NULL) {
        printf("RBFS: Goal reached!\n");
        print_solution(result);
    } else {
        printf("RBFS: No solution found. Status: %d\n", status);
    }
}

