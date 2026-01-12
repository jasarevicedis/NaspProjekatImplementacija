#include <cmath>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

class BloomFilter {
private:
  size_t m;
  size_t k;
  std::vector<bool> bits;

  size_t hash(const std::string &key, size_t seed) const {
    return std::hash<std::string>{}(key + std::to_string(seed)) % m;
  }

public:
  BloomFilter(size_t size, size_t hashes)
      : m(size), k(hashes), bits(size, false) {}

  void insert(const std::string &key) {
    for (size_t i = 0; i < k; ++i) {
      bits[hash(key, i)] = true;
    }
  }

  bool possiblyContains(const std::string &key) const {
    for (size_t i = 0; i < k; ++i) {
      if (!bits[hash(key, i)])
        return false;
    }
    return true;
  }
};

int main() {
  size_t m, k;
  int n, testCount;

  std::cout << "[ Bloom Filter Testiranje ]" << std::endl;
  std::cout << "Unesite velicinu niza bitova (m): ";
  std::cin >> m;
  std::cout << "Unesite broj hash funkcija (k): ";
  std::cin >> k;
  std::cout << "Koliko elemenata zelite ubaciti (n): ";
  std::cin >> n;
  std::cout << "Koliko testova za greske zelite izvrsiti: ";
  std::cin >> testCount;

  BloomFilter bf(m, k);

  int lazniNegativi = 0;
  std::vector<std::string> ubaceniElementi;

  for (int i = 0; i < n; ++i) {
    std::string s = "data_" + std::to_string(i);
    bf.insert(s);
    ubaceniElementi.push_back(s);
  }

  for (const auto &s : ubaceniElementi) {
    if (!bf.possiblyContains(s)) {
      lazniNegativi++;
    }
  }

  int laznoPozitivni = 0;
  for (int i = 0; i < testCount; ++i) {
    std::string s = "unknown_" + std::to_string(i);
    if (bf.possiblyContains(s)) {
      laznoPozitivni++;
    }
  }

  double stvarnaGreska = (double)laznoPozitivni / testCount * 100;

  // Teorijska formula za False Positive Rate: (1 - e^(-k*n/m))^k
  double teorijskaGreska =
      std::pow(1 - std::exp(-((double)k * n) / m), k) * 100;

  std::cout << "\n--- REZULTATI ---" << std::endl;
  std::cout << "Lazni Negativi: " << lazniNegativi << " (Uvijek treba biti 0!)"
            << std::endl;
  std::cout << "Lazno Pozitivni: " << laznoPozitivni << " od " << testCount
            << std::endl;
  std::cout << "Stvarna stopa greske: " << stvarnaGreska << "%" << std::endl;
  std::cout << "Teorijska stopa greske: " << teorijskaGreska << "%"
            << std::endl;

  return 0;
}