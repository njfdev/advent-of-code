#include <stdint.h>
#include <stdio.h>
#include <string.h>


int main() {
  FILE* file = fopen("input.txt", "r");

  size_t len;
  char* instrs = fgetln(file, &len);

  uint64_t count[6] = {0};
  char* waypoints = "roygbv";

  char* cur = waypoints;
  int dist = 0;
  for (int i = 0; i < len; i++) {
    char* next = strchr(waypoints, instrs[i]);
    count[next-waypoints]++;

    int increment = (uint64_t)(next-cur);
    if (increment < 1) {
      increment += 6;
    }

    dist += increment;

    cur = next;
  }

  fprintf(stdout, "Part 1: %d\n", dist);

  int rearr_sum = count[0]*6;
  int last_index = 6;
  for (int i = 5; i > 0; i--) {
    if (count[i] == 0) {
      continue;
    }
    rearr_sum += (6-last_index+i) + (count[i]-1)*6;

    last_index = i;
  }

  fprintf(stdout, "Part 2: %d\n", rearr_sum);

  fclose(file);
}