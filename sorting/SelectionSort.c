#include <stdio.h>
#include <string.h>

void swap(int* x, int* y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

// Selection sort function
void selectionSort(int a[], int length) {
    // Traverse the entire array (excluding the last element)
    // Count comparisons
    int count = 0;
    for (int i = 0; i < length - 1; ++i) {
        int jMin = i; // Assume the current position as the minimum

        // Search for the smallest element in the unsorted portion
        for (int j = i + 1; j < length; ++j) {
            if (a[j] < a[jMin]) {
                // Found a smaller element
                jMin = j; // Update index of the minimum element
		count++;
            }
        }

        // Swap only if a smaller element was found
        if (jMin != i) {
            swap(&a[i], &a[jMin]);
	    count++;
        }
    }

    printf("Count of Comparisons: %d\n", count);
}

int main(void)
{
	int arr[] = {5,4,3,2,1};
	int n = sizeof(arr)/sizeof(arr[0]);

	selectionSort(arr, n);

	for(int i = 0; i < n; i++)
	{
		printf("%d, ", arr[i]);
	}
	printf("\n");
	

	return 1;
}
