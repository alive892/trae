#ifndef GRAPH_ALGO_H
#define GRAPH_ALGO_H

#include "graph.h"

// 深度优先遍历（DFS），打印访问顺序
void DFS(GraphList *g, int start, int visited[]);
void DFS_Traverse(GraphList *g, int start);

// 广度优先遍历（BFS），打印访问顺序
void BFS_Traverse(GraphList *g, int start);

// 检查图是否连通（从顶点0出发是否能访问到所有顶点）
int isConnected(GraphList *g);

// 检测是否存在环（无向图）
int hasCycle(GraphList *g);

#endif