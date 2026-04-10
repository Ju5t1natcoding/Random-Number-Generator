#pragma once
#include <cstdint>
using int128_t = __int128_t;
using uint128_t = __uint128_t;

struct uint256_t {
    uint64_t limb[4] = {0, 0, 0, 0};

    uint256_t() = default;
    uint256_t(uint64_t x);

    friend uint256_t operator+(const uint256_t& a, const uint256_t& b);
    friend uint256_t operator-(const uint256_t& a, const uint256_t& b);
    friend uint256_t operator*(const uint256_t& a, const uint256_t& b);
    friend uint256_t operator<<(const uint256_t& a, uint32_t k);
    friend uint256_t operator>>(const uint256_t& a, uint32_t k);
    friend uint256_t operator/(const uint256_t& a, const uint256_t& b);
    friend uint256_t operator%(const uint256_t& a, const uint256_t& b);
    friend uint256_t operator&(const uint256_t& a, const uint256_t& b);
    friend uint256_t operator|(const uint256_t& a, const uint256_t& b);
    friend uint256_t operator^(const uint256_t& a, const uint256_t& b);

    bool operator==(const uint256_t& o) const;
    bool operator!=(const uint256_t& o) const;
    bool operator<(const uint256_t& o) const;
    bool operator<=(const uint256_t& o) const;
    bool operator>(const uint256_t& o) const;
    bool operator>=(const uint256_t& o) const;

    uint256_t& operator=(const uint256_t& o);
    uint256_t& operator+=(const uint256_t& o);
    uint256_t& operator-=(const uint256_t& o);
    uint256_t& operator*=(const uint256_t& o);
    uint256_t& operator/=(const uint256_t& o);
    uint256_t& operator%=(const uint256_t& o);
    uint256_t& operator&=(const uint256_t& o);
    uint256_t& operator|=(const uint256_t& o);
    uint256_t& operator^=(const uint256_t& o);
    uint256_t& operator<<=(uint32_t k);
    uint256_t& operator>>=(uint32_t k);
};