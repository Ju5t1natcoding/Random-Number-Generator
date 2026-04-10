#include "cstdint_ext.hpp"

uint256_t operator+(const uint256_t& a, const uint256_t& b) {
    uint256_t rez;
    uint128_t t = 0;

    for (int32_t i = 0; i < 4; ++i) {
        uint128_t val = (uint128_t)a.limb[i] + b.limb[i] + t;
        rez.limb[i] = (uint64_t)val;
        t = val >> 64;
    }

    return rez;
}

uint256_t operator-(const uint256_t& a, const uint256_t& b) {
    uint256_t rez;
    uint128_t t = 0;

    for (int32_t i = 0; i < 4; ++i) {
        uint128_t val = (uint128_t)a.limb[i] - b.limb[i] - t;
        rez.limb[i] = (uint64_t)val;
        t += (a.limb[i] < b.limb[i]);
    }

    return rez;
}

uint256_t operator*(const uint256_t& a, const uint256_t& b) {
    uint256_t rez;
    for (int32_t i = 0; i < 4; ++i) {
        uint128_t t = 0;
        for (int32_t j = 0; i + j < 4; ++j) {
            uint128_t prod = (uint128_t)a.limb[i] * b.limb[i];
            uint128_t val = (uint128_t)rez.limb[i] + prod + t;
            rez.limb[i + j] = (uint64_t)val;
            t = val >> 64;
        }
    }

    return rez;
}

uint256_t operator<<(const uint256_t& a, uint32_t k) {
    uint256_t rez;

    if (k >= 256) {
        return rez;
    }

    uint32_t limb_shift = k / 64, bit_shift = k % 64;
    for (int32_t i = 3; i >= 0; --i) {
        if (i < limb_shift) {
            continue;
        }

        uint128_t val = a.limb[i - limb_shift] << bit_shift;
        rez.limb[i] |= (uint64_t)val;

        if (bit_shift && i - limb_shift > 0) {
            rez.limb[i] |= a.limb[i - limb_shift - 1] >> (64 - bit_shift);
        }
    }

    return rez;
}

uint256_t operator>>(const uint256_t& a, uint32_t k) {
    uint256_t rez;

    if (k >= 256) {
        return rez;
    }

    uint32_t limb_shift = k / 64, bit_shift = k % 64;
    for (int32_t i = 0; i < 4; ++i) {
        if (i + limb_shift >= 4) {
            continue;
        }

        uint64_t val = a.limb[i + limb_shift] >> bit_shift;
        rez.limb[i] |= val;

        if (bit_shift && i + limb_shift < 3) {
            rez.limb[i] |= a.limb[i + limb_shift + 1] << (64 - bit_shift);
        }
    }

    return rez;
}

uint256_t operator/(const uint256_t& a, const uint256_t& b) {
    uint256_t cat, rest;
    for (int32_t i = 255; i >= 0; --i) {
        rest = rest << 1;
        int32_t limb_idx = i / 64, bit_idx = i % 64;
        uint64_t bit = (a.limb[limb_idx] >> bit_idx) & 1ull;
        rest.limb[0] |= bit;

        if (rest > b) {
            rest = rest - b;
            cat.limb[limb_idx] |= (1ull << bit_idx);
        }
    }

    return cat;
}

uint256_t operator%(const uint256_t& a, const uint256_t& b) {
    uint256_t rest;
    for (int32_t i = 255; i >= 0; --i) {
        rest = rest << 1;
        int32_t limb_idx = i / 64, bit_idx = i % 64;
        uint64_t bit = (a.limb[limb_idx] >> bit_idx) & 1ull;
        rest.limb[0] |= bit;

        if (rest > b) {
            rest = rest - b;
        }
    }

    return rest;
}

uint256_t operator&(const uint256_t& a, const uint256_t& b) {
    uint256_t rez;
    for (int32_t i = 0; i < 4; ++i) {
        rez.limb[i] = a.limb[i] & b.limb[i];
    }

    return rez;
}

uint256_t operator|(const uint256_t& a, const uint256_t& b) {
    uint256_t rez;
    for (int32_t i = 0; i < 4; ++i) {
        rez.limb[i] = a.limb[i] | b.limb[i];
    }

    return rez;
}

uint256_t operator^(const uint256_t& a, const uint256_t& b) {
    uint256_t rez;
    for (int32_t i = 0; i < 4; ++i) {
        rez.limb[i] = a.limb[i] ^ b.limb[i];
    }

    return rez;
}

uint256_t::uint256_t(uint64_t x) {
    limb[0] = x;
}

bool uint256_t::operator==(const uint256_t &o) const
{
    for (int32_t i = 0; i < 4; ++i) {
        if (limb[i] != o.limb[i]) {
            return false;
        }
    }

    return true;
}

bool uint256_t::operator!=(const uint256_t &o) const {
    return !(*this == o);
}

bool uint256_t::operator<(const uint256_t &o) const {
    for (int32_t i = 3; i >= 0; --i) {
        if (limb[i] != o.limb[i]) {
            return limb[i] < o.limb[i];
        }
    }

    return false;
}

bool uint256_t::operator<=(const uint256_t &o) const {
    return *this < o || *this == o;
}

bool uint256_t::operator>(const uint256_t &o) const {
    return !(*this <= o);
}

bool uint256_t::operator>=(const uint256_t &o) const {
    return !(*this < o);
}

uint256_t& uint256_t::operator=(const uint256_t &o) {
    for (int32_t i = 0; i < 4; ++i) {
        limb[i] = o.limb[i];
    }

    return *this;
}

uint256_t& uint256_t::operator+=(const uint256_t& o) {
    *this = *this + o;
    return *this;
}

uint256_t& uint256_t::operator-=(const uint256_t& o) {
    *this = *this - o;
    return *this;
}

uint256_t& uint256_t::operator*=(const uint256_t& o) {
    *this = *this * o;
    return *this;
}

uint256_t& uint256_t::operator/=(const uint256_t& o) {
    *this = *this / o;
    return *this;
}

uint256_t& uint256_t::operator%=(const uint256_t& o) {
    *this = *this % o;
    return *this;
}

uint256_t& uint256_t::operator&=(const uint256_t& o) {
    *this = *this & o;
    return *this;
}

uint256_t& uint256_t::operator|=(const uint256_t& o) {
    *this = *this | o;
    return *this;
}

uint256_t& uint256_t::operator^=(const uint256_t& o) {
    *this = *this ^ o;
    return *this;
}

uint256_t& uint256_t::operator<<=(uint32_t k) {
    *this = *this << k;
    return *this;
}

uint256_t& uint256_t::operator>>=(uint32_t k) {
    *this = *this >> k;
    return *this;
}