#ifndef DW4_CORE_IGMEMORYFILEENTRY_H
#define DW4_CORE_IGMEMORYFILEENTRY_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* The name, place and size of one file in memory. 20 bytes. */
class igMemoryFileEntry : public igNamedObject {
public:
    void *_buffer;                                 /* +12 */
    unsigned int _size;                            /* +16 */
    IG_OBJECT_DEFINE(igMemoryFileEntry)
private:
    static igMetaField *k_buffer;
    static igMetaField *k_size;
public:
    inline void setBuffer(void *bufferParam) { _buffer = bufferParam; }
    inline const void *getBuffer() const { return _buffer; }
    inline void setSize(unsigned int sizeParam) { _size = sizeParam; }
    inline unsigned int getSize() const { return _size; }
};
}
}

#endif
