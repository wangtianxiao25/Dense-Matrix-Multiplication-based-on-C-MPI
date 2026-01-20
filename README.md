# English Introduction

This project implements dense matrix-vector multiplication based on C language and MPI. By utilizing parallel computing techniques, it enhances the efficiency of large-scale matrix operations, making it suitable for scientific computing and engineering applications that require processing large datasets.

## Features

- Parallel matrix-vector multiplication

- Supports large-scale datasets

- Outputs results to a file

## Usage

1. Install an MPI library (such as OpenMPI or MPICH).

2. Compile the code:

   ```bash
   mpicxx ./mpi_matrix_vec_multi.cpp -o ./mpi_matrix_vec_multi
   ```
3. Run the program:

   ```bash
    mpiexec -n 2 ./mpi_matrix_vec_multi <the scale of matrix>
    ```
4. Check the output file `mpi_D*_output.txt` for results.

## File Description

- `mpi_matrix_vec_multi.cpp`: The main program implementing MPI parallel matrix-vector multiplication.

- `serial_matrix_vec_multi.cpp`: A reference program implementing serial matrix-vector multiplication.

- `mpi_matrix_vec_multi_block.cpp`: The main program implementing MPI parallel matrix-vector multiplication with block distribution.

- `README.md`: Project description file.

# 中文简介

本项目实现了基于C语言和MPI的密集矩阵与向量的乘法运算。通过并行计算技术，提高了大规模矩阵运算的效率，适用于科学计算和工程应用中的大数据处理需求。

## 功能

- 矩阵与向量的并行乘法运算

- 支持大规模数据集

- 输出结果到文件

## 使用方法

1. 安装MPI库（如OpenMPI或MPICH）。

2. 编译代码：
   ```bash
   mpicxx ./mpi_matrix_vec_multi.cpp -o ./mpi_matrix_vec_multi
   ```
3. 运行程序：
   ```bash
   mpiexec -n 2 ./mpi_matrix_vec_multi <the scale of matrix>
   ```
4. 查看输出文件`mpi_D*_output.txt`获取结果。

## 文件说明

- `mpi_matrix_vec_multi.cpp`：实现MPI并行矩阵与向量乘法的主程序。

- `serial_matrix_vec_multi.cpp`：实现串行矩阵与向量乘法的参考程序。

- `mpi_matrix_vec_multi_block.cpp`：实现MPI并行矩阵与向量乘法（块分布）的主程序。

- `README.md`：项目说明文件。