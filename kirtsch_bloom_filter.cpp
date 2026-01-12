#include <vector>
#include <string>
#include <functional>
#include <iostream>
#include <cmath>

class OptimizedBloomFilter {
private:
    size_t m;
    size_t k;
    std::vector<bool> bits;

    size_t h1(const std::string& key) const {
        return std::hash<std::string>{}(key);
    }

    size_t h2(const std::string& key) const {
        return std::hash<std::string>{}("salt" + key);
    }

public:
    OptimizedBloomFilter(size_t size, size_t hashes)
        : m(size), k(hashes), bits(size, false) {}

    void insert(const std::string& key) {
        size_t hash1 = h1(key);
        size_t hash2 = h2(key);
        for (size_t i = 0; i < k; ++i) {
            size_t idx = (hash1 + i * hash2) % m;
            bits[idx] = true;
        }
    }

    bool possiblyContains(const std::string& key) const {
        size_t hash1 = h1(key);
        size_t hash2 = h2(key);
        for (size_t i = 0; i < k; ++i) {
            size_t idx = (hash1 + i * hash2) % m;
            if (!bits[idx]) return false;
        }
        return true;
    }
};

int main() {
    size_t m, k;
    int n, testCount;

    std::cout << "--- [ Optimized Bloom Filter Testiranje ] ---\n";
    std::cout << "Unesite m: "; std::cin >> m;
    std::cout << "Unesite k: "; std::cin >> k;
    std::cout << "Unesite n: "; std::cin >> n;
    std::cout << "Broj testova: "; std::cin >> testCount;

    OptimizedBloomFilter obf(m, k);

    for (int i = 0; i < n; ++i) {
        obf.insert("item_" + std::to_string(i));
    }

    int laznoPozitivni = 0;
    for (int i = 0; i < testCount; ++i) {
        if (obf.possiblyContains("test_" + std::to_string(i + n))) {
            laznoPozitivni++;
        }
    }

    double stvarnaGreska = (double)laznoPozitivni / testCount * 100;
    double teorijskaGreska = std::pow(1 - std::exp(-((double)k * n) / m), k) * 100;

    std::cout << "\n--- REZULTATI ---\n";
    std::cout << "Stvarna stopa greske: " << stvarnaGreska << "%\n";
    std::cout << "Teorijska stopa greske: " << teorijskaGreska << "%\n";

    return 0;
}