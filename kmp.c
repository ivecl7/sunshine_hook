#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// 计算 next 数组（从下标 0 开始）
void computeNextArray(const char* pattern, int* next) {
    int len = strlen(pattern);
    next[0] = -1;  // 初始化 next[0]

    int i = 0;  // 主串指针
    int j = -1; // 模式串指针

    while (i < len - 1) {
        if (j == -1 || pattern[i] == pattern[j]) {
            i++;
            j++;
            next[i] = j;
        } else {
            j = next[j];
        }
    }
}

// 优化版计算 next 数组（避免多余比较）
void computeNextArrayOptimized(const char* pattern, int* next) {
    int len = strlen(pattern);
    next[0] = -1;

    int i = 0;
    int j = -1;

    while (i < len - 1) {
        if (j == -1 || pattern[i] == pattern[j]) {
            i++;
            j++;

            // 优化：如果 pattern[i] == pattern[j]，则 next[i] = next[j]
            if (pattern[i] != pattern[j]) {
                next[i] = j;
            } else {
                next[i] = next[j];
            }
        } else {
            j = next[j];
        }
    }
}

// 打印 next 数组
void printNextArray(const char* pattern, const int* next) {
    int len = strlen(pattern);

    printf("模式串: %s\n", pattern);
    printf("下标 i:  ");
    for (int i = 0; i < len; i++) {
        printf("%2d ", i);
    }
    printf("\n");

    printf("字符:    ");
    for (int i = 0; i < len; i++) {
        printf(" %c ", pattern[i]);
    }
    printf("\n");

    printf("next[i]: ");
    for (int i = 0; i < len; i++) {
        printf("%2d ", next[i]);
    }
    printf("\n\n");
}

// 主函数演示
int main() {
  char pattern[] = "CLIENT CONNECTED";
  int len = strlen(pattern);

  // 分配 next 数组内存
  int *next = (int *)malloc(len * sizeof(int));

  if (next == NULL) {
    printf("内存分配失败！\n");
    return 1;
  }

    printf("=== KMP算法 Next数组计算演示 ===\n\n");

    // 计算并打印标准 next 数组
    computeNextArray(pattern, next);
    printf("1. 标准next数组:\n");
    printNextArray(pattern, next);

    // 计算并打印优化版 next 数组
    computeNextArrayOptimized(pattern, next);
    printf("2. 优化版next数组:\n");
    printNextArray(pattern, next);

    // 释放内存
    free(next);

    return 0;
}
