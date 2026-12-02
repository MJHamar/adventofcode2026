#include <stdio.h>
#include <stdlib.h>
#include <string.h>


const char* p = "roygbv";
const int plen()
{
  return strlen(p);
}

int idof(char c)
{
  for (int i=0;i<plen();i++) {
    if (p[i]==c) {return i;}
  }
}

int* distances()
{
  int *d = malloc(plen() * plen() * sizeof *d);

  return d;
}

int main(int argc, char *argv[])
{
  FILE* fd = fopen(argv[1], "r");

  char next = getc(fd);
  int* d = distances();
  while (next != EOF) {






    next = getc(fd);
  }
  free(d);
  return 0;
}
