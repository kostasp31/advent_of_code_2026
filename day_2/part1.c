#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Solution logic: read the create a mapping from colors to numbers (each has index 0-5)
// iterate all colors (starting from red) in the order they came and for each one calculate the distance travelled 
// to reach there from the previous one.
// If the next colors is before, calculate distance to the end of colors (5), and from 0 to new color
// If the next color is after the current, just get the difference. 

// colors, each mapped to an index
enum stops {
  r=0, o=1, y=2, g=3, b=4, v=5
};
typedef enum stops STOP;

int position_diff(STOP s1, STOP s2) {
  int diff = 0;
  if (s1 >= s2) diff = ((5 - s1) + s2 + 1);
  else diff = s2 - s1;

  return diff;
}

int main() {
  STOP initial_position = r;

  FILE* fp = fopen("input.txt", "r");

  char* path = NULL;
  size_t len = 0;
  getline(&path, &len, fp);
  path[strlen(path) - 1] = '\0';  // no newline art the end

  int total_dist = 0;

  STOP prev = initial_position;
  for (int i=0; i<strlen(path); i++) {
    STOP current;

    char c = path[i];
    switch (c) {
      case 'r':
        current = r;
        break;
      case 'o':
        current = o;
        break;
      case 'y':
        current = y;
        break;
      case 'g':
        current = g;
        break;
      case 'b':
        current = b;
        break;
      case 'v':
        current = v;
        break;
      default:
        break;
    }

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
