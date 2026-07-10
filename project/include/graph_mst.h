#ifndef GRAPH_MST_H
#define GRAPH_MST_H

#include "graph.h"

// Prim 算法：生成最小生成树，打印选中的边和总权值
void primMST(GraphList *g, int start);

// Kruskal 算法：生成最小生成树，打印选中的边和总权值
void kruskalMST(GraphList *g);

#endif