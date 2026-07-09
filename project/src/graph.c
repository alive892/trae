#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 初始化图
void initGraph(GraphList *g) {
    g->vertexCount = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        g->vertices[i].head = NULL;
    }
}

// 根据名称查找顶点编号
int findVertexByName(GraphList *g, const char *name) {
    for (int i = 0; i < g->vertexCount; i++) {
        if (strcmp(g->vertices[i].vertex.name, name) == 0)
            return i;
    }
    return -1;
}

// 添加顶点
int addVertex(GraphList *g, const char *name) {
    int n = g->vertexCount;
    if (n >= MAX_VERTICES) {
        printf("❌ 顶点数量已达上限！\n");
        return -1;
    }
    if (findVertexByName(g, name) != -1) {
        printf("❌ 景点 '%s' 已存在！\n", name);
        return -1;
    }

    g->vertices[n].vertex.id = n;
    strcpy(g->vertices[n].vertex.name, name);
    g->vertices[n].head = NULL;
    g->vertexCount++;
    return n;
}

// 添加边（无向带权）
int addEdge(GraphList *g, int from, int to, int weight) {
    if (from < 0 || from >= g->vertexCount || to < 0 || to >= g->vertexCount) {
        printf("❌ 顶点编号无效！\n");
        return -1;
    }
    if (from == to) {
        printf("❌ 不能添加自环！\n");
        return -1;
    }
    if (weight <= 0) {
        printf("❌ 权值必须为正数！\n");
        return -1;
    }

    // 检查是否已存在
    AdjNode *p = g->vertices[from].head;
    while (p) {
        if (p->to == to) {
            printf("❌ 路径已存在！\n");
            return -1;
        }
        p = p->next;
    }

    // 添加 from -> to
    AdjNode *newNode = (AdjNode*)malloc(sizeof(AdjNode));
    if (!newNode) return -1;
    newNode->to = to;
    newNode->weight = weight;
    newNode->next = g->vertices[from].head;
    g->vertices[from].head = newNode;

    // 添加 to -> from（无向图）
    newNode = (AdjNode*)malloc(sizeof(AdjNode));
    if (!newNode) return -1;
    newNode->to = from;
    newNode->weight = weight;
    newNode->next = g->vertices[to].head;
    g->vertices[to].head = newNode;

    return 0;
}

// 删除边
int removeEdge(GraphList *g, int from, int to) {
    if (from < 0 || from >= g->vertexCount || to < 0 || to >= g->vertexCount) {
        return -1;
    }

    // 删除 from -> to
    AdjNode **pp = &(g->vertices[from].head);
    while (*pp) {
        if ((*pp)->to == to) {
            AdjNode *del = *pp;
            *pp = (*pp)->next;
            free(del);
            break;
        }
        pp = &((*pp)->next);
    }

    // 删除 to -> from
    pp = &(g->vertices[to].head);
    while (*pp) {
        if ((*pp)->to == from) {
            AdjNode *del = *pp;
            *pp = (*pp)->next;
            free(del);
            break;
        }
        pp = &((*pp)->next);
    }
    return 0;
}

// 删除顶点（同时移除所有关联边）
int removeVertex(GraphList *g, int id) {
    if (id < 0 || id >= g->vertexCount) return -1;
    int last = g->vertexCount - 1;

    // 删除所有指向 id 的边（来自其他顶点）
    for (int i = 0; i < g->vertexCount; i++) {
        if (i == id) continue;
        AdjNode **pp = &(g->vertices[i].head);
        while (*pp) {
            if ((*pp)->to == id) {
                AdjNode *del = *pp;
                *pp = (*pp)->next;
                free(del);
            } else {
                pp = &((*pp)->next);
            }
        }
    }

    // 释放 id 顶点的所有边
    AdjNode *p = g->vertices[id].head;
    while (p) {
        AdjNode *next = p->next;
        free(p);
        p = next;
    }
    g->vertices[id].head = NULL;

    // 如果删除的不是最后一个，将最后一个移到 id 位置
    if (id != last) {
        g->vertices[id] = g->vertices[last];
        g->vertices[id].vertex.id = id;
        // 更新其他顶点中指向 last 的边
        for (int i = 0; i < g->vertexCount; i++) {
            AdjNode *q = g->vertices[i].head;
            while (q) {
                if (q->to == last) q->to = id;
                q = q->next;
            }
        }
    }
    g->vertices[last].head = NULL;
    g->vertexCount--;
    return 0;
}

// 查询是否有直接边
int hasEdge(GraphList *g, int from, int to) {
    if (from < 0 || from >= g->vertexCount || to < 0 || to >= g->vertexCount)
        return 0;
    AdjNode *p = g->vertices[from].head;
    while (p) {
        if (p->to == to) return 1;
        p = p->next;
    }
    return 0;
}

// 打印邻接表
void printGraph(GraphList *g) {
    if (g->vertexCount == 0) {
        printf("\n⚠️ 景区图为空！\n");
        return;
    }

    printf("\n========== 邻接表 ==========\n");
    for (int i = 0; i < g->vertexCount; i++) {
        printf("%s -> ", g->vertices[i].vertex.name);
        AdjNode *p = g->vertices[i].head;
        if (!p) {
            printf("(无)\n");
            continue;
        }
        while (p) {
            printf("%s(%d) ", g->vertices[p->to].vertex.name, p->weight);
            p = p->next;
        }
        printf("\n");
    }
}

// 显示景点列表
void showVertices(GraphList *g) {
    if (g->vertexCount == 0) {
        printf("\n⚠️ 景区图为空！\n");
        return;
    }

    printf("\n========== 景点列表 ==========\n");
    printf("编号\t名称\n");
    printf("----\t----\n");
    for (int i = 0; i < g->vertexCount; i++) {
        printf("%d\t%s\n", i, g->vertices[i].vertex.name);
    }
    printf("共 %d 个景点\n", g->vertexCount);
}

// 交互式创建图
int createGraph(GraphList *g) {
    int vCount, eCount;
    char name[MAX_NAME];
    int from, to, weight;

    printf("\n========== 创建景区图 ==========\n");
    printf("请输入景点数量: ");
    scanf("%d", &vCount);
    if (vCount <= 0 || vCount > MAX_VERTICES) return -1;

    initGraph(g);

    for (int i = 0; i < vCount; i++) {
        printf("请输入第 %d 个景点名称: ", i + 1);
        scanf("%s", name);
        addVertex(g, name);
    }

    printf("请输入路径数量: ");
    scanf("%d", &eCount);
    if (eCount < 0) return -1;

    for (int i = 0; i < eCount; i++) {
        printf("请输入第 %d 条路径 (起点编号 终点编号 权值): ", i + 1);
        scanf("%d %d %d", &from, &to, &weight);
        addEdge(g, from, to, weight);
    }

    printf("\n✅ 创建成功！共 %d 个景点，%d 条路径。\n",
           g->vertexCount, eCount);
    return 0;
}