namespace Gap {
namespace Core {

void igBitMask::setAll() {
    unsigned int count = _count;
    unsigned int *words = (unsigned int *)_data;
    switch (count) {
    case 16:
        words[15] = 0xFFFFFFFF;
    case 15:
        words[14] = 0xFFFFFFFF;
    case 14:
        words[13] = 0xFFFFFFFF;
    case 13:
        words[12] = 0xFFFFFFFF;
    case 12:
        words[11] = 0xFFFFFFFF;
    case 11:
        words[10] = 0xFFFFFFFF;
    case 10:
        words[9] = 0xFFFFFFFF;
    case 9:
        words[8] = 0xFFFFFFFF;
    case 8:
        words[7] = 0xFFFFFFFF;
    case 7:
        words[6] = 0xFFFFFFFF;
    case 6:
        words[5] = 0xFFFFFFFF;
    case 5:
        words[4] = 0xFFFFFFFF;
    case 4:
        words[3] = 0xFFFFFFFF;
    case 3:
        words[2] = 0xFFFFFFFF;
    case 2:
        words[1] = 0xFFFFFFFF;
    case 1:
        words[0] = 0xFFFFFFFF;
        break;
    case 0:
        break;
    default:
        memset(words, 0xFF, count * sizeof(unsigned int));
        break;
    }
}

void igBitMask::clearAll() {
    unsigned int count = _count;
    unsigned int *words = (unsigned int *)_data;
    switch (count) {
    case 16:
        words[15] = 0;
    case 15:
        words[14] = 0;
    case 14:
        words[13] = 0;
    case 13:
        words[12] = 0;
    case 12:
        words[11] = 0;
    case 11:
        words[10] = 0;
    case 10:
        words[9] = 0;
    case 9:
        words[8] = 0;
    case 8:
        words[7] = 0;
    case 7:
        words[6] = 0;
    case 6:
        words[5] = 0;
    case 5:
        words[4] = 0;
    case 4:
        words[3] = 0;
    case 3:
        words[2] = 0;
    case 2:
        words[1] = 0;
    case 1:
        words[0] = 0;
    case 0:
        break;
    default:
        memset(words, 0, count * sizeof(unsigned int));
        break;
    }
}

void igBitMask::setBitCount(unsigned int bitCount) {
    unsigned int old;
    int partial;
    int i;
    int n;
    old = _bitCount;
    if (bitCount <= old) {
        _bitCount = bitCount;
        setCount((bitCount + 31) >> 5);
    } else {
        i = _count;
        partial = old & 31;
        _bitCount = bitCount;
        setCount((bitCount + 31) >> 5);
        if (partial != 0) {
            unsigned int mask = ((1 << partial) - 1) & get(i - 1);
            set(i - 1, mask);
        }
        n = _count;
        for (; i < n; i++) {
            set(i, g_bitMaskNewWord);
        }
    }
}
}
}
