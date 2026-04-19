#pragma once
#include <vector>
#include <cstdint>
#include <cstring>
#include <cmath>

// Bloom Filter implementation for probabilistic set membership testing
// Uses FNV-1a hash family with k=7 hash functions and 2MB bit array (16M bits)
class BloomFilter {
public:
    static constexpr size_t BIT_ARRAY_SIZE = 16 * 1024 * 1024;  // 16M bits = 2MB
    static constexpr int NUM_HASH_FUNCTIONS = 7;

    BloomFilter() : bits_(BIT_ARRAY_SIZE / 8, 0), insertCount_(0) {}

    void clear() {
        std::memset(bits_.data(), 0, bits_.size());
        insertCount_ = 0;
    }

    void insert(uint64_t key) {
        for (int i = 0; i < NUM_HASH_FUNCTIONS; ++i) {
            size_t idx = hashFunction(key, i) % BIT_ARRAY_SIZE;
            bits_[idx / 8] |= (1u << (idx % 8));
        }
        insertCount_++;
    }

    bool mightContain(uint64_t key) const {
        for (int i = 0; i < NUM_HASH_FUNCTIONS; ++i) {
            size_t idx = hashFunction(key, i) % BIT_ARRAY_SIZE;
            if (!(bits_[idx / 8] & (1u << (idx % 8)))) {
                return false;
            }
        }
        return true;
    }

    size_t memoryBytes() const {
        return bits_.size();
    }

    size_t insertionCount() const {
        return insertCount_;
    }

    // Expected false positive rate: (1 - e^(-kn/m))^k
    double expectedFalsePositiveRate() const {
        if (insertCount_ == 0) return 0.0;
        double k = NUM_HASH_FUNCTIONS;
        double n = static_cast<double>(insertCount_);
        double m = static_cast<double>(BIT_ARRAY_SIZE);
        return std::pow(1.0 - std::exp(-k * n / m), k);
    }

private:
    std::vector<uint8_t> bits_;
    size_t insertCount_;

    // FNV-1a hash with different seeds for each hash function
    static uint64_t hashFunction(uint64_t key, int seed) {
        // FNV-1a constants
        static constexpr uint64_t FNV_OFFSET = 14695981039346656037ULL;
        static constexpr uint64_t FNV_PRIME = 1099511628211ULL;

        // Mix seed into offset
        uint64_t hash = FNV_OFFSET ^ static_cast<uint64_t>(seed * 0x9E3779B97F4A7C15ULL);

        // Hash the key bytes
        const uint8_t* bytes = reinterpret_cast<const uint8_t*>(&key);
        for (size_t i = 0; i < sizeof(key); ++i) {
            hash ^= bytes[i];
            hash *= FNV_PRIME;
        }

        // Additional mixing
        hash ^= hash >> 33;
        hash *= 0xFF51AFD7ED558CCDULL;
        hash ^= hash >> 33;
        hash *= 0xC4CEB9FE1A85EC53ULL;
        hash ^= hash >> 33;

        return hash;
    }
};
