#include <stdio.h>
#include <string.h>


int heapify(int arr[], int n, int i, int c){ //arr is the array, n is the size of the array, i is index of root

	// first need to heapify list such that our tree fullfills maxheap condition
	int largest = i; // index of largest element suppose its root
	int left = 2 * i + 1;
	int right = 2 * i + 2; // children of the root (largest in this case)
	// IMPORTANT: we start at left child 2i + 1 because root has index 0 NOT 1

	if (left < n && arr[largest] < arr[left])
	{
		printf("Root %d smaller than left child %d, we swap them\n\n", arr[largest], arr[left]);
		largest = left; // if left child bigger than root set largest element to child index
	}

	if (right < n && arr[largest] < arr[right])
	{
		printf("Root %d smaller than right child %d, we swap them\n\n", arr[largest], arr[right]);
		largest = right; // if right child bigger than root set largest element to child index
	}

	// now swap largest with root if they differ
	if (largest != i)
	{
		c++;
		int tmp = arr[i];
		arr[i] = arr[largest];
		arr[largest] = tmp;

		c = heapify(arr, n, largest, c);
	}

	// now do so recursively for the rest of the tree

	return c;
	

}

int heapsort(int arr[], int n, int c){
	
	// now heapify entire heap
	for (int i = n / 2 - 1; i >= 0; i--)
	{
		// iterate over n/2-1 because we have n/2-1 roots with children
		c = heapify(arr, n, i, c);
	}

	for (int i = 0; i < n; i++)
	{	// now heapify entire heap
	for (int i = n / 2 - 1; i >= 0; i--)
	{
		// iterate over n/2-1 because we have n/2-1 roots with children
		c = heapify(arr, n, i, c);
	}


		printf("%d, ", arr[i]);
	}
	printf("\n");

	// get element from last heap index, then move upward
	for (int i = n - 1; i > 0; i--)
	{
		int temp = arr[0];
		arr[0] = arr[i];
		arr[i] =temp;

		heapify(arr, i, 0, c);
	}

	return c;

}

int main() {
	int arr[] = {6,5,3,1,8,7,2};
	//int arr[] = {5,6,8,7,9,12,11,20,21,13,15,16,14,17,19};
	//int arr[] = {7,21,17,13,15,12,1,3,12,11,4,5};
	if (sizeof(arr) == 0){
		printf("EMPTY ARRAY!\n");
		return -1;
	}
	int n = sizeof(arr) / sizeof(arr[0]);
	
	// print old list
	printf("------Old list-------\n");
	for (int i = 0; i < n; i++){
		printf("%d, ", arr[i]);
	}
	printf("\n");

	//print heapified list
	printf("------Heapified List------\n");
	
	
		// now heapify entire heap
	for (int i = n / 2 - 1; i >= 0; i--)
	{
		// iterate over n/2-1 because we have n/2-1 roots with children
		 heapify(arr, n, i, 0);
	}


	
	
	for (int i = 0; i < n; i++){
		printf("%d, ", arr[i]);
	}
	printf("\n");
	printf("------End of Heap Process------\n");



	printf("------Start of Sorting Process------\n");
	//sort the actual list
	int res = heapsort(arr, n, 0);
	
	printf("Heapify count: %d\n", res);

	// now output the sorted list using heapsort function
	printf("\nThe sorted list is:\n");
	for(int i = 0; i < n; i++)
	{
		printf("%d, ", arr[i]);
	}
	printf("\n");

	return 1;
}
