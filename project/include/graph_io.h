#ifndef GRAPH_IO_H
#define GRAPH_IO_H

#include "graph.h"

// 保存图到文件（自定义格式）
// 格式：第一行顶点数，接下来每行顶点名称，然后边数，接下来每行：起点编号 终点编号 权值
int saveGraph(GraphList *g, const char *filename);

// 从文件加载图（清空当前图再构建）
int loadGraph(GraphList *g, const char *filename);

// 导出 DOT 格式文件（用于 Graphviz 可视化）
void exportDOT(GraphList *g, const char *filename);

#endif