#include "graph_io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ---------- 保存图 ----------
int saveGraph(GraphList *g, const char *filename) {
    if (g->vertexCount == 0) {
        printf("❌ 图为空，无法保存！\n");
        return -1;
    }

    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("❌ 无法打开文件 %s 进行写入！\n", filename);
        return -1;
    }

    // 写入顶点数
    fprintf(fp, "%d\n", g->vertexCount);
    // 写入顶点名称
    for (int i = 0; i < g->vertexCount; i++) {
        fprintf(fp, "%s\n", g->vertices[i].vertex.name);
    }

    // 收集所有边（无向图只存一次，且起点编号 < 终点编号）
    // 为了简单，这里先统计边数（去重）
    int edgeCount = 0;
    // 用临时数组保存边（最多 MAX_VERTICES*MAX_VERTICES 条）
    typedef struct {
        int from, to, weight;
    } EdgeRec;
    EdgeRec edges[MAX_VERTICES * MAX_VERTICES];

    for (int i = 0; i < g->vertexCount; i++) {
        AdjNode *p = g->vertices[i].head;
        while (p) {
            if (i < p->to) {  // 只存一次
                edges[edgeCount].from = i;
                edges[edgeCount].to = p->to;
                edges[edgeCount].weight = p->weight;
                edgeCount++;
            }
            p = p->next;
        }
    }

    // 写入边数
    fprintf(fp, "%d\n", edgeCount);
    // 写入每条边
    for (int i = 0; i < edgeCount; i++) {
        fprintf(fp, "%d %d %d\n", edges[i].from, edges[i].to, edges[i].weight);
    }

    fclose(fp);
    printf("✅ 图已保存到 %s\n", filename);
    return 0;
}

// ---------- 加载图 ----------
int loadGraph(GraphList *g, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("❌ 无法打开文件 %s 进行读取！\n", filename);
        return -1;
    }

    // 清空当前图（释放内存）
    // 删除所有顶点（会释放边内存）
    while (g->vertexCount > 0) {
        removeVertex(g, 0);  // 重复删除顶点0
    }

    int vCount;
    if (fscanf(fp, "%d\n", &vCount) != 1 || vCount <= 0 || vCount > MAX_VERTICES) {
        printf("❌ 文件格式错误！\n");
        fclose(fp);
        return -1;
    }

    char name[MAX_NAME];
    for (int i = 0; i < vCount; i++) {
        if (fscanf(fp, "%s\n", name) != 1) {
            printf("❌ 读取顶点名称失败！\n");
            fclose(fp);
            return -1;
        }
        addVertex(g, name);
    }

    int eCount;
    if (fscanf(fp, "%d\n", &eCount) != 1) {
        printf("❌ 读取边数失败！\n");
        fclose(fp);
        return -1;
    }

    int from, to, weight;
    for (int i = 0; i < eCount; i++) {
        if (fscanf(fp, "%d %d %d\n", &from, &to, &weight) != 3) {
            printf("❌ 读取边信息失败！\n");
            fclose(fp);
            return -1;
        }
        addEdge(g, from, to, weight);
    }

    fclose(fp);
    printf("✅ 图已从 %s 加载成功！共 %d 个顶点，%d 条边。\n",
           filename, g->vertexCount, eCount);
    return 0;
}

// ---------- 导出 DOT 格式 ----------
void exportDOT(GraphList *g, const char *filename) {
    if (g->vertexCount == 0) {
        printf("❌ 图为空，无法导出！\n");
        return;
    }

    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("❌ 无法创建 DOT 文件！\n");
        return;
    }

    // 写入 DOT 头部
    fprintf(fp, "graph G {\n");
    fprintf(fp, "    // 景区图，自动生成\n");
    fprintf(fp, "    // 顶点列表\n");

    // 写入顶点（带标签）
    for (int i = 0; i < g->vertexCount; i++) {
        fprintf(fp, "    %d [label=\"%s\"];\n",
                i, g->vertices[i].vertex.name);
    }

    // 写入边（无向图，用 --，确保不重复）
    fprintf(fp, "\n    // 边列表\n");
    for (int i = 0; i < g->vertexCount; i++) {
        AdjNode *p = g->vertices[i].head;
        while (p) {
            if (i < p->to) {  // 只输出一次
                fprintf(fp, "    %d -- %d [label=\"%d\"];\n",
                        i, p->to, p->weight);
            }
            p = p->next;
        }
    }

    fprintf(fp, "}\n");
    fclose(fp);

    printf("✅ DOT 文件已导出到 %s\n", filename);
    printf("   可以使用 Graphviz 的 dot 命令生成图片：\n");
    printf("   dot -Tpng %s -o graph.png\n", filename);
}