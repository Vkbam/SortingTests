//stolen from wikipedia

#include <stdio.h>
#include <string.h>

void insertionSort(int a[], int n) {
    // We treat a[0..i-1] as the sorted part, and a[i..end] as unsorted.
    // Count comparisons
    int count = 0;

    for (int i = 1; i < n; i++) {
        int key = a[i];  // The value we want to insert into the sorted prefix.
        int j = i - 1;

        // Shift larger elements one position to the right
        // until we find where 'key' belongs.
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
	    count++;
        }

        // Place 'key' into the gap created by shifting.
        a[j + 1] = key;
    }

    printf("Comparison Count: %d\n", count);
}

int main(void)
{
	int arr[] = {5,4,3,2,1};
	int n = sizeof(arr)/sizeof(arr[0]);

	insertionSort(arr, n);

	for(int i = 0; i < n; i++)
	{
		printf("%d, ", arr[i]);
	}
	printf("\n");
	

	return 1;
}
