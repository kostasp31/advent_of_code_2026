#include <stdio.h>
#include <stdlib.h>

#define POSSIBLE_IDS 1000

// Solution logic: 
// Every ID is 3 digit. Keep 2 parallel lists of all the possible IDs, one contains the ids (same as indexes)
// the other contains frequency per id.
// sort the 2 lists based on the frequency descending this time
// so the 3 first -NON ZERO- elements of the Possible IDs list are the elements we are looking for.

void swap(int* a, int* b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

// sort arrays 1 and 2 using array1 (descending)
void sort_arrays(int* arr1, int* arr2, int length) {
  for (int i=0; i<length-1; i++) {
    int swapped = 0;
    for (int j=0; j<length - i - 1; j++) {
      if (arr1[j] > arr1[j+1]) {
        swap(&arr1[j], &arr1[j+1]);
        swap(&arr2[j], &arr2[j+1]);
        swapped = 1;
      }
    }

    if (!swapped) break;
  }

  return;
}

int main() {
  FILE* fp = fopen("input.txt", "r");

  int *possible_numbers = calloc(POSSIBLE_IDS, sizeof(int)); // numbers 0 - 999, containing all possible 3 digit IDs
  int *repeats_per_number = calloc(POSSIBLE_IDS, sizeof(int)); // numbers 0 - 999, containing all possible 3 digit IDs
  for (int i=0; i<POSSIBLE_IDS; i++) {
    possible_numbers[i] = i;
    repeats_per_number[i] = 0;
  }
  
  size_t len = 0;
  char* line = NULL;
  while (getline(&line, &len, fp) != -1) {
    int number = atoi(line);
    repeats_per_number[number]++;
  }
  
  sort_arrays(repeats_per_number, possible_numbers, POSSIBLE_IDS);
  
  // for (int i=0; i<POSSIBLE_IDS; i++) {
  //   printf("%d, %d\n", possible_numbers[i], repeats_per_number[i]);
  // }
    
  // find first 3 non-zero numbers (those with 0 in repeats array are missing IDs)
  int n1 = 0, n2 = 0, n3 = 0;
  for (int i=0; i<POSSIBLE_IDS; i++) {
    if (repeats_per_number[i] > 0) {
      if (n1 == 0) n1 = possible_numbers[i];
      else if (n2 == 0) n2 = possible_numbers[i];
      else {
        n3 = possible_numbers[i];
        break;
      }
    }
  }
  int product = n1*n2*n3;

  printf("3 elements with lowest frequency: %d, %d, %d. Product: %d\n", n1, n2, n3, product);
    
  free(line);
  free(repeats_per_number);
  free(possible_numbers);
  fclose(fp);
  return 0;
}