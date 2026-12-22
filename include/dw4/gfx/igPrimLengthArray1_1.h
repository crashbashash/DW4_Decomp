#ifndef DW4_GFX_IGPRIMLENGTHARRAY1_1_H
#define DW4_GFX_IGPRIMLENGTHARRAY1_1_H

#include "dw4/gfx/igPrimLengthArray.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* 20 bytes */
class igPrimLengthArray1_1 : public igPrimLengthArray {
public:
    IG_OBJECT_DEFINE(igPrimLengthArray1_1)
protected:
    static igMetaField *k_lengthData;
public:
    virtual void makeConcrete(igMetaObject *meta);
    virtual unsigned int configure(unsigned int num, int dataSize, igVisualContext *context);
    virtual unsigned int *getEditablePrimLength(unsigned int editFlags, unsigned int startLength = 0, unsigned int num = 0xFFFFFFFF);
    virtual void commitPrimLengthEdits(unsigned int *lengths, unsigned int commitFlags, unsigned int startLength = 0, unsigned int num = 0xFFFFFFFF);
    virtual void setPrimLength(unsigned int stripNumber, unsigned int value);
    virtual unsigned int getPrimLength(unsigned int stripNumber) const;
};
}
}

#endif
