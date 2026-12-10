#include <iostream>
#include <time.h>

unsigned long long calc_fact(int n) {
    unsigned long long res = 1;
    for (int i = 2; i <= n; i++) {
        res *= i;
    }
    return res;
}

int main() {
    int count = 10000000;
    volatile int n = 10;
    unsigned long long sum = 0;

    clock_t start = clock();

    for (int i = 0; i < count; i++) {
        sum += calc_fact(n);
    }

    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;

    std::cout << "10! = " << calc_fact(10) << std::endl;
    std::cout << "Sum: " << sum << std::endl;
    std::cout << "Time: " << seconds << " sec" << std::endl;

    system("pause");
    return 0;
}