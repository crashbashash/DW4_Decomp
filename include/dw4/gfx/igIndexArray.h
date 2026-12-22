#ifndef DW4_GFX_IGINDEXARRAY_H
#define DW4_GFX_IGINDEXARRAY_H

#include "dw4/core/igObject.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Gfx {
/* The numbers of the vertices to draw, in 16 or 32 bits. 28 bytes. */
class igIndexArray : public igObject {
public:
    igSmartPointer<igMemoryPool> _memPool;         /* +8 */
    unsigned char *_indexData;                     /* +12 */
    unsigned int _numIndices;                      /* +16 */
    IG_GFX_INDEX_DATA_SIZE _dataSize;              /* +20 */
    unsigned int _usageFlags;                      /* +24 */
    IG_ABSTRACT_OBJECT_DEFINE(igIndexArray)
    static igMetaField *k_memPool;
protected:
    static igMetaField *k_indexData;
    static igMetaField *k_numIndices;
    static igMetaField *k_dataSize;
    static igMetaField *k_usageFlags;
public:
    virtual unsigned int configure(unsigned int num, unsigned int usageFlags, IG_GFX_INDEX_DATA_SIZE dataSize, igVisualContext *context);
    virtual unsigned int reconfigure(unsigned int num, unsigned int usageFlags, IG_GFX_INDEX_DATA_SIZE dataSize, igVisualContext *context);
    inline const unsigned char *getRawIndexData() const { return _indexData; }
    inline unsigned int getCount() const { return _numIndices; }
    inline IG_GFX_INDEX_DATA_SIZE getDataSize() const { return (IG_GFX_INDEX_DATA_SIZE)(igEnum)_dataSize; }
    inline unsigned int getUsageFlags() const { return _usageFlags; }
    virtual unsigned short *getEditableIndices16(unsigned int editFlags, unsigned int startIndex = 0, unsigned int num = 0xFFFFFFFF);
    virtual unsigned int *getEditableIndices32(unsigned int editFlags, unsigned int startIndex = 0, unsigned int num = 0xFFFFFFFF);
    virtual void commitIndexEdits(unsigned short *indices, unsigned int commitFlags, unsigned int startIndex = 0, unsigned int num = 0xFFFFFFFF);
    virtual void commitIndexEdits(unsigned int *indices, unsigned int commitFlags, unsigned int startIndex = 0, unsigned int num = 0xFFFFFFFF);
    virtual void setIndex16(unsigned int indexNumber, unsigned short value);
    virtual void setIndex32(unsigned int indexNumber, unsigned int value);
    virtual void setIndex(unsigned int indexNumber, unsigned int value);
    virtual unsigned short getIndex16(unsigned int indexNumber);
    virtual unsigned int getIndex32(unsigned int indexNumber);
    virtual unsigned int getIndex(unsigned int indexNumber);
    inline virtual void reset() {}
    inline virtual void cache() {}
};
}
}

#endif
