#include <iostream>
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
    default:
        cout << "Not found";
    }
}