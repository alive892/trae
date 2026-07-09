#include "graph.h"
#include <stdio.h>

void printMenu() {
    printf("\n========================================\n");
    printf("       景区规划系统\n");
    printf("========================================\n");
    printf("  1. 创建景区图\n");
    printf("  2. 显示景区图\n");
    printf("  3. 显示景点列表\n");
    printf("  4. 添加景点\n");
    printf("  5. 添加路径\n");
    printf("  0. 退出系统\n");
    printf("========================================\n");
    printf("请选择: ");
}

int main() {
    ScenicSystem sys;
    initSystem(&sys);

    int choice;
    char name[MAX_NAME];
    int from, to, weight;

    while (1) {
        printMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createScenic(&sys);
                break;
            case 2:
                displayScenic(&sys);
                break;
            case 3:
                showVertices(&sys);
                break;
            case 4:
                printf("请输入新景点名称: ");
                scanf("%s", name);
                if (addVertex(&sys, name) == 0)
                    printf("✅ 景点 %s 添加成功！\n", name);
                break;
            case 5:
                printf("请输入起点 终点 权值: ");
                scanf("%d %d %d", &from, &to, &weight);
                if (addEdge(&sys, from, to, weight) == 0)
                    printf("✅ 路径添加成功！\n");
                break;
            case 0:
                printf("感谢使用景区规划系统，再见！\n");
                return 0;
            default:
                printf("无效选择，请重新输入！\n");
                printf("结束\n");
        }
    }
    return 0;
}