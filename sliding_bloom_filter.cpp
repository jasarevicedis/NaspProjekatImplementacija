#include <deque>
#include <vector>
#include <string>
#include <functional>
#include <iostream>
#include <cmath>

class SlidingBloomFilter {
private:
    size_t windowSize;
    size_t m;
    size_t k;
    std::deque<std::vector<bool>> windows;

    size_t hash(const std::string& key, size_t seed) const {
        return std::hash<std::string>{}(key + std::to_string(seed)) % m;
    }

public:
    SlidingBloomFilter(size_t windowCount, size_t size, size_t hashes)
        : windowSize(windowCount), m(size), k(hashes) {
        for (size_t i = 0; i < windowSize; ++i)
            windows.emplace_back(size, false);
    }

    void slideWindow() {
        windows.pop_front();
        windows.emplace_back(m, false);
    }

    void insert(const std::string& key) {
        auto& current = windows.back();
        for (size_t i = 0; i < k; ++i) {
            current[hash(key, i)] = true;
        }
    }

    bool possiblyContains(const std::string& key) const {
        for (const auto& window : windows) {
            bool found = true;
            for (size_t i = 0; i < k; ++i) {
                if (!window[hash(key, i)]) {
                    found = false;
                    break;
                }
            }
            if (found) return true;
        }
        return false;
    }
};

int main() {
    size_t m, k, windowCount;
    int nPerWindow, slides, testCount;

    std::cout << "--- [ Sliding Bloom Filter Testiranje ] ---\n";
    std::cout << "1. Broj prozora (windowCount): "; std::cin >> windowCount;
    std::cout << "2. Velicina jednog prozora (m): "; std::cin >> m;
    std::cout << "3. Broj hash funkcija (k): "; std::cin >> k;
    std::cout << "4. Broj elemenata PO PROZORU (n): "; std::cin >> nPerWindow;
    std::cout << "5. Koliko puta uraditi Slide (pomak): "; std::cin >> slides;
    std::cout << "6. Broj testova za lazno pozitivne: "; std::cin >> testCount;

    SlidingBloomFilter sbf(windowCount, m, k);

    // Punjenje prozora
    for (size_t w = 0; w < windowCount; ++w) {
        for (int i = 0; i < nPerWindow; ++i) {
            sbf.insert("w" + std::to_string(w) + "_item_" + std::to_string(i));
        }
        if (w < windowCount - 1) {
        }
    }

    for (int s = 0; s < slides; ++s) {
        sbf.slideWindow();
    }

    int lazniNegativi = 0;
    for (int i = 0; i < nPerWindow; ++i) {
        if (slides == 0) { 
            if (!sbf.possiblyContains("w" + std::to_string(windowCount-1) + "_item_" + std::to_string(i))) {
                lazniNegativi++;
            }
        }
    }

    int laznoPozitivni = 0;
    for (int i = 0; i < testCount; ++i) {
        if (sbf.possiblyContains("unknown_" + std::to_string(i))) {
            laznoPozitivni++;
        }
    }

    std::cout << "\n--- [ Sliding Bloom Filter testiranje ] ---\n";
    std::cout << "Lazni Negativi: " << lazniNegativi << "\n";
    std::cout << "Lazno Pozitivni: " << laznoPozitivni << " (" << (double)laznoPozitivni / testCount * 100 << "%)\n";

    return 0;
}