#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
  FILE* fd = fopen(argv[1], "r");

  char* line[16];
  int lno = 0;
  int cnt[1000] = {0};
  while (fgets(line, sizeof line, fd) != NULL) {
    size_t len = strlen(line);
    int num = atoi(line);

    cnt[num]++;

    lno++;
  }
  int top[3][2] = {{0,0},{0,0},{0,0}};

  int carry[3][2] = {0};
  int flag = 0;
  for (int i=0;i< 1000; i++) {
    int one = (int) (top[0][0] < cnt[i]);
    flag |= (one << 2);
    int two = (int) (top[1][0] < cnt[i]);
    flag |= (two << 1);
    int thr = (int) (top[2][0] < cnt[i]);
    flag |= thr;

    // largest: mid -> bot; top -> mid; cnt -> top
    // second: mid -> bot; cnt -> mid
    // third: cnt -> bot
    if (flag == 7) {
      top[2][0] = top[1][0]; top[2][1] = top[1][1];
      top[1][0] = top[0][0]; top[1][1] = top[0][1];
      top[0][0] = cnt[i]; top[0][1] = i;
    } else if (flag == 3) {
      top[2][0] = top[1][0]; top[2][1] = top[1][1];
      top[1][0] = cnt[i]; top[1][1] = i;
    } else if (flag == 1) {
      top[2][0] = cnt[i]; top[2][1] = i;
    }
    flag = 0;
  }
  printf("%d\n", top[0][1]*top[1][1]*top[2][1]);


  return 0;
}
