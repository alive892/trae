#include "graph_algo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ---------- DFS 递归辅助 ----------
void DFS(GraphList *g, int start, int visited[]) {
    visited[start] = 1;
    printf("%s ", g->vertices[start].vertex.name);

    AdjNode *p = g->vertices[start].head;
    while (p) {
        if (!visited[p->to]) {
            DFS(g, p->to, visited);
        }
        p = p->next;
    }
}

void DFS_Traverse(GraphList *g, int start) {
    if (g->vertexCount == 0 || start < 0 || start >= g->vertexCount) {
        printf("❌ 起始顶点无效或图为空！\n");
        return;
    }

    int visited[MAX_VERTICES] = {0};
    printf("DFS 从 %s 开始：", g->vertices[start].vertex.name);
    DFS(g, start, visited);
    printf("\n");
}

// ---------- BFS（使用数组模拟队列） ----------
void BFS_Traverse(GraphList *g, int start) {
    if (g->vertexCount == 0 || start < 0 || start >= g->vertexCount) {
        printf("❌ 起始顶点无效或图为空！\n");
        return;
    }

    int visited[MAX_VERTICES] = {0};
    int queue[MAX_VERTICES];
    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    printf("BFS 从 %s 开始：", g->vertices[start].vertex.name);
    while (front < rear) {
        int cur = queue[front++];
        printf("%s ", g->vertices[cur].vertex.name);

        AdjNode *p = g->vertices[cur].head;
        while (p) {
            if (!visited[p->to]) {
                visited[p->to] = 1;
                queue[rear++] = p->to;
            }
            p = p->next;
        }
    }
    printf("\n");
}

// ---------- 连通性检查 ----------
int isConnected(GraphList *g) {
    if (g->vertexCount == 0) return 1;

    int visited[MAX_VERTICES] = {0};
    // 从顶点 0 开始 DFS
    DFS(g, 0, visited);

    for (int i = 0; i < g->vertexCount; i++) {
        if (!visited[i]) return 0;
    }
    return 1;
}

// ---------- 环检测（无向图，使用父节点标记） ----------
int hasCycleDFS(GraphList *g, int cur, int parent, int visited[]) {
    visited[cur] = 1;

    AdjNode *p = g->vertices[cur].head;
    while (p) {
        if (!visited[p->to]) {
            if (hasCycleDFS(g, p->to, cur, visited))
                return 1;
        } else if (p->to != parent) {
            // 遇到已访问且不是父节点 ⇒ 有环
            return 1;
        }
        p = p->next;
    }
    return 0;
}

int hasCycle(GraphList *g) {
    int visited[MAX_VERTICES] = {0};
    for (int i = 0; i < g->vertexCount; i++) {
        if (!visited[i]) {
            if (hasCycleDFS(g, i, -1, visited))
                return 1;
        }
    }
    return 0;
}