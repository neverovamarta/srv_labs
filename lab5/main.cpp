#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>

class MyMutex {
private:
    std::atomic<bool> locked{ false };

public:
    void lock() {
        bool expected = false;
        while (!locked.compare_exchange_strong(expected, true)) {
            expected = false;
            std::this_thread::yield();
        }
    }

    void unlock() {
        locked.store(false);
    }
};

MyMutex m;

int dish1 = 3000;
int dish2 = 3000;
int dish3 = 3000;

int eaten1 = 0;
int eaten2 = 0;
int eaten3 = 0;

bool dead1 = false;
bool dead2 = false;
bool dead3 = false;

bool turn1 = false;
bool turn2 = false;
bool turn3 = false;

bool game_over = false;
int result_code = 0;

void cook_work(int efficiency_factor) {
    auto start = std::chrono::steady_clock::now();

    while (true) {
        m.lock();

        if (game_over) {
            m.unlock();
            break;
        }

        if ((turn1 && !dead1) || (turn2 && !dead2) || (turn3 && !dead3)) {
            m.unlock();
            std::this_thread::yield();
            continue;
        }

        auto now = std::chrono::steady_clock::now();
        std::chrono::duration<double> diff = now - start;
        if (diff.count() >= 5.0) {
            game_over = true;
            result_code = 3;
            m.unlock();
            break;
        }

        if (!dead1) dish1 += efficiency_factor;
        if (!dead2) dish2 += efficiency_factor;
        if (!dead3) dish3 += efficiency_factor;

        if (!dead1) turn1 = true;
        if (!dead2) turn2 = true;
        if (!dead3) turn3 = true;

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
        m.unlock();
        std::this_thread::yield();
    }
}

void fat_eat(int id, int& dish, int& eaten, bool& dead, bool& my_turn, int gluttony) {
    while (true) {
        m.lock();

        if (game_over || dead) {
            m.unlock();
            break;
        }

        if (!my_turn) {
            m.unlock();
            std::this_thread::yield();
            continue;
        }

        if (dish < gluttony) {
            dish = 0;
            game_over = true;
            result_code = 1;
            my_turn = false;
            m.unlock();
            break;
        }

        dish -= gluttony;
        eaten += gluttony;

        if (eaten > 10000) {
            dead = true;
            if (dead1 && dead2 && dead3) {
                game_over = true;
                result_code = 2;
            }
        }

        my_turn = false;
        m.unlock();
        std::this_thread::yield();
    }
}

int main() {
    const int efficiency_factor = 1;
    const int gluttony = 1;

    std::cout << "efficiency_factor = " << efficiency_factor << ", gluttony = " << gluttony << std::endl;

    std::thread cook(cook_work, efficiency_factor);
    std::thread f1(fat_eat, 1, std::ref(dish1), std::ref(eaten1), std::ref(dead1), std::ref(turn1), gluttony);
    std::thread f2(fat_eat, 2, std::ref(dish2), std::ref(eaten2), std::ref(dead2), std::ref(turn2), gluttony);
    std::thread f3(fat_eat, 3, std::ref(dish3), std::ref(eaten3), std::ref(dead3), std::ref(turn3), gluttony);

    cook.join();
    f1.join();
    f2.join();
    f3.join();

    std::cout << "-------------------" << std::endl;
    std::cout << "Dish: " << dish1 << " | " << dish2 << " | " << dish3 << std::endl;
    std::cout << "Eaten: " << eaten1 << " | " << eaten2 << " | " << eaten3 << std::endl;
    std::cout << "-------------------" << std::endl;

    if (result_code == 1) {
        std::cout << "Kuka uvolili" << std::endl;
    }
    else if (result_code == 2) {
        std::cout << "Kuk ne poluchil zarplatu." << std::endl;
    }
    else if (result_code == 3) {
        std::cout << "Kuk uvolilsya sam!" << std::endl;
    }

    system("pause");
    return 0;
}