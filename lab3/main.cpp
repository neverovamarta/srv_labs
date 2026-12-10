#include <iostream>
#include <thread>
#include <mutex>
#include <string>

std::mutex m;
int coins = 101;
int Bob_coins = 0;
int Tom_coins = 0;

void coin_sharing(std::string name, int& thief_coins, int& companion_coins) {
    while (true) {
        m.lock();

        if (coins <= 1) {
            if (coins == 1 && thief_coins < companion_coins) {
                coins--;
                thief_coins++;
                std::cout << name << " :" << thief_coins << " " << companion_coins << " (left: " << coins << ")" << std::endl;
            }
            m.unlock();
            break;
        }

        if (thief_coins <= companion_coins) {
            coins--;
            thief_coins++;
            std::cout << name << " :" << thief_coins << " " << companion_coins << " (left: " << coins << ")" << std::endl;
        }

        m.unlock();
    }
}

int main() {
    std::cout << "Total coins: " << coins << std::endl;

    std::thread bob(coin_sharing, "Bob", std::ref(Bob_coins), std::ref(Tom_coins));
    std::thread tom(coin_sharing, "Tom", std::ref(Tom_coins), std::ref(Bob_coins));

    bob.join();
    tom.join();

    std::cout << "-------------------" << std::endl;
    std::cout << "Bob: " << Bob_coins << std::endl;
    std::cout << "Tom: " << Tom_coins << std::endl;
    std::cout << "Deadman (left): " << coins << std::endl;
    std::cout << "Sum: " << Bob_coins + Tom_coins + coins << std::endl;

    system("pause");
    return 0;
}