# Parallel Computing Paradigms: A Performance Study
## University of Central Punjab, Lahore
## 🚀 Project Overview

This project explores and compares the performance of different parallel computing paradigms across various computational modules. The goal is to demonstrate how serial, Pthreads, OpenMP, and MPI implementations can tackle common computing tasks, highlighting their respective strengths and weaknesses in terms of execution time.

## ✨ Features

*   **Module 1: Recommendation Engine**
    *   Serial implementation
    *   Pthreads implementation
    *   OpenMP implementation
    *   MPI version for distributed recommendations
*   **Module 2: Search Engine**
    *   Serial implementation
    *   Pthreads implementation
    *   OpenMP implementation
*   **Module 3: General Purpose Task**
    *   Serial implementation
    *   Pthreads implementation
    *   OpenMP implementation
*   **MPI Client-Server Auction System:** A demonstration of distributed computing using MPI for a multi-client auction.

## 🛠️ Technologies Used

*   **C++:** For Serial, Pthreads, and OpenMP implementations.
*   **Pthreads:** POSIX Threads for shared-memory parallelism.
*   **OpenMP:** Open Multi-Processing for compiler-directive based shared-memory parallelism.
*   **MPI (Message Passing Interface):** For distributed-memory parallelism.
*   **Python:** Used with `mpi4py` for MPI demonstrations.
*   **`g++`:** C++ compiler.
*   **`mpiexec`:** MPI program launcher.

## 📊 Performance Insights

The following table summarizes the execution times observed for various modules and their parallel implementations. Please note that these times can vary based on system load and specific hardware.

| Module                  | Implementation | Execution Time (s) |
| :---------------------- | :------------- | :----------------- |
| **Module 1**            | Serial         | `0.00520879`       |
| (Recommendation Engine) | Pthreads       | `0.0552781`        |
|                         | OpenMP         | `0.00530147`       |
| **Module 2**            | Serial         | `0.000183083`      |
| (Search Engine)         | Pthreads       | `0.000370723`      |
|                         | OpenMP         | `0.000259317`      |
| **Module 3**            | Serial         | `0.000065669`      |
| (General Task)          | Pthreads       | `0.000367416`      |
|                         | OpenMP         | `0.00303159`       |

### Observations:

*   For **Module 1**, Serial and OpenMP show very similar performance, while Pthreads is significantly slower in this specific run. This might indicate overhead in thread creation/management for Pthreads or the nature of the task. (Note: These results can vary greatly depending on the specific code and hardware.)
*   For **Module 2**, Serial was the fastest, followed by OpenMP, and then Pthreads. This again suggests that for very small tasks, the overhead of parallelism can outweigh the benefits.
*   For **Module 3**, Serial was the fastest by a significant margin. Pthreads and OpenMP showed much higher execution times. This emphasizes that not all tasks benefit equally from parallelization, and sometimes the overhead can degrade performance.
*   The **MPI Auction** and **MPI Recommendation** modules successfully demonstrate distributed communication and computation, showcasing how tasks can be broken down and processed across multiple processes.

## 🚀 Getting Started

### Prerequisites

*   `g++` compiler
*   `mpich` (or another MPI implementation like OpenMPI)
*   `python3`
*   `mpi4py` python package

### Installation

To run this project, you'll need to compile the C++ files and ensure MPI is set up. The Colab environment already handles much of this:

```bash
# Install build essentials
!apt-get update
!apt-get install -y build-essential

# Install MPICH and mpi4py
!apt-get update
!apt-get install -y mpich
!pip install mpi4py
```

### Usage

Each module can be compiled and run independently:

```bash
# Example for Module 1 Serial
!g++ '/content/module1_serial.cpp' -o serial && ./serial

# Example for Module 1 OpenMP
!g++ '/content/module1_openmp.cpp' -o openmp -fopenmp && ./openmp

# Example for MPI Python script (requires mpiexec)
!OMPI_ALLOW_RUN_AS_ROOT=1 OMPI_ALLOW_RUN_AS_ROOT_CONFIRM=1 mpiexec --oversubscribe -n 4 python3 '/content/auction_mpi_full.py'
```

Refer to the individual `*.cpp` and `*.py` files for specific compilation flags and execution commands.

## 🤝 Contributing

Contributions are welcome! Please feel free to open issues or submit pull requests.
