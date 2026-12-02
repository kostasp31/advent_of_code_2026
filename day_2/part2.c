#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Solution logic: read the input and create a mapping from colors to numbers (each has index 0-5)
// iterate all colors in order and count how many of each color there are
// we know we start from r so to acheive max dist, first consume all the r, then v then b etc (defined by greatest_dist_order)
// overwrite the original string with the relocated colors
// calculate distance using the same algorithm as part1

// colors, each mapped to an index
enum stops {
  r=0, o=1, y=2, g=3, b=4, v=5
};
typedef enum stops STOP;

// to achieive the max distance, first consome all the r (6.dist) -> v -> b -> g -> ... 
const STOP greatest_dist_order[] = {r, v, b, g, y, o};

int position_diff(STOP s1, STOP s2) {
  int diff = 0;
  if (s1 >= s2) diff = ((5 - s1) + s2 + 1);
  else diff = s2 - s1;

  return diff;
}

STOP char_to_color(char c) {
  STOP ret_val;

  switch (c) {
    case 'r':
      ret_val = r;
      break;
    case 'o':
      ret_val = o;
      break;
    case 'y':
      ret_val = y;
      break;
    case 'g':
      ret_val = g;
      break;
    case 'b':
      ret_val = b;
      break;
    case 'v':
      ret_val = v;
      break;
    default:
      break;
  }

  return ret_val;
}

char color_to_char(STOP s) {
  STOP ret_val;

  switch (s) {
    case r:
      ret_val = 'r';
      break;
    case o:
      ret_val = 'o';
      break;
    case y:
      ret_val = 'y';
      break;
    case g:
      ret_val = 'g';
      break;
    case b:
      ret_val = 'b';
      break;
    case v:
      ret_val = 'v';
      break;
    default:
      break;
  }

  return ret_val;
}


int main() {
  STOP initial_position = r;

  FILE* fp = fopen("input.txt", "r");

  int counts[] = {0, 0, 0, 0, 0, 0};  // count for each of the colors (index = color)

  char* path = NULL;
  size_t len = 0;
  getline(&path, &len, fp);
  path[strlen(path) - 1] = '\0';  // no newline art the end
  for (int i=0; i<strlen(path); i++) { // counts for each color
    counts[char_to_color(path[i])]++;
  }

  int path_index = 0;
  for (int c=0; c<6; c++) {
    for (int r=0; r<counts[greatest_dist_order[c]]; r++) {
      path[path_index] = color_to_char(greatest_dist_order[c]);
      path_index++;
    }
  }

  // printf("Color: %s\n", path);

  int total_dist = 0;

  STOP prev = initial_position;
  for (int i=0; i<strlen(path); i++) {
    STOP current;

    char c = path[i];
    current = char_to_color(c);

    int dist = position_diff(prev, current);
    // printf("%c, distance: %d\n", c, dist);

    total_dist += dist;
    prev = current;
  }

  printf("Distance travelled: %d\n", total_dist);

  free(path);
  fclose(fp);
  return 0;
}
