#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define POW(x) (x)*(x)
#define E 10e-6

// Solution logic: read the file twice, one for the dimensions, rewind, and the second pass
// to allocate memory for the character table, and fill it up (Could surely jusy do it as i read it but nahh)
// Then, a brute force algorith for which i am not really proud is applied:
// for each tree, find a second, for each pair find a third, for each triplet find a fourth.
// Check if its a rectangle by comparing side lengths and diagonakl lengths, with some early returns so as it does not take an eternity

int is_equal(double d1, double d2) {
  if (d2 >= d1 ? (d2-d1 < E) : (d1-d2 < E)) return 1;
  return 0;
}

double distance(int x1, int y1, int x2, int y2) {
  return sqrt(POW(x2 - x1) + POW(y2 - y1));
}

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

  int rectangles = 0;

  const double sqrt_2 = sqrt(2);
  for (int a=0; a<x; a++) {
    for (int b=0; b<y; b++) {
      // for each tree
      char current = map[a][b];
      if (current != '#') continue;

      // printf("CELL 1: %d, %d\n", a, b);

      // each other tree next of that
      int next_x_in_row = a;
      for (int c=next_x_in_row; c<x; c++) {
        for (int d=(c == next_x_in_row) ? b+1 : 0; d<y-1; d++) {
          if (map[c][d] != '#') continue;

          double square_side_len = distance(a, b, c, d);
          double diagonal_len = sqrt_2*square_side_len;
          // printf("\tCELL 2: %d, %d\n", c, d);
          
          // each other tree for the above pair
          int next_x_in_row1 = c;
          for (int e=next_x_in_row1; e<x; e++) {
            for (int f=(e == next_x_in_row1) ? d+1 : 0; f<y-1; f++) {
              if (map[e][f] != '#') continue;
              
              // early return: current 2 points, no same distance from point 1 (a,b), or diagonals are not the same
              if (!is_equal(square_side_len, distance(a, b, e, f)) || !is_equal(diagonal_len, distance(c, d, e, f))) continue;
              // printf("\t\tCELL 3: %d, %d\n", e, f);

              // last loop i swear T-T (this is a disgrace)
              int next_x_in_row2 = e;
              for (int g=next_x_in_row2; g<x; g++) {
                for (int h=(g == next_x_in_row2) ? f+1 : 0; h<y-1; h++) {
                  if (map[g][h] != '#') continue;
                  
                  // printf("\t\t\tCELL 4: %d, %d\n", g, h);

                  if (
                    is_equal(distance(g, h, c, d), distance(g, h, e, f)) &&
                    is_equal(diagonal_len, distance(a, b, g, h))
                  ) {
                    // printf("RECTANGLE (%d, %d) - (%d, %d) - (%d, %d) - (%d, %d)\n\t%f, %f, (diagonal: %f), %f\n\n", a, b, c, d, e, f, g, h, distance(a, b, c, d), distance(a, b, e, f), distance(a, b, c, d)*sqrt(2), distance(a, b, g, h));
                    rectangles++;
                  }

                }

              }


            }

          }

        }

      }
    }
  }

  printf("Rectangles in map: %d\n", rectangles); // 1594, in 20sec -> 16.5sec -> i give up

  for (int i=0; i<x; i++)
    free(map[i]);
  free(map);
  free(line);
  fclose(fp);
  return 0;
}
