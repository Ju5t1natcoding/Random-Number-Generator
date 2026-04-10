# Random Number Generator — 256-bit PRNG in C++

A from-scratch pseudo-random number generator capable of producing numbers up to **256 bits wide**, built entirely without external libraries. The project also includes a custom `uint256_t` integer type with full arithmetic and bitwise operator support, since C++ doesn't have one built in.

---

## Why build a custom PRNG?

The standard `rand()` and even `<random>` are fine for most use cases, but they operate on 32 or 64 bits at most. If you need large random numbers — for big integer arithmetic, custom hashing, or just curiosity — you either reach for a library or you build it yourself. This is the second option.

---

## Project structure

```
.
├── cstdint_ext.hpp   # Defines uint128_t and the custom uint256_t type
├── cstdint_ext.cpp   # Implements all operators for uint256_t
├── RNG.hpp           # RNG class declaration + internal hashers
├── RNG.cpp           # RNG constructor and generate_*() implementations
└── main.cpp          # Usage example
```

---

## The `uint256_t` type

Since C++ has no native 256-bit integer, `uint256_t` is implemented as a struct holding four `uint64_t` limbs:

```cpp
struct uint256_t {
    uint64_t limb[4] = {0, 0, 0, 0};
    // ...
};
```

All standard operators are overloaded: `+`, `-`, `*`, `/`, `%`, `&`, `|`, `^`, `<<`, `>>`, and all their compound-assignment variants (`+=`, `>>=`, etc.), as well as the full set of comparisons. `uint128_t` is just an alias for the compiler built-in `__uint128_t`.

---

## How the RNG works

The generator maintains three internal `uint256_t` fields: `seed`, `constant`, and `noise`.

### Initialization

When constructed without a seed, the internal seed is bootstrapped by hashing a fixed constant through `hasher_without_seed()`. When a seed is provided, it's XOR'd with that same constant before hashing — this ensures that even similar seeds produce very different internal states.

The `constant` field is initialized with values derived from the **golden ratio (φ)**:

```
constant.limb[0] = 0x9e3779b97f4a7c15  // fractional bits of φ
```

This is a well-known trick (used in Fibonacci hashing and Knuth's multiplicative hashing) to ensure that repeated additions of the constant spread evenly across the integer space without cycling quickly.

### The two hashers

There are two internal mixing functions:

**`hasher(x)`** — seed-dependent. Applies XOR-shifts and multiplies by the current seed, so the same input produces different outputs depending on state.

**`hasher_without_seed(x)`** — operates on each limb independently using a MurmurHash3-style finalizer:
```
x ^= (x >> 33)
x *= M1         // 0xff51afd7ed558ccd
x ^= (x >> 33)
x *= M2         // 0xc4ceb9fe1a85ec53
x ^= (x >> 33)
```
After per-limb mixing, the limbs are cross-mixed with additions to propagate entropy across the full 256 bits. This is the same approach used in high-quality hash finalization — the goal is avalanche: flipping one input bit should affect roughly half the output bits.

### Generating a number

Each call to `generate_256()` does the following:

1. **Advance state** — `seed += constant`. This is what makes the generator stateful; each call moves to a new position.
2. **Triple hash pipeline** — `hasher(hasher_without_seed(hasher(seed)))`. The seed-dependent and seed-independent hashers alternate to mix both the current state and the fixed structure.
3. **ChaCha-style quarter rounds** — 4 iterations of:
   ```
   limb[0] += limb[1];  limb[3] ^= limb[0];  limb[3] rotl 16
   limb[2] += limb[3];  limb[1] ^= limb[2];  limb[1] rotl 12
   limb[0] += limb[1];  limb[3] ^= limb[0];  limb[3] rotl  8
   limb[2] += limb[3];  limb[1] ^= limb[2];  limb[1] rotl  7
   ```
   This is directly inspired by the ChaCha stream cipher's quarter-round function, which is designed to achieve good diffusion with cheap operations (add, XOR, rotate).
4. **Final mixing** — multiply by `noise` and XOR with a 128-bit right-shift to eliminate any remaining structure in the high bits.

The narrower outputs (`generate_128`, `generate_64`, `generate_32`) all call `generate_256()` internally and return the lower limb(s), so they benefit from the same quality pipeline.

---

## Usage

```cpp
#include "RNG.hpp"

// Default constructor — seed derived from internal constant
RNG rng;

// Seeded constructor
RNG rng(uint256_t(42ULL));

uint32_t  a = rng.generate();       // 32-bit
uint64_t  b = rng.generate_64();    // 64-bit
uint128_t c = rng.generate_128();   // 128-bit
uint256_t d = rng.generate_256();   // 256-bit
```

---

## Building

No dependencies beyond a C++17-compatible compiler.

```bash
g++ -std=c++17 -O2 -o rng main.cpp RNG.cpp cstdint_ext.cpp
./rng
```

---

## Notes & limitations

- This is a **PRNG**, not a CSPRNG. The output is not suitable for cryptographic purposes (key generation, tokens, etc.). For that, use OS-provided entropy (`/dev/urandom`, `BCryptGenRandom`, etc.).
- The generator is **deterministic**: the same seed always produces the same sequence. This is intentional and useful for reproducible simulations or tests.
- No thread-safety is implemented — if you need concurrent generation, use separate `RNG` instances per thread.
