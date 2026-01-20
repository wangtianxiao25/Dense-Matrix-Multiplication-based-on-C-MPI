#include <cstdio>
#include <vector>
#include <cstdlib>
#include <fstream>
#include <mpi.h>



// 扁平化的矩阵生成
// Flattened matrix generation
void Gen_Matrix(std::vector<int> &A, int n){
    for (int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            A[i * n + j] = rand() % 5;
        }
    }
}

void Gen_Vector(std::vector<int> &x, int n) {
    for (int i = 0; i < n; i++) {
        x[i] = rand() % 5;
    }
}

void print_Vector_to_file(std::vector<int> &y, int n) {
    char filename[50];
    sprintf(filename, "mpi_D%d_output.txt", n);
    std::ofstream outFile(filename);

    if (!outFile.is_open()) {
        printf("fail to open the file\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        outFile << y[i] << std::endl;
    }
    outFile.close();
    printf("output to %s successfully\n", filename);
}

int main(int argc, char* argv[]) {
    double start, end;
    int n = strtol(argv[1], NULL, 10);
    int rank, size;
    
    MPI_Init(NULL, NULL);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    std::vector<int> x(n);
    std::vector<int> A;
    std::vector<int> y;
    int local_n = n / size;
    std::vector<int> local_A(local_n * n);
    std::vector<int> local_y(local_n, 0);
    start = MPI_Wtime();
    
    if (rank == 0)
        if (n % size != 0) {
            printf("can not divide the matrix\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
            // 终止所有进程
            // terminate all processes
        }

    
    if (rank == 0) {
        
        y.resize(n);
        A.resize(n * n);
        
        Gen_Vector(x, n);
        Gen_Matrix(A, n);

    }

    MPI_Scatter(
        rank == 0 ? A.data() : NULL, local_n * n, MPI_INT, local_A.data(), local_n * n, MPI_INT, 0, MPI_COMM_WORLD
    );
    
    MPI_Bcast(
        x.data(), n, MPI_INT, 0, MPI_COMM_WORLD
    );
    
    for (int i = 0; i < local_n; i++) {
        int sum = 0;
        for (int j = 0; j < n; j++) {
            sum += local_A[i*n + j] * x[j];
        }
        local_y[i] = sum;
    }
    
    MPI_Gather(
        local_y.data(),  
        local_n,         
        MPI_INT,
        rank == 0 ? y.data() : NULL,        
        local_n,         
        MPI_INT,
        0, MPI_COMM_WORLD
    );

    end = MPI_Wtime();

    if (rank == 0) {
        printf("mpi matrix_vecotr multi:\ncost time: \t%lf\n", end - start);
        print_Vector_to_file(y, n);
    }
        
    
    
    MPI_Finalize();
    return 0;
}

// mpicxx ./mpi_matrix_vec_multi.cpp -o ./mpi_matrix_vec_multi
// mpiexec -n 2 ./mpi_matrix_vec_multi <the scale of matrix>
// eg.mpiexec -n 2 ./mpi_matrix_vec_multi 10000