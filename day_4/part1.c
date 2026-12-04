#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Solution logic: divide the barcode in chunks, starting from size 1
// For all the chunks, compare the 1st, 2nd, 3rd, etc items
// If they are the same (all of them are the same color or a '?'), and this stands true for all chunks
// we found a solution, the cost is the chunk size, add it to the total

int main() {
  FILE* fp = fopen("./input1.txt", "r");

  char** barcodes = NULL;
  
  size_t n;
  char* line;
  int line_num = 0;

  // put all barcodes in a list of chars
  while (getline(&line, &n, fp) != -1) {
    line_num++;

    barcodes = realloc(barcodes, line_num * sizeof(char*));

    int line_len = strlen(line);
    line[line_len - 1] = '\0';
    // line_len--;
    barcodes[line_num-1] = calloc(line_len, sizeof(char));

    strcpy(barcodes[line_num-1], line);
  }

  // for (int i=0; i<line_num; i++) {
  //   char* barcode = barcodes[i];
  //   printf("%s", barcode);
  // }
  // return 0;

  int total_cost = 0;
  // main loop, calculation of cost for each barcode
  for (int i=0; i<line_num; i++) {
    char* barcode = barcodes[i];
    int barcode_length = strlen(barcode);
    // printf("%s, %d\n", barcode, barcode_length);
    
    // start from smalles possible key length (1)
    for (int chunk_size=1; chunk_size<barcode_length; chunk_size++) {
      // printf("\nSize: %d\n", chunk_size);
      int accepted = 1;
      for (int offset=0; offset<chunk_size; offset++) {

        char unique_char = 0;
        int all_same = 1;
        int total = 0;
        for (int c=0; c+offset<barcode_length; c+=chunk_size) {
          // printf("\t%c ", barcode[c+offset]);
          if (barcode[c+offset] == '?') continue;

          if (unique_char == 0)
            unique_char = barcode[c+offset];
          
          if (unique_char && barcode[c+offset] && unique_char != barcode[c+offset])
            all_same = 0;

          total++;
        }
        // printf("(SAME? %d) \n", all_same);

        accepted *= all_same;
      }

      if (accepted) {
        total_cost += chunk_size;
        break;
      }

    }
  }

  printf("Minimum total cost to print barcodes: %d\n", total_cost);  // 7242, part1 | 1605, part2

  for (int i=0; i<line_num; i++) free(barcodes[i]);
  free(barcodes);
  free(line);
  fclose(fp);
  return 0;
}
