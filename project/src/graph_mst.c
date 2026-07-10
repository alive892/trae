#include "graph_mst.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

// ---------- Prim 算法 ----------
void primMST(GraphList *g, int start) {
    if (g->vertexCount == 0 || start < 0 || start >= g->vertexCount) {
        printf("❌ 图为空或起始顶点无效！\n");
        return;
    }

    int n = g->vertexCount;
    int visited[MAX_VERTICES] = {0};
    int dist[MAX_VERTICES];
    int parent[MAX_VERTICES];

    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
        parent[i] = -1;
    }
    dist[start] = 0;

    int totalWeight = 0;
    int edgeCount = 0;

    for (int count = 0; count < n; count++) {
        // 找未访问且距离最小的顶点
        int minDist = INT_MAX;
        int minIndex = -1;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                minIndex = i;
            }
        }

        if (minIndex == -1) break;

        visited[minIndex] = 1;
        totalWeight += dist[minIndex];

        if (parent[minIndex] != -1) {
            printf("  选中边: %s -- %s (权值: %d)\n",
                   g->vertices[parent[minIndex]].vertex.name,
                   g->vertices[minIndex].vertex.name,
                   dist[minIndex]);
            edgeCount++;
        }

        // 更新邻接顶点的距离
        AdjNode *p = g->vertices[minIndex].head;
        while (p) {
            if (!visited[p->to] && p->weight < dist[p->to]) {
                dist[p->to] = p->weight;
                parent[p->to] = minIndex;
            }
            p = p->next;
        }
    }

    printf("\n✅ Prim 最小生成树总权值: %d\n", totalWeight);
    if (edgeCount != n - 1) {
        printf("⚠️ 图不连通，生成的是部分树\n");
    }
}

// ---------- Kruskal 算法 ----------
// 边结构体（用于排序）
typedef struct {
    int from;
    int to;
    int weight;
} KEdge;

// 并查集（Union-Find）
typedef struct {
    int parent[MAX_VERTICES];
    int rank[MAX_VERTICES];
} UnionFind;

void uf_init(UnionFind *uf, int n) {
    for (int i = 0; i < n; i++) {
        uf->parent[i] = i;
        uf->rank[i] = 0;
    }
}

int uf_find(UnionFind *uf, int x) {
    if (uf->parent[x] != x)
        uf->parent[x] = uf_find(uf, uf->parent[x]);
    return uf->parent[x];
}

int uf_union(UnionFind *uf, int x, int y) {
    int rx = uf_find(uf, x);
    int ry = uf_find(uf, y);
    if (rx == ry) return 0;
    if (uf->rank[rx] < uf->rank[ry])
        uf->parent[rx] = ry;
    else if (uf->rank[rx] > uf->rank[ry])
        uf->parent[ry] = rx;
    else {
        uf->parent[ry] = rx;
        uf->rank[rx]++;
    }
    return 1;
}

// 边排序比较函数
int cmpEdge(const void *a, const void *b) {
    return ((KEdge*)a)->weight - ((KEdge*)b)->weight;
}

void kruskalMST(GraphList *g) {
    if (g->vertexCount == 0) {
        printf("❌ 图为空！\n");
        return;
    }

    int n = g->vertexCount;
    int edgeCount = 0;

    // 1. 收集所有边到数组中
    KEdge edges[MAX_VERTICES * MAX_VERTICES];
    for (int i = 0; i < n; i++) {
        AdjNode *p = g->vertices[i].head;
        while (p) {
            // 只添加 i < p->to 的边，避免重复
            if (i < p->to) {
                edges[edgeCount].from = i;
                edges[edgeCount].to = p->to;
                edges[edgeCount].weight = p->weight;
                edgeCount++;
            }
            p = p->next;
        }
    }

    if (edgeCount == 0) {
        printf("❌ 图中没有边！\n");
        return;
    }

    // 2. 按权值排序
    qsort(edges, edgeCount, sizeof(KEdge), cmpEdge);

    // 3. 并查集 + 贪心选边
    UnionFind uf;
    uf_init(&uf, n);

    int selectedEdges = 0;
    int totalWeight = 0;

    printf("\n========== Kruskal 最小生成树 ==========\n");
    for (int i = 0; i < edgeCount && selectedEdges < n - 1; i++) {
        if (uf_union(&uf, edges[i].from, edges[i].to)) {
            printf("  选中边: %s -- %s (权值: %d)\n",
                   g->vertices[edges[i].from].vertex.name,
                   g->vertices[edges[i].to].vertex.name,
                   edges[i].weight);
            totalWeight += edges[i].weight;
            selectedEdges++;
        }
    }

    printf("\n✅ Kruskal 最小生成树总权值: %d\n", totalWeight);
    if (selectedEdges != n - 1) {
        printf("⚠️ 图不连通，生成的是部分树\n");
    }
}