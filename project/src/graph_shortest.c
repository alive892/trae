#include "graph_shortest.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

// ---------- Dijkstra 算法 ----------
int dijkstra(GraphList *g, int start, int dist[]) {
    if (g->vertexCount == 0 || start < 0 || start >= g->vertexCount) {
        return -1;
    }

    int n = g->vertexCount;
    int visited[MAX_VERTICES] = {0};

    // 初始化距离数组
    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
    }
    dist[start] = 0;

    // 主循环：每次选一个未访问的、距离最小的顶点
    for (int count = 0; count < n - 1; count++) {
        // 找到未访问的顶点中距离最小的
        int minDist = INT_MAX;
        int minIndex = -1;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                minIndex = i;
            }
        }

        if (minIndex == -1) break;  // 剩余顶点不可达

        visited[minIndex] = 1;

        // 更新邻接顶点的距离
        AdjNode *p = g->vertices[minIndex].head;
        while (p) {
            if (!visited[p->to] && dist[minIndex] != INT_MAX &&
                dist[minIndex] + p->weight < dist[p->to]) {
                dist[p->to] = dist[minIndex] + p->weight;
            }
            p = p->next;
        }
    }

    return 0;
}

// ---------- Floyd 算法 ----------
int floyd(GraphList *g, int dist[MAX_VERTICES][MAX_VERTICES]) {
    int n = g->vertexCount;
    if (n == 0) return -1;

    // 初始化 dist 矩阵
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dist[i][j] = (i == j) ? 0 : INT_MAX;
        }
    }

    // 从邻接表填充边权值
    for (int i = 0; i < n; i++) {
        AdjNode *p = g->vertices[i].head;
        while (p) {
            dist[i][p->to] = p->weight;
            p = p->next;
        }
    }

    // Floyd 三重循环
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (dist[i][k] == INT_MAX) continue;  // 剪枝优化
            for (int j = 0; j < n; j++) {
                if (dist[k][j] == INT_MAX) continue;
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    return 0;
}

// ---------- 辅助打印函数 ----------
void printDistArray(GraphList *g, int dist[], int start) {
    if (g->vertexCount == 0) {
        printf("图为空！\n");
        return;
    }

    printf("\n========== Dijkstra 最短路径（从 %s 出发） ==========\n",
           g->vertices[start].vertex.name);
    printf("目标\t距离\n");
    printf("----\t----\n");
    for (int i = 0; i < g->vertexCount; i++) {
        printf("%s\t", g->vertices[i].vertex.name);
        if (dist[i] == INT_MAX)
            printf("∞\n");
        else
            printf("%d\n", dist[i]);
    }
}

void printFloydResult(GraphList *g, int dist[MAX_VERTICES][MAX_VERTICES]) {
    if (g->vertexCount == 0) {
        printf("图为空！\n");
        return;
    }

    int n = g->vertexCount;
    printf("\n========== Floyd 全源最短路径 ==========\n");
    printf("    ");
    for (int i = 0; i < n; i++) {
        printf("%8s ", g->vertices[i].vertex.name);
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%8s ", g->vertices[i].vertex.name);
        for (int j = 0; j < n; j++) {
            if (dist[i][j] == INT_MAX)
                printf("    ∞  ");
            else
                printf("%8d ", dist[i][j]);
        }
        printf("\n");
    }
}