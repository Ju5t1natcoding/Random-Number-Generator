#include "RNG.hpp"

RNG::RNG() {
    seed = hasher_without_seed(129546765223597);
    constant.limb[0] = 0x9e3779b97f4a7c15ULL; ///golden ratio (phi) constant
    constant.limb[1] = 0xbb5f142f6d10393dULL;
    constant.limb[2] = 0x5452d3111dd89139ULL;
    constant.limb[3] = 0x393872241adb1309ULL;
    noise.limb[0] = 0xd2d84a61ULL;
}

RNG::RNG(uint256_t x) {
    seed = hasher_without_seed(x ^ (uint256_t)129546765223597ULL);
    constant.limb[0] = 0x9e3779b97f4a7c15ULL; ///golden ratio (phi) constant
    constant.limb[1] = 0xbb5f142f6d10393dULL;
    constant.limb[2] = 0x5452d3111dd89139ULL;
    constant.limb[3] = 0x393872241adb1309ULL;
    noise.limb[0] = 0xd2d84a61ULL;
}

RNG::~RNG() {
}

uint256_t RNG::generate_256() {
    seed += constant;
    uint256_t x = hasher(hasher_without_seed(hasher(seed)));

    for (int i = 0; i < 4; ++i) {
        x.limb[0] += x.limb[1];
        x.limb[3] ^= x.limb[0];
        x.limb[3] = (x.limb[3] << 16) | (x.limb[3] >> 48);

        x.limb[2] += x.limb[3];
        x.limb[1] ^= x.limb[2];
        x.limb[1] = (x.limb[1] << 12) | (x.limb[1] >> 52);

        x.limb[0] += x.limb[1];
        x.limb[3] ^= x.limb[0];
        x.limb[3] = (x.limb[3] << 8) | (x.limb[3] >> 56);

        x.limb[2] += x.limb[3];
        x.limb[1] ^= x.limb[2];
        x.limb[1] = (x.limb[1] << 7) | (x.limb[1] >> 57);
    }

    x *= noise;
    x ^= (x >> 128);
    return x;
}

uint128_t RNG::generate_128() {
    uint256_t x = generate_256();
    return static_cast<uint128_t>(x.limb[1]) << 64 | x.limb[0];
}

uint64_t RNG::generate_64() {
    uint256_t x = generate_256();
    return x.limb[0];
}

uint32_t RNG::generate() {
    uint256_t x = generate_256();
    return static_cast<uint32_t>(x.limb[0] & 0xffffffff);
}