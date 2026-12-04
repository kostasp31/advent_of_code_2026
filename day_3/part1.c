#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Solution logic: read the file twice, one for the dimensions, rewind, and the second pass
// to allocate memory for the character table, and fill it up (Could surely jusy do it as i read it but nahh)
// Then, the main algorithm: iterate all positions, if a tree is found check for all the possible
// Rectangles this tree could be the top left corner of (size 1, 2, 3,..., n, until we hit the end of the map)
// This way, all the ractangles will be counted once (each has only one top left point)
// EDIT: bruh the edge cases fried me... (4 wrong attempts smh)

int main() {
  FILE* fp = fopen("input.txt", "r");

  int x = 0, y = 0; // table dimensions

  char* line = NULL;
  size_t n;
  while (getline(&line, &n, fp) != -1) {
    if (!y) y = strlen(line);
    line[y-1] = '\0';
    x++;
  }
  
  char** map; // 2d array of the map (tree locations)
  map = calloc(x, sizeof(char*));
  for (int i=0; i<x; i++) {
    map[i] = calloc(y, sizeof(char));
  }

  rewind(fp);
  int l = 0;
  while (getline(&line, &n, fp) != -1) {
    line[y-1] = '\0';
    for (int c=0; c<y-1; c++) {
      map[l][c] = line[c];
    }
    l++;
  }

  // for (int i=0; i<x; i++) {
  //   for (int j=0; j<y; j++) {
  //     printf("%c", map[i][j]);
  //   }
  //   printf("\n");
  // }

  int rectangles = 0;
  for (int i=0; i<x; i++) { // iterate all characters, ignore last line/column
    for (int j=0; j<y; j++) {
      char current_char = map[i][j];
      if (current_char != '#') continue;

      // all the valid square sizes: from 1 to the max length of a side that does not get outside of the map in x or y
      for (int rect_size=1; rect_size<x-i && rect_size<y-j; rect_size++) {
        if (map[i][j+rect_size] == '#' &&
            map[i+rect_size][j+rect_size] == '#' &&
            map[i+rect_size][j] == '#'    
        ) {
          // printf("SQUARE: (%d,%d) - (%d,%d) - (%d,%d) - (%d,%d). Sizes from: %d - %d\n", i, j, i+rect_size, j, i+rect_size, j+rect_size, i, j+rect_size, 1, x-i);
          rectangles++;
        }
      }
    }
  }

  printf("Rectangles in map: %d\n", rectangles);

  for (int i=0; i<x; i++)
    free(map[i]);
  free(map);
  free(line);
  fclose(fp);
  return 0;
}
