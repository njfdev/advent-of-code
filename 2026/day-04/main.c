#include <stdio.h>
#include <stdlib.h>
#include <string.h>

uint64_t min_instrs(char* barcode, size_t len) {
  char* instrs = malloc(len);

  for (int i = 1; i < len; i++) {
    // build and check feasibility as going along
    for (int j = 0; j < i; j++) {
      instrs[j] = '?';
    }
    instrs[i] = 0;

    int is_good = 1;
    for (int j = 0; j < len; j++) {
      if (barcode[j] == '?') {
        continue;
      }

      if (barcode[j] == instrs[j%i]) {
        continue;
      }

      if (instrs[j%i] != '?') {
        is_good = 0;
        break;
      }
      instrs[j%i] = barcode[j];
    }

    if (is_good) {
      return i;
    }
  }
  

  return len;
}

int main() {
  FILE* file = fopen("input.txt", "r");

  int sum = 0;
  while (!feof(file)) {
    size_t len;
    char* next_line = fgetln(file, &len);
    char* line = malloc(len);
    strncpy(line, next_line, len);

    if (line[len-1] == '\n') {
      line[len-1] == 0;
      len--;
    }

    sum += min_instrs(line, len);
  }

  fprintf(stdout, "Part 1: %d\n", sum);

  char* big = malloc(ftell(file));

  rewind(file);

  int offset = 0;
  while (!feof(file)) {
    size_t len;
    char* next_line = fgetln(file, &len);

    strncpy(big+offset, next_line, len);

    offset += len;

    if (next_line[len-1] == '\n') {
      offset--;
    }
  }

  big[offset] = 0;

  fprintf(stdout, "Part 2: %d\n", min_instrs(big, offset));

  fclose(file);
}