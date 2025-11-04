# Multithreaded Lab: Merge Sort & Matrix Multiplication

This C project demonstrates multithreading with `pthreads` by implementing:

1.  A recursive **multithreaded Merge Sort**.
2.  Two different multithreaded methods for **Matrix Multiplication** to compare their performance.

---

## How to Build and Run

The project includes a `Makefile`. The following commands are available:

- `make all`: Builds and runs both programs (or just `make`).
- `make merge`: Builds and runs only the Merge Sort program.
- `make matrix_multiplication`: Builds and runs only the Matrix Multiplication program.
- `make clean`: Removes all compiled executables and object files.

---

## Part 1: Multithreaded Merge Sort

This program recursively sorts a list of integers using a new thread for each sub-array.

- **Input File:** `input`
- **Format:**
  - Line 1: Number of elements `N`.
  - Line 2: `N` space-separated integers.
- **Example `input`:**
  ```
  10
  100 20 15 3 4 8 7 -1 0 33
  ```
- **Output:** The program will print the sorted array to the console.
  ```
  Sorted array:
  -1 0 3 4 7 8 15 20 33 100
  ```

---

## Part 2: Multithreaded Matrix Multiplication

This program computes a matrix product using two methods and compares their speed:

- **Method 1:** One thread per **element** of the result matrix.
- **Method 2:** One thread per **row** of the result matrix.

- **Input File:** `inputMatrix`
- **Format:**
  - Line 1: Rows `R1` and Columns `C1` of Matrix 1.
  - Next `R1` lines: Matrix 1 entries.
  - Next line: Rows `R2` and Columns `C2` of Matrix 2.
  - Next `R2` lines: Matrix 2 entries.
- **Example `inputMatrix`:**
  ```
  3 5
  1 -2 3 4 5
  1 2 -3 4 5
  -1 2 3 4 5
  5 4
  -1 2 3 4
  1 -2 3 4
  1 2 -3 4
  1 2 3 -4
  -1 -2 -3 -4
  ```
- **Output:** The program prints the result matrix and elapsed time for both methods.
  ```
  -1 10 -15 -28
  -3 10 -15 -28
  -3 18 -9 -36
  END1 0.000123 seconds
  -1 10 -15 -28
  -3 10 -15 -28
  -3 18 -9 -36
  END2 0.000045 seconds
  ```

---

## 📊 Performance Analysis

**Method 2 (thread-per-row) is consistently faster** than Method 1 (thread-per-element).

This is because the **overhead** of creating and managing threads is significant. Method 1 creates far too many threads (`R * C`), each doing a tiny amount of work. Method 2 creates fewer threads (`R`), and each thread does a more substantial amount of work, making it a much more efficient balance.
