#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  FILE* file = fopen("input.txt", "r");
  
  size_t size;
  int count = 0;
  char** grid = malloc(1000*4);

  while (!feof(file)) {
    char* line = fgetln(file, &size);
    grid[count] = malloc(size);
    strncpy(grid[count], line, size);
    grid[count][size] = 0;
    count++;
  }


  int width = size+1;
  int height = count;

  int squares = 0;

  for (int x = 0; x < width; x++) {
    for (int y = 0; y < height; y++) {
      if (grid[y][x] == '#') {
        // iterate possible square widths
        for (int i = 1; i+x < width && i+y<height; i++) {
          // check all 3 spots
          if (grid[y+i][x] == '#' && grid[y+i][x+i] == '#' && grid[y][x+i] == '#') {
            squares++;
          }
        }
      }
    }
  }

  fprintf(stdout, "Part 1: %d\n", squares);
  
  int free_squares = 0;

  for (int x = 0; x < width; x++) {
    for (int y = 0; y < height; y++) {
      if (grid[y][x] == '#') {
        // iterate possible square next corner
        for (int i = 1; i+x < width; i++) {
          for (int j = 0; j+i+y < height && x+i < width && x-j >= 0; j++) { //j <= i && j+y<height && y+j+i<height && x-j>=0
            if (i==0 && j==0) continue;
            // check all 3 spots
            if (grid[y+j][x+i] == '#' && grid[y+j+i][x+i-j] == '#' && grid[y+i][x-j] == '#') {
              free_squares++;
            }
          }
        }
      }
    }
  }

  fprintf(stdout, "Part 2: %d\n", free_squares);

  fclose(file);
}