#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX 10000

// Struct for thread arguments
typedef struct {
    int left;
    int right;
    int *arr;
} ThreadArgs;

// Merge function (same as your original)
void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    i = 0;
    j = 0;
    k = left;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];

    free(L);
    free(R);
}

void *threaded_merge_sort(void *arg) {
    // constant for the fn
    ThreadArgs *args = (ThreadArgs *)arg; // Cast the type from void* to ThreadArgs*
    int right = args->right;
    int left = args->left;
    int *arr = args->arr;
    if (left >= right)
        return NULL;

    int mid = (left + right) / 2;
    // printf("Inside the threaded merge function");

    pthread_t left_thread;
    ThreadArgs left_thread_args;
    left_thread_args.arr = arr;
    left_thread_args.left = left;
    left_thread_args.right = mid;

    pthread_t right_thread;
    ThreadArgs right_thread_args;
    right_thread_args.arr = arr;
    right_thread_args.left = mid + 1;
    right_thread_args.right = right;

    pthread_create(&left_thread, NULL, threaded_merge_sort, &left_thread_args);
    // pthread_t left2_thread = pthread_self();
    // printf("Current thread ID: %lu\n", (unsigned long)left2_thread);
    pthread_create(&right_thread, NULL, threaded_merge_sort, &right_thread_args);
    // pthread_t right2_thread = pthread_self();
    // printf("Current thread ID: %lu\n", (unsigned long)right2_thread);
    pthread_join(left_thread, NULL);
    pthread_join(right_thread, NULL);
    merge(arr, left, mid, right);

    // // debugging


    // you have to Implement the full function to be using the merge function
    // and to call it in the main

    // for (int i = 0; i < 10; i++) {
    //     printf("%d ", arr[i]);
    //     }
    // printf("\nThread's routine finished");
}

int main() {
    FILE *file = fopen("input", "r");
    if (!file) {
        printf("Error opening file.\n");
        return 1;
    }

    int n;
    fscanf(file, "%d", &n);
    int arr[MAX];
    for (int i = 0; i < n; i++) {
        fscanf(file, "%d", &arr[i]);
    }
    fclose(file);

    // Make the required changes inorder to be able to call the Thread fn
    /*You code*/
    pthread_t thisThread = pthread_self();
    // printf("Main thread ID: %lu\n", (unsigned long)thisThread);

    ThreadArgs thread_args;
    thread_args.arr = arr;
    thread_args.left = 0;
    thread_args.right = n - 1;
    pthread_t first_thread;
    pthread_create(&first_thread, NULL, threaded_merge_sort, &thread_args);
    pthread_join(first_thread, NULL);

    // calling merge sort trial

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

/* Notes on Threads Functions

// Create a pthread_t variable to store
// thread ID
pthread_t thread1;

// Creating a new thread.
pthread_create(&thread1, NULL, foo, NULL);

// Wait for thread to finish
pthread_join(thread1, NULL);


// Explicity terminate thread
// terminates the thread that passes by the function
pthread_exit(NULL);


sleep(5);
//Requesting to cancel the thread after 5 seconds.
pthread_cancel(thread);

// Get current thread ID
pthread_t thisThread = pthread_self();


used to compare two thread IDs to check if they refer to the same thread. It returns
a non-zero value if both thread IDs refer to the same thread otherwise returns zero.
pthread_equal(t1, t2);

*/