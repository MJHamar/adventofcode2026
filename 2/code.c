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
  return -1;
}

int* distances()
{
  int *d = malloc(plen() * plen() * sizeof (int));
  int x = 0;
  int y = 0;
  for (int i = 0; i > -6; i--) {
    y = 0;
    for (int j = 0; j < 6; j++) {
      int val = (6+i+j)%6;
      if (val == 0) {val = 6;}
      d[x*6+y] = val;
      y++;
    }
    x++;
  }

  return d;
}

char* read_file(char* path){
  FILE* fd = fopen(path, "r");

  char* buffer = malloc(1000 * sizeof *buffer);
  fgets(buffer, 1000* sizeof buffer, fd);
  if (buffer[strlen(buffer)-1] == '\n') {buffer[strlen(buffer)-1]='\0';}
  return buffer;
}

int compute_distance(char* path, int* distances, int start)
{
  int ptr = start;
  int step = 0;
  int next_id;
  for (int i = 0; i < strlen(path); i++){
    next_id = idof(path[i]);
    step += distances[6*ptr+next_id];
    printf("c: %c; x: %d, y: %d -> d: %d\n", path[i], ptr, next_id, distances[6*ptr+next_id]);
    ptr = next_id;
  }
  return step;
}

int max_possible(char* path, int* dist, int start) {
  // count the characters into buckets
  // always choose the bucket that is furthest away from the current char
  int bucket[6] = {0};
  for (int i = 0; i < strlen(path); i++) {
    bucket[idof(path[i])]++;
  }
  // roygbv
  char* optimal_order = "rvbgyo";
  int last = start;
  int crnt, sum = 0;
  for (int i = 0; i < 6; i++) {
    crnt = idof(optimal_order[i]);
    printf("crnt: %d (%c) bucket: %d\n", crnt, optimal_order[i], bucket[crnt]);
    if (bucket[crnt] == 0) {continue;} // no occurrence, skip.
    // first step + n-1*6
    sum += dist[last*6+crnt] + (bucket[crnt]-1)*6;
    last = crnt; // update the pointer
  }
  return sum;
}

int main(int argc, char *argv[])
{
  char* path = read_file(argv[1]);
  printf("%s\n", path);
  int start = idof('r');
  int* dm = distances();
  int p1 = compute_distance(path, dm, start);
  int p2 = max_possible(path, dm, start);
  printf("%d\n", p1);
  printf("%d\n", p2);
  free(dm);
  free(path);
  return EXIT_SUCCESS;
}
