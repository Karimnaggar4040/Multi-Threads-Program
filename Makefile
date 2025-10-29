# do a make all runner
all: merge matrix_multiplication
run: merge matrix_multiplication

merge: Merge_sort.o
	@@gcc Merge_sort.o -o merge
	@@./merge

Merge_sort.o: Merge_sort.c
	@@gcc -c Merge_sort.c

matrix_multiplication: Matrix_Multiplication.o
	@@gcc Matrix_Multiplication.o -o matrix_multiplication
	@@./matrix_multiplication

Matrix_Multiplication.o: Matrix_Multiplication.c
	@@gcc -c Matrix_Multiplication.c

clean:
	@@rm -rf *.o merge matrix_multiplication