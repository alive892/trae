#ifndef GRAPH_SHORTEST_H
#define GRAPH_SHORTEST_H

#include "graph.h"

// Dijkstra 算法：计算从 start 到所有顶点的最短路径
// 结果保存在 dist 数组中，dist[i] 表示 start 到 i 的最短距离
// 返回 0 成功，-1 失败
int dijkstra(GraphList *g, int start, int dist[]);

// Floyd 算法：计算所有顶点对之间的最短路径
// 结果保存在 dist 二维数组中，dist[i][j] 表示 i 到 j 的最短距离
// 返回 0 成功，-1 失败
int floyd(GraphList *g, int dist[MAX_VERTICES][MAX_VERTICES]);

// 打印最短路径结果（辅助函数）
void printDistArray(GraphList *g, int dist[], int start);
void printFloydResult(GraphList *g, int dist[MAX_VERTICES][MAX_VERTICES]);

#endif