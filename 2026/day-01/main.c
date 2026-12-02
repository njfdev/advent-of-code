
#include <_stdio.h>
#include <stdio.h>
#include <stdlib.h>

void sort(int arr[3], int nums[1000], int backward) {
  for (int i = 0; i < 3-1; i++) {
    if ((nums[arr[i+1]] < nums[arr[i]] && !backward)
        || (nums[arr[i+1]] > nums[arr[i]] && backward)) {
      int tmp = arr[i];
      arr[i] = arr[i+1];
      arr[i+1] = tmp;
    }
  }
}

int main() {
  FILE *file = fopen("./input.txt", "r");

  int nums[1000] = {0};

  while (!feof(file)) {
    unsigned long len;
    char *line = fgetln(file, &len);

    int num = atoi(line);
    nums[num]++;
  }

  int largest[3] = { 0, 1, 2 };

  for (int i = 0; i < 1000; i++) {
    sort(largest, nums, 0);

    if (nums[largest[0]] < nums[i]) {
      largest[0] = i;
      continue;
    }
  }

  int sum = largest[0]*largest[1]*largest[2];
  fprintf(stdout, "Part 1: %d\n", sum);

  for (int i = 0; i < 1000; i++) {
    sort(largest, nums, 1);

    if (nums[largest[0]] > nums[i] && nums[i] != 0) {
      largest[0] = i;
      continue;
    }
  }
  
  sum = largest[0]*largest[1]*largest[2];
  fprintf(stdout, "Part 2: %d\n", sum);

  fclose(file);
}