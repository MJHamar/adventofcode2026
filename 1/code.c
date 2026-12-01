#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const int MAX = 1000;

int main(int argc, char *argv[])
{
  FILE* fd = fopen(argv[1], "r");

  char line[16];
  int lno = 0;
  int cnt[1000] = {0};
  while (fgets(line, sizeof line, fd) != NULL) {
    size_t len = strlen(line);
    int num = atoi(line);

    cnt[num]++;

    lno++;
  }
  int top[4][2] = {{0,0},{0,0},{0,0},{0,0}};
  int bot[4][2] = {{MAX,MAX},{MAX,MAX},{MAX,MAX},{MAX,MAX}};

  int flag1, flag2 = 0;
  int entry = 3;
  for (int i=0;i< 1000; i++) {
    top[3][0] = cnt[i]; top[3][1] = i;
    bot[3][0] = cnt[i]; bot[3][1] = i;
    flag1 |= ((int) (top[0][0] < cnt[i]) << 2);
    flag1 |= ((int) (top[1][0] < cnt[i]) << 1);
    flag1 |= (int) (top[2][0] < cnt[i]);

    // largest: mid -> bot; top -> mid; cnt -> top
    // second: mid -> bot; cnt -> mid
    // third: cnt -> bot
    entry = 0*(flag1==7) + 1*(flag1==3) + 2*(flag1==1) + 3*(flag1 == 0);
    for (int j = 2; j>entry;j--) {
      top[j][0] = top[j-1][0]; top[j][1] = top[j-1][1];
    }
    top[entry][0] = top[3][0]; top[entry][1] = top[3][1];
    flag1 = 0;
    // second half: min search
    if (cnt[i] == 0) {
      continue;
    }
    flag2 |= ((int) (bot[0][0] > cnt[i]) << 2);
    flag2 |= ((int) (bot[1][0] > cnt[i]) << 1);
    flag2 |= (int) (bot[2][0] > cnt[i]);

    // smallest: mid -> bot; bot -> mid; cnt -> bot
    // second: mid -> bot; cnt -> mid
    // third: cnt -> bot
    entry = 0*(flag2==7) + 1*(flag2==3) + 2*(flag2==1) + 3*(flag2 == 0);
    for (int j = 2; j>entry;j--) {
      bot[j][0] = bot[j-1][0]; bot[j][1] = bot[j-1][1];
    }
    bot[entry][0] = bot[3][0]; bot[entry][1] = bot[3][1];
    flag2 = 0;
  }
  printf("%d\n", top[0][1]*top[1][1]*top[2][1]);
  printf("%d\n", bot[0][1]*bot[1][1]*bot[2][1]);


  return 0;
}
