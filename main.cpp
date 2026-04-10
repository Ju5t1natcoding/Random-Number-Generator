#include <iostream>
#include <string>
#include <unordered_map>
#include "RNG.hpp"

const int N = 100000000;

std::unordered_map<uint32_t, int> mp, mp1;

///For N = 10^7, the collision rate of the 2 RNGs is equal to 0.11673% and 0.11531% respectively
///For N = 10^8, the collision rate of the 2 RNGs is equal to 1.15615% and 1.15327% respectively

int main() {
    RNG rng, rng1(12332743);
    std::cout << "Start execution!\n";

    for (int i = 1; i <= N; ++i) {
        uint32_t x = rng.generate(), x1 = rng1.generate();
        mp[x]++;
        mp1[x1]++;

        /**
         ** used only to check if the randomness exists for each call of the function generate

        if (i % 10 != 1 || i % 10 != 2 || i % 10 != 3 || i == 11 || i == 12 || i == 13) {
            std::cout << i << "th iteration: " << x << " ; " << x1 << "\n";
        } else if (i % 10 == 1) {
            std::cout << i << "st iteration: " << x << " ; " << x1 << "\n";
        } else if (i % 10 == 2) {
            std::cout << i << "nd iteration: " << x << " ; " << x1 << "\n";
        } else {
            std::cout << i << "rd iteration: " << x << " ; " << x1 << "\n";
        }
        **/
    }

    long double rate = ((long double)(N - mp.size()) / N) * 100.0;      ///the collision rate of rng
    long double rate1 = ((long double)(N - mp1.size()) / N) * 100.0;    ///the collision rate of rng1
    std::cout << "\n----------------------------------------------------------\n";
    std::cout << "\nRNG collision rate: " << rate << " ; " << rate1 << "\n";
    std::cout << "\n----------------------------------------------------------\n";
}