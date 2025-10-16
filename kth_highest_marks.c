#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STUDENTS 5000

// Swap function
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// ------------------ Quickselect -------------------
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low;
    for(int j = low; j < high; j++) {
        if(arr[j] >= pivot) {  // for k-th highest
            swap(&arr[i], &arr[j]);
            i++;
        }
    }
    swap(&arr[i], &arr[high]);
    return i;
}

int quickselect(int arr[], int low, int high, int k) {
    if(low <= high) {
        int pi = partition(arr, low, high);
        if(pi == k-1)
            return arr[pi];
        else if(pi > k-1)
            return quickselect(arr, low, pi-1, k);
        else
            return quickselect(arr, pi+1, high, k);
    }
    return -1; // invalid
}

// ------------------ Min-Heap for Top-k -----------------
void heapify(int heap[], int n, int i) {
    int smallest = i;
    int left = 2*i + 1;
    int right = 2*i + 2;

    if(left < n && heap[left] < heap[smallest])
        smallest = left;
    if(right < n && heap[right] < heap[smallest])
        smallest = right;

    if(smallest != i) {
        swap(&heap[i], &heap[smallest]);
        heapify(heap, n, smallest);
    }
}

void buildHeap(int heap[], int n) {
    for(int i = n/2 -1; i >=0; i--)
        heapify(heap, n, i);
}

int findKthHeap(int arr[], int n, int k) {
    int heap = (int)malloc(k * sizeof(int));
    for(int i = 0; i < k; i++)
        heap[i] = arr[i];

    buildHeap(heap, k);

    for(int i = k; i < n; i++) {
        if(arr[i] > heap[0]) {
            heap[0] = arr[i];
            heapify(heap, k, 0);
        }
    }
    int kth = heap[0];
    free(heap);
    return kth;
}

// ------------------ Sorting Method -------------------
int cmpdesc(const void *a, const void *b) {
    return ((int)b - (int)a);
}

// ------------------ Main -------------------
int main() {
    int marks[MAX_STUDENTS];
    int n = MAX_STUDENTS, k;

    srand(time(NULL));

    // Randomly generate marks 0-100
    for(int i=0; i<n; i++)
        marks[i] = rand() % 101;

    printf("Enter value of k (1-%d): ", n);
    scanf("%d", &k);

    if(k < 1 || k > n) {
        printf("Invalid k!\n");
        return 0;
    }

    // Copy array for different methods
    int arr1[MAX_STUDENTS], arr2[MAX_STUDENTS];
    for(int i=0; i<n; i++) {
        arr1[i] = marks[i];
        arr2[i] = marks[i];
    }

    // Quickselect
    clock_t t1 = clock();
    int kth1 = quickselect(arr1, 0, n-1, k);
    clock_t t2 = clock();

    // Heap
    clock_t t3 = clock();
    int kth2 = findKthHeap(arr2, n, k);
    clock_t t4 = clock();

    // Full sort
    clock_t t5 = clock();
    qsort(marks, n, sizeof(int), cmpdesc);
    int kth3 = marks[k-1];
    clock_t t6 = clock();

    printf("\nTop-%d highest marks:\n", k);
    for(int i=0; i<k; i++)
        printf("%d ", marks[i]);
    printf("\n");

    printf("\nK-th highest marks (Quickselect): %d, Time: %.5f s\n", kth1, (double)(t2-t1)/CLOCKS_PER_SEC);
    printf("K-th highest marks (Heap): %d, Time: %.5f s\n", kth2, (double)(t4-t3)/CLOCKS_PER_SEC);
    printf("K-th highest marks (Sort): %d, Time: %.5f s\n", kth3, (double)(t6-t5)/CLOCKS_PER_SEC);

    return 0;
}
