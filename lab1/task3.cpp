#include <iostream>
#include <thread>
#include <mutex>
#include <string>
#include <chrono>

std::mutex m;

unsigned long long calc_fact(int n) {
    unsigned long long res = 1;
    for (int i = 2; i <= n; i++) {
        res *= i;
    }
    return res;
}

void Func(std::string name) {
    int count = 10000000;
    volatile int n = 10;
    unsigned long long sum = 0;

    for (int i = 0; i < count; i++) {
        sum += calc_fact(n);
    }

    m.lock();
    std::cout << name << " sum = " << sum << std::endl;
    m.unlock();
}

int main() {
    auto start1 = std::chrono::steady_clock::now();

    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");
    thread1.join();
    thread2.join();

    auto end1 = std::chrono::steady_clock::now();
    std::chrono::duration<double> time1 = end1 - start1;
    std::cout << "Parallel time: " << time1.count() << " sec" << std::endl;

    std::cout << "-------------------" << std::endl;

    auto start2 = std::chrono::steady_clock::now();

    Func("s1");
    Func("s2");

    auto end2 = std::chrono::steady_clock::now();
    std::chrono::duration<double> time2 = end2 - start2;
    std::cout << "Sequential time: " << time2.count() << " sec" << std::endl;

    system("pause");
    return 0;
}