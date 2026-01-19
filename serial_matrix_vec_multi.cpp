#include <cstdio>
#include <vector>
#include <cstdlib>
#include <fstream>
#include <mpi.h>
// 为了控制变量，这里采取MPI_Wtime()来计时
// To control variables, MPI_Wtime() is used here for timing



void Gen_Matrix(std::vector< std::vector<int> > &A, int n){
    for (int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            A[i][j] = rand() % 5;
        }
    }
}

void Gen_Vector(std::vector<int> &x, int n) {
    for (int i = 0; i < n; i++) {
        x[i] = rand() % 5;
    }
}

void print_Vector_to_file(std::vector<int> &y, int n) {
    std::ofstream outFile("serial_output.txt");

    if (!outFile.is_open()) {
        std::cout << "fail to open the file" << std::endl;
        return;
    }

    for (int i = 0; i < n; i++) {
        outFile << y[i] << std::endl;
    }

    outFile.close();
    printf("output to serial_output.txt successfully\n");
}

int main(int argc, char* argv[]) {
    double start, end;
    int n = strtol(argv[1], NULL, 10);
    MPI_Init(NULL, NULL);
    start = MPI_Wtime();
    std::vector< std::vector<int> > A(n, std::vector<int>(n));
    std::vector<int> x(n);
    std::vector<int> y(n);
    Gen_Matrix(A, n);
    Gen_Vector(x, n);
    int i, j;
    for (i = 0; i < n; i++) {
        y[i] = 0.0;
        for (j = 0; j < n; j++) {
            y[i] += A[i][j] * x[j];
        }
    }
    
    end = MPI_Wtime();
    printf("serial matrix_vecotr multi:\ncost time: \t%lf\n", end - start);
    print_Vector_to_file(y, n);
    MPI_Finalize();
    return 0;
}

// mpicxx ./serial_matrix_vec_multi.cpp -o ./serial_matrix_vec_multi
// mpiexec -n 1 serial_matrix_vec_multi <the scale of matrix>
// eg. mpiexec -n 1 serial_matrix_vec_multi 10000