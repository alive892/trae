#include "graph.h"
#include "graph_io.h"
#include "graph_algo.h"
#include "graph_shortest.h"
#include "graph_mst.h"
#include <stdio.h>
#include <windows.h>
#include <limits.h>

void printMenu() {
    printf("\n========================================\n");
    printf("       景区规划系统（邻接表）\n");
    printf("========================================\n");
    printf("  1. 创建景区图\n");
    printf("  2. 显示景区图（邻接表）\n");
    printf("  3. 显示景点列表\n");
    printf("  4. 添加景点\n");
    printf("  5. 添加路径\n");
    printf("  6. DFS 遍历\n");
    printf("  7. BFS 遍历\n");
    printf("  8. 检查连通性\n");
    printf("  9. 检测环\n");
    printf(" 10. Dijkstra 单源最短路径\n");
    printf(" 11. Floyd 全源最短路径\n");
    printf(" 12. Prim 最小生成树\n");
    printf(" 13. Kruskal 最小生成树\n");
    printf(" 14. 保存景区图\n");
    printf(" 15. 加载景区图\n");
    printf(" 16. 导出 DOT 格式\n");
    printf("  0. 退出系统\n");
    printf("========================================\n");
    printf("请选择: ");
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    
    GraphList g;
    initGraph(&g);

    int choice;
    char name[MAX_NAME];
    int from, to, weight;
    int start;
    int dist[MAX_VERTICES];
    int floydDist[MAX_VERTICES][MAX_VERTICES];

    while (1) {
        printMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createGraph(&g);
                break;
            case 2:
                printGraph(&g);
                break;
            case 3:
                showVertices(&g);
                break;
            case 4:
                printf("请输入新景点名称: ");
                scanf("%s", name);
                if (addVertex(&g, name) != -1)
                    printf("✅ 景点 %s 添加成功！\n", name);
                break;
            case 5:
                printf("请输入起点编号 终点编号 权值: ");
                scanf("%d %d %d", &from, &to, &weight);
                if (addEdge(&g, from, to, weight) == 0)
                    printf("✅ 路径添加成功！\n");
                break;
            case 6:
                printf("请输入起始景点编号: ");
                scanf("%d", &start);
                DFS_Traverse(&g, start);
                break;
            case 7:
                printf("请输入起始景点编号: ");
                scanf("%d", &start);
                BFS_Traverse(&g, start);
                break;
            case 8:
                if (isConnected(&g))
                    printf("✅ 图是连通的！\n");
                else
                    printf("❌ 图不连通！\n");
                break;
            case 9:
                if (hasCycle(&g))
                    printf("❌ 图中存在环！\n");
                else
                    printf("✅ 图中不存在环！\n");
                break;
            case 10:
                printf("请输入起始景点编号: ");
                scanf("%d", &start);
                if (dijkstra(&g, start, dist) == 0)
                    printDistArray(&g, dist, start);
                else
                    printf("❌ 计算失败！\n");
                break;
            case 11:
                if (floyd(&g, floydDist) == 0)
                    printFloydResult(&g, floydDist);
                else
                    printf("❌ 计算失败！\n");
                break;
            case 12:
                printf("请输入起始景点编号: ");
                scanf("%d", &start);
                primMST(&g, start);   // ✅ 两个参数
                break;
            case 13:
                kruskalMST(&g);       // ✅ 一个参数
                break;
            case 14:
                printf("请输入保存文件名（如 graph.txt）: ");
                scanf("%s", name);  // 复用 name 变量
                saveGraph(&g, name);
                break;
            case 15:
                printf("请输入加载文件名: ");
                scanf("%s", name);
                loadGraph(&g, name);
                break;
             case 16:
                printf("请输入 DOT 文件名（如 graph.dot）: ");
                scanf("%s", name);
                exportDOT(&g, name);
                break;
            case 0:
                printf("感谢使用景区规划系统，再见！\n");
                return 0;
            default:
                printf("无效选择，请重新输入！\n");
        }
    }
    return 0;
}