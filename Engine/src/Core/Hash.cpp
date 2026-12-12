#include "Hash.h"

namespace Kita {
    size_t Hash::hashCombine(const size_t seed, const size_t value) noexcept {
        return seed ^ (value + 0x9e3779b97f4a7c15ULL + (seed << 12) + (seed >> 4));
    }
} // Kita
