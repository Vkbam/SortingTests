// Implementation of Counting Sort in C
#include <stdio.h>
#include <string.h>
#include <math.h>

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

int counting(int arr[], int n, int max)
{
	// declare counting array of size max(arr[]) + 1
	
	int carr[max + 1];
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
	// For example: {0,1,2,0,1} becomes {0,1,3,3,4} (Like a PDF function)
	
	for (int i = 1; i <= max; i++){
		carr[i] += carr[i - 1];
	}

	// Now, create another array res[] of size n
	
	int res[n];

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

	return 1;

}

int main(int argc, char *argv[]){

	// We assume that the first passed argument is an integer array
	int arr[] = {1,2,6,5,4,6,6,6,3,6,7};
	int n = sizeof(arr)/sizeof(arr[0]); //length of the array
	// We define second and third argument as the min and max element of the array
	int min = minE(arr, n);
	int max = maxE(arr, n);

	if ((max - min) > (n * log2(n))){
		printf("Array range of %d is longer than n log n %d.\n", (max - min), (n * log2(n)));
	}

	counting(arr, n, max);

	// print new array
	printf("New array:\n");
	for (int i = 0; i < n; i++){
		printf("%d, ", arr[i]);
	}
	printf("\n");
	return 1;

}


