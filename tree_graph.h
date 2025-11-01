#ifndef TREE_GRAPH_H
#define TREE_GRAPH_H

#include "peg_stack.h"

typedef struct GraphNode
{
    // Heuristic data
    int heuristicValue;
    int cumulativeCost;
    int totalCost;

    struct GraphNode* parent;
    struct GraphNode* left;
    struct GraphNode* middle;
    struct GraphNode* right;
} GraphNode;

// Function prototypes
void initGraphNode(GraphNode* node, char heuristic);
void setParent(GraphNode* node, GraphNode* parent);
void setLeftChild(GraphNode* node, GraphNode* child);

#endif // TREE_GRAPH_H
