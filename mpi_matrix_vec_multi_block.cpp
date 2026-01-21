#include <cstdio>
#include <vector>
#include <cstdlib>
#include <fstream>
#include <mpi.h>



// 扁平化的矩阵生成
// Flattened matrix generation
void Gen_Single_Block(std::vector<int> &A, int n, int local_n){
    for (int i = 0; i < local_n; i++) {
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
    sprintf(filename, "mpi_DB%d_output.txt", n);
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

    std::vector<int> y;
    int local_n = n / size;
    std::vector<int> local_A(local_n * n);
    std::vector<int> local_y(local_n, 0);
    start = MPI_Wtime();
    
    if (rank == 0) {
        if (n % size != 0) {
            printf("can not divide the matrix\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
            // 终止所有进程
            // terminate all processes
        }
        y.resize(n);
        Gen_Vector(x, n);
    }
        
    
    MPI_Bcast(x.data(), n, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        std::vector<int> temp_block(local_n * n);
        std::vector<MPI_Request> send_reqs(size - 1);
        int req_idx = 0;
        for (int p = 0; p < size; p++) {
            Gen_Single_Block(temp_block, n, local_n);
            if (p == 0) {
                local_A = temp_block;
            } else {
                MPI_Isend(temp_block.data(), local_n * n, MPI_INT, p, 0, MPI_COMM_WORLD, &send_reqs[req_idx++]);
            }
        }
        if (size > 1)
        MPI_Waitall(
                send_reqs.size(),
                send_reqs.data(),
                MPI_STATUSES_IGNORE
            );
    } else {
        MPI_Recv(local_A.data(), local_n * n, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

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

// mpicxx ./mpi_matrix_vec_multi_block.cpp -o ./mpi_matrix_vec_multi_block
// mpiexec -n 2 ./mpi_matrix_vec_multi_block <the scale of matrix>
// eg.mpiexec -n 2 ./mpi_matrix_vec_multi_block 10000