/* The Mersenne Twister MT19937 of Makoto Matsumoto and Takuji Nishimura, after their C program of 1998 and 1999
 * (sgenrand and genrand, whose names the constants have), with the state in the object. */
#define MT_N 624
#define MT_M 397
#define MT_MATRIX_A 0x9908b0df
#define MT_UPPER_MASK 0x80000000 /* the bit taken from one word */
#define MT_LOWER_MASK 0x7fffffff /* and those from the next */
#define MT_TEMPERING_MASK_B 0x9d2c5680
#define MT_TEMPERING_MASK_C 0xefc60000
#define MT_SEED_FACTOR 69069

namespace Gap {
namespace Utils {

/* Fills the state from one number: each word takes the high halves of two numbers of a simple generator. */
void igMersenneTwisterRandomNumber::seed(unsigned int seed) {
    for (int i = 0; i < MT_N; i++) {
        _mt[i] = seed & 0xffff0000;
        seed = MT_SEED_FACTOR * seed + 1;
        _mt[i] |= (seed & 0xffff0000) >> 16;
        seed = MT_SEED_FACTOR * seed + 1;
    }
    _mti = MT_N;
}

void igMersenneTwisterRandomNumber::userResetFields(bool resetPersistent) {
    igObject::userResetFields(resetPersistent);
    seed(5150); /* so without a seed of its own the numbers are the same every time */
}

/* The next number, 32 random bits: a word of the state, mixed (tempered). The names are those of the C program. */
unsigned int igMersenneTwisterRandomNumber::getNumberNonVirtual() {
    /* mag01[x] is x * MT_MATRIX_A */
    static const unsigned int mag01[2] = {0x0, MT_MATRIX_A};
    unsigned int y;     /* the word being made */
    int kk;             /* its place in the state */

    if (_mti >= MT_N) { /* makes the next MT_N words at once */
        for (kk = 0; kk < MT_N - MT_M; kk++) {
            y = (_mt[kk] & MT_UPPER_MASK) | (_mt[kk + 1] & MT_LOWER_MASK);
            _mt[kk] = _mt[kk + MT_M] ^ (y >> 1) ^ mag01[y & 0x1];
        }
        for (; kk < MT_N - 1; kk++) {
            y = (_mt[kk] & MT_UPPER_MASK) | (_mt[kk + 1] & MT_LOWER_MASK);
            _mt[kk] = _mt[kk + (MT_M - MT_N)] ^ (y >> 1) ^ mag01[y & 0x1];
        }
        y = (_mt[MT_N - 1] & MT_UPPER_MASK) | (_mt[0] & MT_LOWER_MASK);
        _mt[MT_N - 1] = _mt[MT_M - 1] ^ (y >> 1) ^ mag01[y & 0x1];
        _mti = 0;
    }
    y = _mt[_mti++];
    /* the tempering, with MT19937's own shifts and masks */
    y ^= y >> 11;
    y ^= (y << 7) & MT_TEMPERING_MASK_B;
    y ^= (y << 15) & MT_TEMPERING_MASK_C;
    y ^= y >> 18;
    return y;
}
}
}
