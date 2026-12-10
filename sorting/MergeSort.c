#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> // For timecapture

void merge(int arr[], int left, int middle, int right)
{
	// This function splits an array, then merges it back together in a sorted order
	// For this, we work with given array arr, its left, middle and right element
	
	// First, create two arrays, a left and right one
	// For this, we need to know the length of left and right array
	
	int Ln = middle - left + 1;
	int Rn = right - middle;

	int larr[Ln];
	int rarr[Rn];
	
	// Now, write elements from main array into the subarrays
	
	// Left array
	
	for(int i = 0; i < Ln; i++){
		larr[i] = arr[left + i];
	}

	// Right array
	
	for (int i = 0; i < Rn; i++){
		rarr[i] = arr[middle  + i + 1];
	}

	// Now, merge arrays back to main one, but this time sorted
	
	int count = left;
	int i = 0;
	int j = 0; 
	// ^^^ These variables are declared outside as they are needed in multiple different loops
	
	while (i < Ln && j < Rn){
		if (larr[i] <= rarr[j]){
			arr[count] = larr[i];
			i++;
		} else {
			arr[count] = rarr[j];
			j++;
		}
		count++;
	}

	// Sometimes, every element in left array is smaller than right array (as an example)
	// In that case, we need to manually add the rest of elements to the list like this:
	
	while (i < Ln){
		arr[count] = larr[i];
		i++; count++;
	}

	while (j < Rn){
		arr[count] = rarr[j];
		j++; count++;
	}

	return;
}


void mergeSort(int arr[], int left, int right)
{
	// Here we are recursively sorting the list using merge function above
	
	if (left < right) {
		int middle = left + (right - left) / 2;

		// Sort left and right part
	
		mergeSort(arr, left, middle);
		mergeSort(arr, middle + 1, right);

		merge(arr, left, middle, right);

	}
	return;
}
