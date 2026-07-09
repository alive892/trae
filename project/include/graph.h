#ifndef GRAPH_H
#define GRAPH_H

#define MAX_NAME 30
#define MAX_VERTICES 100
#define INF 99999

typedef struct {
    int id;
    char name[MAX_NAME];
} Vertex;

// 邻接矩阵
typedef struct {
    Vertex vertices[MAX_VERTICES];
    int adjMatrix[MAX_VERTICES][MAX_VERTICES];
    int vertexCount;
} GraphMatrix;

// 邻接表
typedef struct AdjNode {
    int to;
    int weight;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    Vertex vertex;
    AdjNode *head;
} VertexNode;

typedef struct {
    VertexNode vertices[MAX_VERTICES];
    int vertexCount;
} GraphList;

// 景区系统（同时维护两种结构）
typedef struct {
    GraphMatrix matrix;
    GraphList list;
} ScenicSystem;

// 函数声明
void initSystem(ScenicSystem *sys);
int createScenic(ScenicSystem *sys);
void displayScenic(ScenicSystem *sys);
void showVertices(ScenicSystem *sys);
int addVertex(ScenicSystem *sys, const char *name);
int addEdge(ScenicSystem *sys, int from, int to, int weight);
int findVertexByName(ScenicSystem *sys, const char *name);

#endif