#include <iostream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <omp.h>
#include <locale>
#include <Windows.h>

using namespace std;


void task2() {
    int i = 4;
    omp_set_num_threads(i);
#pragma omp parallel
    {
#pragma omp critical
        {
            cout << "Hello World!" << endl;
        }
    }
    cout << "------------------------" << endl << endl;
}

void task3() {
    int k;
    cout << "Введите количество нитей: ";
    cin >> k;
    omp_set_num_threads(k);
#pragma omp parallel
    {
        int tid = omp_get_thread_num();
        if (tid % 2 == 0)
            cout << "I am " << tid << " thread from " << k << " threads!\n";
    }
}

void task4() {
    int k = 0;
    cout << "Введите количество нитей: ";
    cin >> k;
    int rank;
#pragma omp parallel private (rank) num_threads(k)
    //#pragma omp parallel num_threads(k)
    {
        rank = omp_get_thread_num();
        Sleep(100);
        printf("I am %d thread.\n", rank);
    }
}

void task5() {
    int n = 0;
    int sum = 0;
    int k = 2;
    while (n <= 1) {
        cout << "Введите количество чисел N (>1): ";
        cin >> n;
        if (cin.fail()) {
            cin.clear();
            cout << "Вы ввели не число!" << endl;
        }
    }
#pragma omp parallel num_threads(k) reduction(+:sum)
    {
        int thread_id = omp_get_thread_num();
        int partial_sum = 0;
        if (thread_id == 0) {
            for (int i = 1; i <= n / 2; i++) {
                partial_sum += i;
            }
        }
        else {

            for (int i = n / 2 + 1; i <= n; i++) {
                partial_sum += i;
            }
        }
        printf("[%d]: Sum = %d\n", thread_id, partial_sum);
        sum += partial_sum;
    }
    printf("Sum = %d\n", sum);
}

void task6() {
    int k, N;

    // Ввод количества нитей и числа N
    std::cout << "Введите k (количество нитей) и N (количество чисел): ";
    if (!(std::cin >> k >> N)) {
        return;
    }

    long long total_sum = 0;

#pragma omp parallel num_threads(k)
    {
        long long partial_sum = 0;
        int thread_num = omp_get_thread_num();

#pragma omp for
        for (int i = 1; i <= N; ++i) {
            partial_sum += i;
        }

#pragma omp critical
        {
            std::cout << "[" << thread_num << "]: Sum = " << partial_sum << std::endl;
        }

#pragma omp atomic
        total_sum += partial_sum;
    }

    std::cout << "Sum = " << total_sum << std::endl;
}

void task7() {
    int k, N;

    std::cout << "Введите k (количество нитей) и N (количество чисел): ";
    if (!(std::cin >> k >> N)) {
        return;
    }

    long long total_sum = 0;

#pragma omp parallel num_threads(k)
    {
        long long partial_sum = 0;
        int thread_num = omp_get_thread_num();

#pragma omp for schedule(guided, 2)
        for (int i = 1; i <= N; ++i) {
            printf("[%d]: calculation of the iteration number %d\n", thread_num, i);

            partial_sum += i;
        }

#pragma omp critical
        {
            std::cout << "[" << thread_num << "]: Sum = " << partial_sum << std::endl;
        }

#pragma omp atomic
        total_sum += partial_sum;
    }

    std::cout << "Sum = " << total_sum << std::endl;
}

void task8() {
    long long n = 0;
    cout << "Enter the calculation precision: ";
    cin >> n;
    double pi = 0;
    double step = 1.0 / n;
    int num_threads = 10;
#pragma omp parallel for reduction(+:pi)
    for (long long i = 0; i < n; ++i) {
        double x = (i + 0.5) * step;
        pi += 4.0 / (1.0 + x * x);
    }
    pi = pi * step;
    cout << "Number pi: " << pi << endl;
}

void task9() {
    int n = 0;
    while (n <= 1) {
        cout << "Enter the matrix size (>1): ";
        cin >> n;
        if (cin.fail()) {
            cin.clear();
            cout << "You did not enter a number!" << endl;
        }
    }
    vector<vector<double>> A(n, vector<double>(n));
    vector<vector<double>> B(n, vector<double>(n));
    vector<vector<double>> C(n, vector<double>(n, 0.0));
    cout << "matrix A: " << endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> A[i][j];
        }
    }
    cout << "matrix B: " << endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> B[i][j];
        }
    }

#pragma omp parallel for
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            double sum = 0.0;
            for (int k = 0; k < n; ++k) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }

    cout << "Result: " << endl;
    cout << fixed << setprecision(0);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << C[i][j];
            if (j < n - 1) cout << " ";
        }
        if (i < n - 1) cout << endl;
    }
}

void task10() {
    int k = 0;
    while (k <= 0) {
        cout << "Enter the number of threads (>0): ";
        cin >> k;
        if (cin.fail()) {
            cin.clear();
            cout << "You did not enter a number!" << endl;
        }
    }
    omp_set_num_threads(k);
#pragma omp parallel
    {
        int thread_id = omp_get_thread_num();
#pragma omp sections
        {
#pragma omp section
            {
                cout << "[" << thread_id << "] : came in section 1" << endl;
            }
#pragma omp section
            {
                cout << "[" << thread_id << "] : came in section 2" << endl;
            }
#pragma omp section
            {
                cout << "[" << thread_id << "] : came in section 3" << endl;
            }
        }
#pragma omp barrier
        cout << "[" << thread_id << "] : parallel region" << endl;
    }
}

void task11() {
    int n = 0;
    long long sum = 0;
    int k = 0;
    while (k <= 0) {
        cout << "Enter the number of threads (>0): ";
        cin >> k;
        if (cin.fail()) {
            cin.clear();
            cout << "You did not enter a number!" << endl;
        }
    }
    while (n <= 1) {
        cout << "Enter the number of numbers N (>1): ";
        cin >> n;
        if (cin.fail()) {
            cin.clear();
            cout << "You did not enter a number!" << endl;
        }
    }
    vector<long long> partial_sums(k, 0);
    omp_set_num_threads(k);
#pragma omp parallel
    {
        int thread_id = omp_get_thread_num();
        long long local_sum = 0;
#pragma omp for
        for (long long i = 1; i <= n; i++) {
            local_sum += i;
        }
        partial_sums[thread_id] = local_sum;
        stringstream buffer;
        buffer << "[" << thread_id << "]: Sum = " << local_sum << endl;
#pragma omp critical
        {
            cout << buffer.str();
        }

#pragma omp atomic
        sum += local_sum;
    }
    cout << "Sum = " << sum << endl;
}

void task12() {
    long long n = 0;
    cout << "Enter the calculation precision:: ";
    cin >> n;
    double pi = 0;
    double step = 1.0 / n;
#pragma omp parallel
    {
        double local_sum = 0.0;
#pragma omp for
        for (long long i = 0; i < n; i++) {
            double x = (i + 0.5) * step;
            local_sum += 4.0 / (1.0 + x * x);
        }
#pragma omp critical
        {
            pi += local_sum;
        }
    }
    pi *= step;
    cout << fixed << setprecision(8);
    cout << "Number pi: " << pi << endl;
}

int main() {
    setlocale(LC_ALL, ".UTF8");

    int task_number;
    cout << "Enter task number";
    cin >> task_number;
    switch (task_number) {
    case 2:
        task2();
        break;
    case 3:
        task3();
        break;
    case 4:
        task4();
        break;
    case 5:
        task5();
        break;
    case 6:
        task6();
        break;
    case 7:
        task7();
        break;
    case 8:
        task8();
        break;
    case 9:
        task9();
        break;
    case 10:
        task10();
        break;
    case 11:
        task11();
        break;
    case 12:
        task12();
        break;
    default:
        cout << "Not found";
    }
}