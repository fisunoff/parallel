#include <iostream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <map>
#include <omp.h>
#include "mpi.h"
#include <locale>
#include <Windows.h>

using namespace std;



int task15(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    int size_k;
    MPI_Comm_size(MPI_COMM_WORLD, &size_k);
    cout << "I am " << rank << " process from " << size_k << " processes" << endl;
    MPI_Finalize();
    return 0;
}

void task16(int argc, char* argv[]) {
	MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (rank == 0) {
        printf("%d processes.\n", size);
    }
    else if (rank % 2 == 0) {
        printf("I am %d process: SECOND!\n", rank);
    }
    else {
        printf("I am %d process: FIRST!\n", rank);
    }
    MPI_Finalize();
}

void task17(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    int buf;
    if (rank == 0) {
        buf = 45;
        MPI_Send(&buf, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
    }
    else if (rank == 1) {
        MPI_Recv(&buf, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("receive message '%d'\n", buf);
    }
    MPI_Finalize();
}

void task18(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    int size;
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    const int message = rank;
    int nextRank = rank + 1;
    if (nextRank >= size) {
        nextRank = 0;
    }
    MPI_Send(&message, 1, MPI_INT, nextRank, 0, MPI_COMM_WORLD);
    int prevRank = rank - 1;
    if (prevRank < 0) {
        prevRank = size - 1;
    }
    int receivedMessage;
    MPI_Recv(&receivedMessage, 1, MPI_INT, prevRank, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    cout << "[" << rank << "]: received message: " << receivedMessage << "\n";
    MPI_Finalize();
}

void task19(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int buf = rank;
    if (rank == 0) {
        for (int src = 1; src < size; src++) {
            MPI_Recv(&buf, 1, MPI_INT, src, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            printf("receive message '%d'\n", buf);
        }
    }
    else {
        MPI_Send(&buf, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
    }
    MPI_Finalize();
}

void task20(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    int buf = 45;
    MPI_Request request;
    if (rank == 0) {
        MPI_Isend(&buf, 1, MPI_INT, 1, 0, MPI_COMM_WORLD, &request);
    }
    else if (rank == 1) {
        MPI_Irecv(&buf, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, &request);
        MPI_Wait(&request, MPI_STATUS_IGNORE);
        printf("receive message '%d'\n", buf);
    }
    MPI_Finalize();
}

void task21(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int buf = rank;
    int next = (rank + 1) % size;
    int prev = (rank - 1 + size) % size;
    MPI_Request send_request, recv_request;
    MPI_Isend(&buf, 1, MPI_INT, next, 0, MPI_COMM_WORLD, &send_request);
    MPI_Irecv(&buf, 1, MPI_INT, prev, 0, MPI_COMM_WORLD, &recv_request);
    MPI_Wait(&send_request, MPI_STATUS_IGNORE);
    MPI_Wait(&recv_request, MPI_STATUS_IGNORE);
    printf("[%d]: receive message '%d'\n", rank, buf);
    MPI_Finalize();
}

void task22(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    MPI_Request request;
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    for (int i = 0; i < size; i++) {
        if (i == rank) { continue; }
        int message = rank;
        MPI_Isend(&message, 1, MPI_INT, i, 0, MPI_COMM_WORLD, &request);
        int receivedMessage;
        MPI_Irecv(&receivedMessage, 1, MPI_INT, i, 0, MPI_COMM_WORLD, &request);
        MPI_Wait(&request, MPI_STATUS_IGNORE);
        cout << "[" << rank << "]: received message '" << receivedMessage << "' from " << i << "\n";
    }
    MPI_Finalize();
}

void task23(int argc, char* argv[]) {
    int rank, size;
    const int MAX_LEN = 100;
    char buf[MAX_LEN] = { 0 };
    int n = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        cout << "Number: ";
        cin >> n;
        cout << "String: ";
        cin >> buf;
    }

    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(buf, n, MPI_CHAR, 0, MPI_COMM_WORLD);

    // Создаем массив для всех букв алфавита
    int local_counts[26] = { 0 };

    for (int i = 0; i < n; i++) {
        char current_char = buf[i];
        if (current_char >= 'a' && current_char <= 'z') {
            if ((current_char - 'a') % size == rank) {
                local_counts[current_char - 'a']++;
            }
        }
    }

    if (rank == 0) {
        int global_counts[26] = { 0 };

        // Суммируем результаты от всех процессов
        for (int i = 0; i < 26; i++) {
            global_counts[i] = local_counts[i];
        }

        for (int proc = 1; proc < size; proc++) {
            int proc_counts[26];
            MPI_Recv(proc_counts, 26, MPI_INT, proc, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            for (int i = 0; i < 26; i++) {
                global_counts[i] += proc_counts[i];
            }
        }

        // Выводим результаты
        cout << "Results:" << endl;
        for (int i = 0; i < 26; i++) {
            if (global_counts[i] > 0) {
                cout << char('a' + i) << " = " << global_counts[i] << endl;
            }
        }
    }
    else {
        MPI_Send(local_counts, 26, MPI_INT, 0, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize();
}

void task24(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int N;
    if (rank == 0) {
        cout << "accuracy of calculations: ";
        scanf_s("%d", &N);
    }
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);
    double sum = 0.0;
    double step = 1.0 / N;
    for (int i = rank; i < N; i += size) {
        double x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x);
    }
    double pi;
    MPI_Reduce(&sum, &pi, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    if (rank == 0) {
        pi *= step;
        printf("pi = %.8f\n", pi);
    }
    MPI_Finalize();
}

void task25(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int n;

    if (rank == 0) {
        cout << "matrix size: ";
        cin >> n;
    }

    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Вычисляем количество строк на процесс
    int rows_per_proc = n / size;
    int remainder = n % size;

    // Определяем количество строк для каждого процесса
    int* sendcounts = new int[size];
    int* displs = new int[size];
    int offset = 0;

    for (int i = 0; i < size; i++) {
        sendcounts[i] = (i < remainder) ? (rows_per_proc + 1) * n : rows_per_proc * n;
        displs[i] = offset * n;
        offset += (i < remainder) ? (rows_per_proc + 1) : rows_per_proc;
    }

    // Количество строк для текущего процесса
    int local_rows = (rank < remainder) ? (rows_per_proc + 1) : rows_per_proc;

    double* A = NULL, * B = NULL, * C = NULL;
    double* local_A = new double[local_rows * n];
    double* local_C = new double[local_rows * n];
    double* B_all = new double[n * n];

    if (rank == 0) {
        A = new double[n * n];
        B = new double[n * n];
        C = new double[n * n];

        cout << "matrix A: " << endl;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cin >> A[i * n + j];
            }
        }

        cout << "matrix B: " << endl;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cin >> B[i * n + j];
            }
        }

        memcpy(B_all, B, n * n * sizeof(double));
    }

    // Распределяем строки матрицы A
    MPI_Scatterv(A, sendcounts, displs, MPI_DOUBLE,
        local_A, local_rows * n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    // Рассылаем матрицу B всем процессам
    MPI_Bcast(B_all, n * n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    // Умножение матриц
    for (int i = 0; i < local_rows; i++) {
        for (int j = 0; j < n; j++) {
            local_C[i * n + j] = 0.0;
            for (int k = 0; k < n; k++) {
                local_C[i * n + j] += local_A[i * n + k] * B_all[k * n + j];
            }
        }
    }

    // Собираем результаты
    MPI_Gatherv(local_C, local_rows * n, MPI_DOUBLE,
        C, sendcounts, displs, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        cout << "\nmatrix C:" << endl;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cout << C[i * n + j] << " ";
            }
            cout << endl;
        }

        delete[] A;
        delete[] B;
        delete[] C;
    }

    delete[] local_A;
    delete[] local_C;
    delete[] B_all;
    delete[] sendcounts;
    delete[] displs;

    MPI_Finalize();
}

void task26(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int world_rank, world_size;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    int color = (world_rank % 2 == 0) ? 0 : MPI_UNDEFINED;
    MPI_Comm new_comm;
    MPI_Comm_split(MPI_COMM_WORLD, color, world_rank, &new_comm);
    char message[12] = "no"; 
    if (world_rank == 0) {
        cout << "Enter message: ";
        cin >> message;
    }
    if (new_comm != MPI_COMM_NULL) {
        MPI_Bcast(message, 12, MPI_CHAR, 0, new_comm);
    }
    int new_rank = -1, new_size = -1;
    if (new_comm != MPI_COMM_NULL) {
        MPI_Comm_rank(new_comm, &new_rank);
        MPI_Comm_size(new_comm, &new_size);
    }
    if (new_comm != MPI_COMM_NULL) {
        cout << "MPI_COMM_WORLD: " << world_rank << " from " << world_size
             << ". New comm: " << new_rank << " from " << new_size
             << ". Message = " << message << endl;
    }
    else {
        cout << "MPI_COMM_WORLD: " << world_rank << " from " << world_size
             << ". New comm: no from no. Message = no" << endl;
    }
    if (new_comm != MPI_COMM_NULL) {
        MPI_Comm_free(&new_comm);
    }
    MPI_Finalize();
}

void task31(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int rank_mpi, size_mpi;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank_mpi);
    MPI_Comm_size(MPI_COMM_WORLD, &size_mpi);
    int n;
    if (rank_mpi == 0) {
        cout << "Enter the number of threads: ";
        cin >> n;
    }
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    omp_set_num_threads(n);
#pragma omp parallel
    {
        int rank_omp = omp_get_thread_num();
        int size_omp = omp_get_num_threads();
        printf("I am %d thread from %d process. Number of hybrid threads = %d.\n",
            rank_omp, rank_mpi, size_omp * size_mpi);
    }
    MPI_Finalize();
}

void task32(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int rank_mpi, size_mpi;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank_mpi);
    MPI_Comm_size(MPI_COMM_WORLD, &size_mpi);
    int N;
    if (rank_mpi == 0) {
        cout << "Enter the precision (N): ";
        cin >> N;
    }
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);
    double step = 1.0 / N;
    double sum = 0.0;
#pragma omp parallel for reduction(+:sum)
    for (int i = rank_mpi; i < N; i += size_mpi) {
        double x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x);
    }
    double local_pi = sum * step;
    double pi;
    MPI_Reduce(&local_pi, &pi, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    if (rank_mpi == 0) {
        cout << fixed << setprecision(8) << "pi: " << pi << endl;
    }
    MPI_Finalize();
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, ".UTF8");

    task32(argc, argv);

}