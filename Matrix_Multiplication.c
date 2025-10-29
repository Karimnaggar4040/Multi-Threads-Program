#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

// Structure to hold matrix data
typedef struct {
    int rows;
    int cols;
    int **data;
} Matrix;

typedef struct {
    // the row and col to know where the thread will perform the operation to calculate the element
    int row;
    int col;
    Matrix *mat1;
    Matrix *mat2;
    Matrix *result;
} ThreadArgs;

// Function to allocate matrix
Matrix *createMatrix(int rows, int cols) {
    // allocate size for the struct on the heap
    Matrix *mat_ptr = malloc(sizeof(Matrix));
    mat_ptr->rows = rows;
    mat_ptr->cols = cols;
    // memory for row pointers
    mat_ptr->data = malloc(mat_ptr->rows * sizeof(int *));

    // allocate members memory
    for (int i = 0; i < mat_ptr->rows; i++) {
        mat_ptr->data[i] = malloc(mat_ptr->cols * sizeof(int));
    }
    return mat_ptr;
}

// Function to free matrix
void freeMatrix(Matrix *mat) {
    for (int i = 0; i < mat->rows; i++) {
        free(mat->data[i]);
    }
}

// Function to read matrices from file
int readMatrices(Matrix **mat1, Matrix **mat2) {
    // open file and read from it
    // printf("Inside read matrices");
    FILE *file = fopen("inputMatrix", "r");
    if (!file) {
        printf("Error opening file.\n");
        return 1;
    }

    int rows, cols;
    int num;
    fscanf(file, "%d", &rows);
    // printf("%d\n", rows);
    fscanf(file, "%d", &cols);
    // printf("%d\n", cols);

    // allocate memory for mat1
    *mat1 = createMatrix(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            fscanf(file, "%d", &(*mat1)->data[i][j]);
        }
    }

    // // print matrix for debugging
    // for (int i = 0; i < rows; i++) {
    //     printf("\n");
    //     for (int j = 0; j < cols; j++) {
    //         printf("%d", (*mat1)->data[i][j]);
    //     }
    // }

    // same for 2nd matrix
    fscanf(file, "%d", &rows);
    fscanf(file, "%d", &cols);
    *mat2 = createMatrix(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            fscanf(file, "%d", &(*mat2)->data[i][j]);
        }
    }
    fclose(file);
}

// Function to print matrix
void printMatrix(Matrix *mat) {
    for (int i = 0; i < mat->rows; i++) {
        for (int j = 0; j < mat->cols; j++) {
            printf("%d", mat->data[i][j]);
            if (j < mat->cols - 1)
                printf(" ");
        }
        printf("\n");
    }
}

void *thread_mul_element(void *arg) {
    ThreadArgs *args = (ThreadArgs *)arg; // Cast the type from void* to ThreadArgs*
    // To only compute the elements of these coordinates
    int row = args->row;
    int col = args->col;
    // initialize the result
    args->result->data[row][col] = 0;

    for (int i = 0; i < args->mat1->cols; i++) {
        args->result->data[row][col] += args->mat1->data[row][i] * args->mat2->data[i][col];
    }
}

// Method 1: One thread per element
void multiplyMatricesPerElement(Matrix *mat1, Matrix *mat2, Matrix **result) {
    // num of Threads to create = mat1->rows * mat2->cols
    int num_of_threads = mat1->rows * mat2->cols;
    int rows = mat1->rows;
    int cols = mat2->cols;

    // Allocate the result matrix
    *result = createMatrix(rows, cols);

    pthread_t threads[rows][cols];
    ThreadArgs thread_args[rows][cols];
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            // set the thread's arguments
            thread_args[i][j].row = i;
            thread_args[i][j].col = j;
            thread_args[i][j].mat1 = mat1;
            thread_args[i][j].mat2 = mat2;
            thread_args[i][j].result = *result;

            pthread_create(&threads[i][j], NULL, thread_mul_element, &thread_args[i][j]);
        }
    }

    // Wait for the threads to finish before returning
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            pthread_join(threads[i][j], NULL);
        }
    }
}

void *thread_mul_row(void *arg) {
    ThreadArgs *args = (ThreadArgs *)arg; // Cast the type from void* to ThreadArgs*
    // Only compute this row
    int row = args->row;

    // Number of Columns in the result matrix to itterate through
    int cols = args->mat2->cols;

    // initialize the result's row to 0
    for (int i = 0; i < cols; i++) {
        args->result->data[row][i] = 0;
    }

    // Compute the row
    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < args->mat1->cols; j++) {
            args->result->data[row][i] += args->mat1->data[row][j] * args->mat2->data[j][i];
        }
    }
}

// Method 2: One thread per row
void multiplyMatricesPerRow(Matrix *mat1, Matrix *mat2, Matrix **result) {
    int num_of_threads = mat1->rows;
    int rows = mat1->rows;
    int cols = mat2->cols;

    // Allocate the result matrix
    *result = createMatrix(rows, cols);

    pthread_t threads[num_of_threads];
    ThreadArgs thread_args[num_of_threads];
    for (int i = 0; i < num_of_threads; i++) {
        // set the thread's arguments
        thread_args[i].row = i;
        thread_args[i].mat1 = mat1;
        thread_args[i].mat2 = mat2;
        thread_args[i].result = *result;

        pthread_create(&threads[i], NULL, thread_mul_row, &thread_args[i]);
    }

    // Wait for the threads to finish before returning
    for (int i = 0; i < num_of_threads; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {

    Matrix *mat1, *mat2, *result1, *result2;
    // printf("first line of main");
    // Read matrices from file
    if (readMatrices(&mat1, &mat2) != 0) {
        fprintf(stderr, "Error reading matrices\n");
        return 1;
    }

    // To calculate the time
    struct timeval start, end;

    // Method 1: Per element
    gettimeofday(&start, NULL); // start timing from here
    multiplyMatricesPerElement(mat1, mat2, &result1);
    gettimeofday(&end, NULL); // end timing here
    printMatrix(result1);

    // calculate elapsed time for method 1:
    long seconds = (end.tv_sec - start.tv_sec);
    long microseconds = (end.tv_usec - start.tv_usec);
    double elapsed_time_sec = (double)seconds + microseconds * 1e-6; // 1e-6 converts microseconds to seconds
    printf("END1 %.6f seconds\n", elapsed_time_sec);

    // Method 2: Per row
    gettimeofday(&start, NULL); // start timing from here
    multiplyMatricesPerRow(mat1, mat2, &result2);
    gettimeofday(&end, NULL); // end timing here
    printMatrix(result2);

    // calculate elapsed time for method 1:
    seconds = (end.tv_sec - start.tv_sec);
    microseconds = (end.tv_usec - start.tv_usec);
    elapsed_time_sec = (double)seconds + microseconds * 1e-6; // 1e-6 converts microseconds to seconds
    printf("END2 %.6f seconds\n", elapsed_time_sec);

    // Cleanup
    freeMatrix(mat1);
    freeMatrix(mat2);
    freeMatrix(result1);
    freeMatrix(result2);

    return 0;
}
