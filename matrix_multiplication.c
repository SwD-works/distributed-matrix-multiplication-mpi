#include <stdio.h>
#include <mpi.h>

#define N 4

int main(int argc, char *argv[])
{
    int rank, size;
    int A[N][N], B[N][N], C[N][N];
    int local_A[N][N];
    int local_C[N][N];

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (N % size != 0) {
        if (rank == 0)
            printf("Number of processes must divide %d.\n", N);
        MPI_Finalize();
        return 0;
    }

    int rows = N / size;

    if (rank == 0) {
        printf("Matrix A:\n");
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                A[i][j] = i + j + 1;
                printf("%d ", A[i][j]);
            }
            printf("\n");
        }

        printf("\nMatrix B:\n");
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                B[i][j] = (i == j) ? 1 : 2;
                printf("%d ", B[i][j]);
            }
            printf("\n");
        }
    }

    MPI_Scatter(A, rows * N, MPI_INT,
                local_A, rows * N, MPI_INT,
                0, MPI_COMM_WORLD);

    MPI_Bcast(B, N * N, MPI_INT, 0, MPI_COMM_WORLD);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < N; j++) {
            local_C[i][j] = 0;
            for (int k = 0; k < N; k++)
                local_C[i][j] += local_A[i][k] * B[k][j];
        }
    }

    MPI_Gather(local_C, rows * N, MPI_INT,
               C, rows * N, MPI_INT,
               0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("\nResultant Matrix C = A x B:\n");
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++)
                printf("%d ", C[i][j]);
            printf("\n");
        }
    }

    MPI_Finalize();
    return 0;
}
