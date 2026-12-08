# Distributed Matrix Multiplication Using MPI in C
## Roll No. - 220710007057 (CSE 2023-27)

## Objective
Implement matrix multiplication in parallel using MPI (Message Passing Interface). Rows of matrix A are distributed among processes, matrix B is broadcast to every process, and partial results are gathered by the root process.

## Requirements
- C compiler
- MPI implementation such as MPICH or Open MPI

## Compile
```bash
mpicc matrix_multiplication.c -o matrix
```

## Run (4 processes)
Linux/macOS:
```bash
mpirun -np 4 ./matrix
```

Windows (depending on MPI installation):
```powershell
mpiexec -n 4 matrix.exe
```

The program uses fixed 4 x 4 matrices and therefore requires a process count that divides 4 (for example, 1, 2, or 4).

## Sample output
```text
Matrix A:
1 2 3 4
2 3 4 5
3 4 5 6
4 5 6 7

Matrix B:
1 2 2 2
2 1 2 2
2 2 1 2
2 2 2 1

Resultant Matrix C = A x B:
21 17 17 15
27 22 22 20
33 27 27 25
39 32 32 30
```

## MPI functions used
- `MPI_Init`: initializes the MPI environment.
- `MPI_Comm_rank`: obtains the current process rank.
- `MPI_Comm_size`: obtains the number of processes.
- `MPI_Scatter`: distributes rows of matrix A.
- `MPI_Bcast`: broadcasts matrix B to all processes.
- `MPI_Gather`: gathers the partial result rows into matrix C.
- `MPI_Finalize`: shuts down the MPI environment.

## How it works
1. Process 0 initializes matrices A and B.
2. `MPI_Scatter` distributes an equal number of rows of A to each process.
3. `MPI_Bcast` sends the complete matrix B to every process.
4. Each process computes its assigned rows of C.
5. `MPI_Gather` collects the partial result rows at process 0.
6. Process 0 prints the final matrix.

## Limitation
This educational version uses a fixed 4 x 4 matrix and equal row distribution. The number of processes must divide 4.
