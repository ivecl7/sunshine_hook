#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/stat.h>
#include <unistd.h>
#define PATTERN "CLIENT CONNECTED"
#define LOGPATH "/home/ivecl/.config/sunshine/sunshine.log"
#define WALLPAPERPATH "/home/ivecl/Pictures/wallpaper"

int main(int argc, char *argv[]) {
  // 打开文件
  FILE *file = fopen(LOGPATH, "r");
  if (!file) {
    perror("fopen");
    exit(1);
  }

  // 读缓冲
  char buffer[4096];

  // 打开文件
  int fd = open(LOGPATH, O_RDONLY);
  if (fd == -1) {
    perror("open");
    exit(1);
  }

  // 获取当前打开的文件的信息
  struct stat st;
  if (fstat(fd, &st) == -1) {
    perror("fstat");
    // 没有获取到文件信息需要关闭文件再退出
    close(fd);
    exit(1);
  }

  // 获取文件的偏移量
  // off_t 通常是 64 位整数，足够获取超过 2 GB 大小的文件
  off_t last_size = st.st_size;
  lseek(fd, 0, SEEK_END);
  ssize_t bytes_read;

  // 已经算好了的 next 数组
  int next[16] = {-1, 0, 0, 0, 0, 0, 0, -1, 1, 0, 0, 0, -1, 1, 0, 0};

  while (1) {
    if (stat(LOGPATH, &st) == -1) {
      perror("stat");
      break;
    }

    if (st.st_size < last_size) {
      printf("文件被修改导致大小变小!");
      // 重新打开文件
      close(fd);
      fd = open(LOGPATH, O_RDONLY);
      if (fd == -1) {
        perror("open");
        break;
      }
    } else if (st.st_size > last_size) {
      lseek(fd, last_size, SEEK_SET);
      // buffer 最后一个字节装'\0' 的不能读
      // read 返回读取的字节数字
      while ((bytes_read = read(fd, buffer, sizeof(buffer) - 1)) > 0) {
        // kmp 算法
        int i = 0, j = 0;
        while (i < bytes_read && j < 16) {
          if (j == -1 || buffer[i] == PATTERN[j]) {
            i++; j++;
          } else {
            j = next[j];
          }
          if (j == 16) {
            pid_t pid = fork();
            if (pid == 0) {
              char *args[] = {"feh", "--bg-scale", WALLPAPERPATH, NULL};
              execvp("feh", args);
              perror("feh");
              exit(1);
            }
          }
        }
        // DEBUG
        // 读完之后填入 '\0' ，然后打印的时候遇到 '\0' 就结束
        // buffer[bytes_read] = '\0';
        // printf("%s", buffer);
        // fflush(stdout);
      }
      if (bytes_read == -1) {
        perror("read");
        break;
      }
      last_size = st.st_size;
    }
  }
}
