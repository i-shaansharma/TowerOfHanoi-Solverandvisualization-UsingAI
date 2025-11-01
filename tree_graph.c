#include "tree_graph.h"
#include <stdlib.h>

void initGraphNode(GraphNode* node, char heuristic) {
    if (!node) return;
    node->heuristicValue = heuristic;
    node->cumulativeCost = 0;
    node->totalCost = 0;
    node->parent = NULL;
    node->left = NULL;
    node->middle = NULL;
    node->right = NULL;
}

void setParent(GraphNode* node, GraphNode* parent) {
    if (node) node->parent = parent;
}

void setLeftChild(GraphNode* node, GraphNode* child) {
    if (node) node->left = child;
}
