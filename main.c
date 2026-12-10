#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h> // strcmp / strcasecmp

#include "sorting/CountingSort.h"
#include "sorting/HeapSort.h"
#include "sorting/InsertionSort.h"
#include "sorting/MergeSort.h"
#include "sorting/SelectionSort.h"



int minE(int arr[], int n){
	int m = arr[0];
	for(int i = 1; i < n; i++){
		if (arr[i] < m){ m = arr[i];}
	}
	return m;
}

int maxE(int arr[], int n){
	int m = arr[0];
	for(int i = 1; i < n; i++){
		if (arr[i] > m){ m = arr[i];}
	}
	return m;
}



int main(int argc, char* argv[])
{
  if (argc != 4){
    printf("Usage: %s -<SortingMethod> <inputfile> <outputfile>\n", argv[0]);
    return -1;
  }

  char* method = argv[1];
  char* filename = argv[2]; // Actual file with unsorted array
  char* sortname = argv[3]; // Creates a file with the sorted array in it
  

  // Read array from a text file we generated with python, to simulate a big array

  FILE* arrfile;

  arrfile = fopen(filename, "r");
  if (arrfile == NULL) { printf("File could not be opened"); return -1; }

  // Parse file with fscanf
  // allocate memory for int array, but with a dynammic approach:

  int cap = 1000;
  size_t cnt = 0;

  int* sortedarr = malloc(cap * sizeof(int));
  if (sortedarr == NULL){ printf("Memory allocation failed!"); return -1; }

  while (1){
    // dynamically manage memory for efficiency
    // fixed potential memory overflow by first checking, then assigning
    if (cnt >= cap){
      int newCap = cap * 2;

      int* tempSortedarr = realloc(sortedarr, newCap * sizeof(int));

      if (tempSortedarr == NULL){
        printf("Memory reallocation failed!\n");
        free(sortedarr);
        fclose(arrfile);
        return -1;
      }

      sortedarr = tempSortedarr;
      cap = newCap;
    }

    if (fscanf(arrfile, "%d,", &sortedarr[cnt]) != 1){
      break;
    }

    cnt++;
  }

  fclose(arrfile);


  // We introduce a time counter to count the runtime of our progams
  // with the purpose of comparing different method runtimes
  // IMPORTANT: Since we only want to see how long the actual sorting process takes, everything else is done outside of the time capturing function
  
  struct timespec start, end;

  // Capture starttime
  clock_gettime(CLOCK_MONOTONIC, &start);
  // Run the entire program

	size_t n = cnt;
  int min = minE(sortedarr, n);
  int max = maxE(sortedarr, n);
  
  if (strcasecmp(method, "-countingsort") == 0){
    counting(sortedarr, n, max);
  }
  else {
    if (strcasecmp(method, "-heapsort") == 0){
      heapinit(sortedarr, n);
    }
    else {
      if(strcasecmp(method, "-insertionsort") == 0){
        insertionSort(sortedarr, n);
      }
      else{
        if(strcasecmp(method, "-mergesort") == 0){
          mergeSort(sortedarr, 0, n - 1);
        }
        else{
          if(strcasecmp(method, "-selectionsort") == 0){
            selectionSort(sortedarr, n);
          }
        }
      }
    }
  }

  //Capture endtime
  clock_gettime(CLOCK_MONOTONIC, &end);

  // Compute time difference between start and end
  long seconds = end.tv_sec - start.tv_sec;
  long nanoseconds = end.tv_nsec - start.tv_nsec;
  // Correct nanosecond negative difference
  if (start.tv_nsec > end.tv_nsec){
    seconds--;
    nanoseconds += 1000000000;
  }
  // Convert to milliseconds
  long total = (seconds * 1000) + (nanoseconds / 1000000);

  // Now, write sorted array to a file (to verify everything sorted correctly)
  FILE* sortarr = fopen(sortname, "w");
  for(int i = 0; i < n; i++){
    fprintf(sortarr, "%d,", sortedarr[i]);
  }
  fclose(sortarr);

  // Debug messages
  printf("Mergesort Runtime: %ld ms\n", total);
  int minel = sortedarr[0];
  int maxel = sortedarr[n-1];
  int diff = maxel - minel;
  printf("Textfile had %d elements, with minimum element %d and maximum element %d. This results in a difference of %d\n", n, minel, maxel, diff);

  // Cleanuo
  // free(tempSortedarr);
  free(sortedarr);
  // tempSortedarr = NULL;
  sortedarr = NULL;

	return 1;
}
