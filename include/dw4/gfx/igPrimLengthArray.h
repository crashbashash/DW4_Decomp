#ifndef DW4_GFX_IGPRIMLENGTHARRAY_H
#define DW4_GFX_IGPRIMLENGTHARRAY_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* How many vertices each strip or fan has. 20 bytes. */
class igPrimLengthArray : public igObject {
public:
    unsigned char *_lengthData;                    /* +8 */
    unsigned int _numStrips;                       /* +12 */
    unsigned int _dataSize;                        /* +16 */
    IG_ABSTRACT_OBJECT_DEFINE(igPrimLengthArray)
protected:
    static igMetaField *k_lengthData;
    static igMetaField *k_numStrips;
    static igMetaField *k_dataSize;
public:
    virtual unsigned int configure(unsigned int num, int dataSize, igVisualContext *context) = 0;
    inline const unsigned char *getRawPrimLengthData() const { return _lengthData; }
    inline unsigned int getCount() const { return _numStrips; }
    inline unsigned int getDataSize() const { return _dataSize; }
    virtual unsigned int *getEditablePrimLength(unsigned int editFlags, unsigned int startLength = 0, unsigned int num = 0xFFFFFFFF) = 0;
    virtual void commitPrimLengthEdits(unsigned int *lengths, unsigned int commitFlags, unsigned int startLength = 0, unsigned int num = 0xFFFFFFFF) = 0;
    virtual void setPrimLength(unsigned int stripNumber, unsigned int value) = 0;
    virtual unsigned int getPrimLength(unsigned int stripNumber) const = 0;
};
}
}

#endif
