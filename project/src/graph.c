#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void initSystem(ScenicSystem *sys) {
    sys->matrix.vertexCount = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            sys->matrix.adjMatrix[i][j] = (i == j) ? 0 : INF;
        }
    }
    sys->list.vertexCount = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        sys->list.vertices[i].head = NULL;
    }
}

int findVertexByName(ScenicSystem *sys, const char *name) {
    for (int i = 0; i < sys->matrix.vertexCount; i++) {
        if (strcmp(sys->matrix.vertices[i].name, name) == 0)
            return i;
    }
    return -1;
}

int createScenic(ScenicSystem *sys) {
    int vCount, eCount;
    char name[MAX_NAME];
    int from, to, weight;

    printf("\n========== 创建景区图 ==========\n");
    printf("请输入景点数量: ");
    scanf("%d", &vCount);
    if (vCount <= 0 || vCount > MAX_VERTICES) return -1;

    initSystem(sys);

    for (int i = 0; i < vCount; i++) {
        printf("请输入第 %d 个景点名称: ", i + 1);
        scanf("%s", name);
        addVertex(sys, name);
    }

    printf("请输入路径数量: ");
    scanf("%d", &eCount);
    if (eCount < 0) return -1;

    for (int i = 0; i < eCount; i++) {
        printf("请输入第 %d 条路径 (起点 终点 权值): ", i + 1);
        scanf("%d %d %d", &from, &to, &weight);
        addEdge(sys, from, to, weight);
    }

    printf("\n✅ 创建成功！共 %d 个景点，%d 条路径。\n",
           sys->matrix.vertexCount, eCount);
    return 0;
}

void displayScenic(ScenicSystem *sys) {
    if (sys->matrix.vertexCount == 0) {
        printf("\n⚠️ 景区图为空！\n");
        return;
    }

    int n = sys->matrix.vertexCount;

    printf("\n========== 邻接矩阵 ==========\n");
    printf("    ");
    for (int i = 0; i < n; i++)
        printf("%8s ", sys->matrix.vertices[i].name);
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%8s ", sys->matrix.vertices[i].name);
        for (int j = 0; j < n; j++) {
            if (sys->matrix.adjMatrix[i][j] == INF)
                printf("    ∞  ");
            else
                printf("%8d ", sys->matrix.adjMatrix[i][j]);
        }
        printf("\n");
    }

    printf("\n========== 邻接表 ==========\n");
    for (int i = 0; i < n; i++) {
        printf("%s -> ", sys->list.vertices[i].vertex.name);
        AdjNode *p = sys->list.vertices[i].head;
        if (!p) {
            printf("(无)\n");
            continue;
        }
        while (p) {
            printf("%s(%d) ", sys->list.vertices[p->to].vertex.name, p->weight);
            p = p->next;
        }
        printf("\n");
    }
}

void showVertices(ScenicSystem *sys) {
    if (sys->matrix.vertexCount == 0) {
        printf("\n⚠️ 景区图为空！\n");
        return;
    }

    printf("\n========== 景点列表 ==========\n");
    printf("编号\t名称\n");
    printf("----\t----\n");
    for (int i = 0; i < sys->matrix.vertexCount; i++) {
        printf("%d\t%s\n", i, sys->matrix.vertices[i].name);
    }
    printf("共 %d 个景点\n", sys->matrix.vertexCount);
}

int addVertex(ScenicSystem *sys, const char *name) {
    int n = sys->matrix.vertexCount;
    if (findVertexByName(sys, name) != -1) {
        printf("景点 %s 已存在！\n", name);
        return -1;
    }
    if (n >= MAX_VERTICES) return -1;

    sys->matrix.vertices[n].id = n;
    strcpy(sys->matrix.vertices[n].name, name);
    sys->matrix.vertexCount++;

    sys->list.vertices[n].vertex.id = n;
    strcpy(sys->list.vertices[n].vertex.name, name);
    sys->list.vertices[n].head = NULL;
    sys->list.vertexCount++;

    for (int i = 0; i < n + 1; i++) {
        sys->matrix.adjMatrix[i][n] = (i == n) ? 0 : INF;
        sys->matrix.adjMatrix[n][i] = (i == n) ? 0 : INF;
    }

    return 0;
}

int addEdge(ScenicSystem *sys, int from, int to, int weight) {
    int n = sys->matrix.vertexCount;
    if (from < 0 || from >= n || to < 0 || to >= n) {
        printf("景点编号无效！\n");
        return -1;
    }
    if (from == to) {
        printf("不能添加自环！\n");
        return -1;
    }
    if (weight <= 0) {
        printf("权值必须为正数！\n");
        return -1;
    }
    if (sys->matrix.adjMatrix[from][to] != INF) {
        printf("路径已存在！\n");
        return -1;
    }

    sys->matrix.adjMatrix[from][to] = weight;
    sys->matrix.adjMatrix[to][from] = weight;

    AdjNode *p = sys->list.vertices[from].head;
    while (p) {
        if (p->to == to) return -1;
        p = p->next;
    }

    AdjNode *newNode = (AdjNode*)malloc(sizeof(AdjNode));
    newNode->to = to;
    newNode->weight = weight;
    newNode->next = sys->list.vertices[from].head;
    sys->list.vertices[from].head = newNode;

    newNode = (AdjNode*)malloc(sizeof(AdjNode));
    newNode->to = from;
    newNode->weight = weight;
    newNode->next = sys->list.vertices[to].head;
    sys->list.vertices[to].head = newNode;

    return 0;
}