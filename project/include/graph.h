#ifndef GRAPH_H
#define GRAPH_H

#define MAX_NAME 30
#define MAX_VERTICES 100
#define INF 99999   // 用于表示无路径，但在邻接表中不会用到

// 景点结构体
typedef struct {
    int id;
    char name[MAX_NAME];
} Vertex;

// 邻接表节点
typedef struct AdjNode {
    int to;
    int weight;
    struct AdjNode *next;
} AdjNode;

// 顶点节点（包含顶点信息和邻接链表头）
typedef struct {
    Vertex vertex;
    AdjNode *head;
} VertexNode;

// 图结构（只使用邻接表）
typedef struct {
    VertexNode vertices[MAX_VERTICES];
    int vertexCount;
} GraphList;

// 函数声明
void initGraph(GraphList *g);
int addVertex(GraphList *g, const char *name);
int addEdge(GraphList *g, int from, int to, int weight);
int removeEdge(GraphList *g, int from, int to);
int removeVertex(GraphList *g, int id);
int hasEdge(GraphList *g, int from, int to);
int findVertexByName(GraphList *g, const char *name);
void printGraph(GraphList *g);
void showVertices(GraphList *g);

// 交互式创建图
int createGraph(GraphList *g);

#endif