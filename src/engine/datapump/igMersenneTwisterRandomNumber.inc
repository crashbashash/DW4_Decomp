namespace Gap {
namespace Utils {

void igMersenneTwisterRandomNumber::seed(unsigned int seed) {
    for (int i = 0; i < 624; i++) {
        _mt[i] = seed & 0xffff0000;
        seed = 69069 * seed + 1;
        _mt[i] |= (seed & 0xffff0000) >> 16;
        seed = 69069 * seed + 1;
    }
    _mti = 624;
}

void igMersenneTwisterRandomNumber::userResetFields(bool resetPersistent) {
    igObject::userResetFields(resetPersistent);
    seed(5150);
}

unsigned int igMersenneTwisterRandomNumber::getNumberNonVirtual() {
    static const unsigned int mag01[2] = {0x0, 0x9908b0df};
    unsigned int y;
    int kk;

    if (_mti >= 624) {
        for (kk = 0; kk < 624 - 397; kk++) {
            y = (_mt[kk] & 0x80000000) | (_mt[kk + 1] & 0x7fffffff);
            _mt[kk] = _mt[kk + 397] ^ (y >> 1) ^ mag01[y & 0x1];
        }
        for (; kk < 624 - 1; kk++) {
            y = (_mt[kk] & 0x80000000) | (_mt[kk + 1] & 0x7fffffff);
            _mt[kk] = _mt[kk + (397 - 624)] ^ (y >> 1) ^ mag01[y & 0x1];
        }
        y = (_mt[624 - 1] & 0x80000000) | (_mt[0] & 0x7fffffff);
        _mt[624 - 1] = _mt[397 - 1] ^ (y >> 1) ^ mag01[y & 0x1];
        _mti = 0;
    }
    y = _mt[_mti++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= (y >> 18);
    return y;
}
}
}
