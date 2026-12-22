#ifndef DW4_CORE_IGBITMASK_H
#define DW4_CORE_IGBITMASK_H

#include "dw4/core/igUnsignedIntList.h"
#include "dw4/core/igObjectMacros.h"
#include <string.h>

namespace Gap {
namespace Core {
/* Flags by number, 32 to a word. 24 bytes. */
class igBitMask : public igUnsignedIntList {
public:
    unsigned int _bitCount;                        /* +20 */
    IG_OBJECT_DEFINE(igBitMask)
    inline void setAll(bool b) { memset(_data, b ? 0xFF : 0, sizeof(unsigned int) * _count); }
private:
    static igMetaField *k_bitCount;
public:
    inline void setCount(int i) { igUnsignedIntList::setCount(i); }
    inline int getCount() const { return igUnsignedIntList::getCount(); }
    inline unsigned int &get(int i) const { return igUnsignedIntList::get(i); }
    inline bool getBit(unsigned int i) const { return (get((int)(i >> 5)) & (1 << (i & 0x1F))) != 0; }
    inline void setBit(unsigned int i) { const int byteOffset = (int)(i >> 5); set(byteOffset, get(byteOffset) | (1 << (i & 0x1F))); }
    inline void toggleBit(unsigned int i) {
        const int byteOffset = (int)(i >> 5);
        set(byteOffset, get(byteOffset) ^ (1 << (i & 0x1F)));
    }
    inline void clearBit(unsigned int i) {
        const int byteOffset = (int)(i >> 5);
        set(byteOffset, get(byteOffset) & ~(1 << (i & 0x1F)));
    }
    inline void setBit(unsigned int i, bool b) { if (b) setBit(i); else clearBit(i); }
    inline bool isOn(unsigned int i) const { return (get((int)(i >> 5)) & (1 << (i & 0x1F))) != 0; }
    inline void setBitCountUnsafe(unsigned int bitCount) { _bitCount = bitCount; setCount((int)((bitCount + 31) >> 5)); }
    void setBitCount(unsigned int bitCount);
    inline unsigned int getBitCount() const { return _bitCount; }
    void setAll();
    void clearAll();
};
}
}

#endif
