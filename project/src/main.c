#include "graph.h"
#include <stdio.h>
#include <windows.h>   // 解决 Windows 控制台 UTF-8 乱码

void printMenu() {
    printf("\n========================================\n");
    printf("       景区规划系统（邻接表）\n");
    printf("========================================\n");
    printf("  1. 创建景区图\n");
    printf("  2. 显示景区图（邻接表）\n");
    printf("  3. 显示景点列表\n");
    printf("  4. 添加景点\n");
    printf("  5. 添加路径\n");
    printf("  0. 退出系统\n");
    printf("========================================\n");
    printf("请选择: ");
}

int main() {
    // 解决中文乱码（Windows 终端）
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    GraphList g;
    initGraph(&g);

    int choice;
    char name[MAX_NAME];
    int from, to, weight;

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
            case 0:
                printf("感谢使用景区规划系统，再见！\n");
                return 0;
            default:
                printf("无效选择，请重新输入！\n");
        }
    }
    return 0;
}