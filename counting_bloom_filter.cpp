#include <vector>
#include <string>
#include <cstdint>
#include <functional>
#include <iostream>
#include <cmath>

class CountingBloomFilter {
private:
    size_t m;
    size_t k;
    std::vector<uint16_t> counters;

    size_t hash(const std::string& key, size_t seed) const {
        return std::hash<std::string>{}(key + std::to_string(seed)) % m;
    }

public:
    CountingBloomFilter(size_t size, size_t hashes)
        : m(size), k(hashes), counters(size, 0) {}

    void insert(const std::string& key) {
        for (size_t i = 0; i < k; ++i) {
            counters[hash(key, i)]++;
        }
    }

    void remove(const std::string& key) {
        for (size_t i = 0; i < k; ++i) {
            size_t idx = hash(key, i);
            if (counters[idx] > 0)
                counters[idx]--;
        }
    }

    bool possiblyContains(const std::string& key) const {
        for (size_t i = 0; i < k; ++i) {
            if (counters[hash(key, i)] == 0)
                return false;
        }
        return true;
    }
};

int main() {
    size_t m, k;
    int n, removeCount, testCount;

    std::cout << "[ Counting Bloom Filter Testiranje ]\n";
    
    std::cout << "Unesite velicinu niza (m): "; 
    std::cin >> m;
    
    std::cout << "Unesite broj hash funkcija (k): "; 
    std::cin >> k;
    
    std::cout << "Koliko elemenata zelite ubaciti (n): "; 
    std::cin >> n;
    
    std::cout << "Koliko tih elemenata zelite OBRISATI: "; 
    std::cin >> removeCount;
    
    std::cout << "Broj testova za lazno pozitivne (FP): "; 
    std::cin >> testCount;

    CountingBloomFilter cbf(m, k);

    for (int i = 0; i < n; ++i) {
        cbf.insert("item_" + std::to_string(i));
    }

    for (int i = 0; i < removeCount; ++i) {
        cbf.remove("item_" + std::to_string(i));
    }

    int lazniNegativi = 0;
    if (n > removeCount) {
        for (int i = removeCount; i < n; ++i) {
            if (!cbf.possiblyContains("item_" + std::to_string(i))) {
                lazniNegativi++;
            }
        }
    }

    int laznoPozitivni = 0;
    for (int i = 0; i < testCount; ++i) {
        if (cbf.possiblyContains("unknown_" + std::to_string(i))) {
            laznoPozitivni++;
        }
    }

    std::cout << "\n--- REZULTATI ---\n";
    std::cout << "Lazni Negativi: " << lazniNegativi << " (Cilj: 0)\n";
    std::cout << "Lazno Pozitivni: " << laznoPozitivni << " od " << testCount;
    std::cout << " (" << (double)laznoPozitivni / testCount * 100 << "%)\n";
    
    return 0;
}