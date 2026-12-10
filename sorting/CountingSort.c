// Implementation of Counting Sort in C
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>


int counting(int* arr, int n, int max)
{
	// declare counting array of size max(arr[]) + 1

  int* carr = malloc((max + 1) * sizeof(int));
	for (int i = 0; i <= max; i++){
		carr[i] = 0;
	}
	// ^^^ Declare a counting array with lenght of the max element + 1
	// For optimization purposes, we compute max and min one time in main
	
	// Now, go through arr and map each element to the index of carr
	// For example, arr = {1,2,2,4} -> carr = {0,0,0,0,0}
	// after mapping: carr = {0,1,2,0,1} ( count of elements)
	
	for (int i = 0; i < n; i++){
		carr[arr[i]]++;
	}

	// Now, cumulatively compute the sum of every previous element inside carr:
	// For example: {0,1,2,0,1} becomes {0,1,3,3,4} (Like a CDF function)
	
	for (int i = 1; i <= max; i++){
		carr[i] += carr[i - 1];
	}

	// Now, create another array res[] of size n
  // Normal int res[n] does not work because stack is only 8 MB big, fails for large n
  // Therefore, manage this with heap:
	
	int* res = malloc(n * sizeof(int));

	// Traverse arr from right to left, inserting the elements into indices given by carr:
	
	for (int i = (n- 1); i >= 0; i--){
		int insertElement = arr[i];
		int insertIndex = carr[insertElement];
		res[insertIndex - 1] = insertElement;
		carr[insertElement]--;
	}

	for(int i = 0; i < n; i++){
		arr[i] = res[i];
	}

  free(carr);
  free(res);
  carr = NULL;
  res = NULL;

	return 1;

}

/* int init(int* arr, int n){
	// We define second and third argument as the min and max element of the array
	int min = minE(arr, n);
	int max = maxE(arr, n);

	if ((max - min) > (n * log2(n))){
		printf("Array range of %d is longer than n log n %d.\n", (max - min), (n * log2(n)));
	}

	counting(arr, n, max);

	return 1;

}
*/

