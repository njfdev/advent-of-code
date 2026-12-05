#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef enum {
  Append,
  Multiply,
  Divide,
  Replace,
  Octal,
  Delete
} mode_t;

typedef struct {
  mode_t mode;
  int to;
  int from;
} button_t;

int calc_value(button_t button, int cur) {
  if (button.mode == Append) {
    return cur*10 + button.to;
  }
  if (button.mode == Multiply) {
    return cur*button.to;
  }
  if (button.mode == Divide) {
    return cur/button.to;
  }
  if (button.mode == Replace) {
    if (cur == 0) {
      if (cur == button.from) {
        return button.to;
      }
    } 

    int new = 0;
    int i = 0;
    int prog = cur;
    while (prog != 0) {
      int num = prog%10;
      if (num == button.from) {
        num = button.to;
      }
      new += num * (powl(10,i));
      prog /= 10;
      i++;
    }
    return new;
  }
  if (button.mode == Octal) {
    int new = 0;
    int i = 0;
    int prog = cur;
    while (prog != 0) {
      new += (prog%8) * (powl(10, i));
      prog /= 8;
      i++;
    }
    return new;
  }
  return cur/10;
}

void part2_rec(uint8_t* reached, int cur, button_t* buttons, int btn_count) {
  // try everything
  for (int i = 0; i < btn_count; i++) {
    int next = calc_value(buttons[i], cur);
    if (next > 9999) continue;
    if (reached[next] != 1) {
      reached[next] = 1;
      part2_rec(reached, next, buttons, btn_count);
    }
  }
}

int main() {
  FILE* file = fopen("input.txt", "r");

  size_t len;
  char* buttons_str = fgetln(file, &len);

  button_t buttons[100] = {0};
  char* token = strtok(buttons_str, " ");
  int btn_count = 0;
  while (token != 0) {
    button_t button = {};
    // parse
    if (token[1] == 'b') {
      buttons[btn_count] = (button_t) {
        .mode = Delete
      };
    } else if (token[1] == 'o') {
      buttons[btn_count] = (button_t) {
        .mode = Octal
      };
    } else if (token[2] == '-') {
      buttons[btn_count] = (button_t) {
        .mode = Replace,
        .to = token[4]-'0',
        .from = token[1]-'0'
      };
    } else if (token[1] == '/') {
      buttons[btn_count] = (button_t) {
        .mode = Divide,
        .to = token[2]-'0'
      };
    } else if (token[1] == '*') {
      buttons[btn_count] = (button_t) {
        .mode = Multiply,
        .to = token[2]-'0'
      };
    } else {
      buttons[btn_count] = (button_t) {
        .mode = Append,
        .to = token[1]-'0'
      };
    }
    btn_count++;
    token = strtok(0, " ");
  }

  uint8_t reached[1000] = {0};
  for (int i = 0; i < btn_count; i++) {
    int first = calc_value(buttons[i], 0);
    reached[first] = 1;
    for (int j = 0; j < btn_count; j++) {
      int second = calc_value(buttons[j], first);
      reached[second] = 1;
      for (int k = 0; k < btn_count; k++) {
        int third = calc_value(buttons[k], second);
        reached[third] = 1;
      }
    }
  }

  int sum = 0;
  for (int i = 0; i < 1000; i++) {
    if (reached[i] == 1) {
      sum += i;
    }
  }

  fprintf(stdout, "Part 1: %d\n", sum);

  uint8_t reached_2[10000] = {0};

  part2_rec(reached_2, 0, buttons, btn_count);
  int sum2 = 0;
  for (int i = 0; i < 10000; i++) {
    if (reached_2[i] == 1) {
      sum2 += i;
    }
  }

  fprintf(stdout, "Part 2: %d\n", sum2);

  fclose(file);
}