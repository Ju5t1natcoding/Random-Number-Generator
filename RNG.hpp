#pragma once
#include "cstdint_ext.hpp"

const uint64_t M1 = 0xff51afd7ed558ccdULL;
const uint64_t M2 = 0xc4ceb9fe1a85ec53ULL;

class RNG {
private:
    uint256_t seed, constant, noise;

    inline uint256_t hasher(uint256_t x) {
        x ^= (x << 11);
        x += (x >> 29);
        x ^= 0xf23dca3375d611fd;
        x *= (seed | uint256_t(1ULL));
        x ^= (x >> 13);
        x ^= 0x3e4dc58fca;
        return x;
    }

    inline uint256_t hasher_without_seed(uint256_t x) {
        for (int i = 0; i < 4; ++i) {
            x.limb[i] ^= (x.limb[i] >> 33);
            x.limb[i] *= M1;
            x.limb[i] ^= (x.limb[i] >> 33);
            x.limb[i] *= M2;
            x.limb[i] ^= (x.limb[i] >> 33);
        }
        
        for (int i = 0; i < 4; ++i) {
            x.limb[(i + 1) & 3] += x.limb[i];
        }

        x.limb[3] ^= 0xbf58476d1ce4e5b9ULL;
        x.limb[2] ^= 0x94d049bb133111ebULL;
        x.limb[1] ^= 0x129546765223597ULL;
        x.limb[0] ^= 0xd2d84a61ULL;
        return x;
    }

public:
    RNG();
    RNG(uint256_t x);
    ~RNG();

    uint256_t generate_256();
    uint128_t generate_128();
    uint64_t generate_64();
    uint32_t generate();
};