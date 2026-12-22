#ifndef DW4_CORE_IGREFMETAFIELD_H
#define DW4_CORE_IGREFMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* The base of the fields that hold a pointer: to an object, to memory, to a string or to anything else. 56 bytes. */
class igRefMetaField : public igMetaField {
public:
    bool _construct;                               /* +52 */
    bool _destruct;                                /* +53 */
    char _pad54[2];
    IG_BOOTSTRAP_ABSTRACT_OBJECT_DEFINE(igRefMetaField)
    IG_METAFIELD_SETUP(igRefMetaField)
protected:
    static igMetaField *k_construct;
    static igMetaField *k_destruct;
public:
    inline void setConstruct(bool constructParam) { _construct = constructParam; }
    inline bool getConstruct() const { return _construct; }
    inline void setDestruct(bool destructParam) { _destruct = destructParam; }
    inline bool getDestruct() const { return _destruct; }
    inline void set(igObject *obj, void *val) const { *(void **)getWritableMemory(obj) = val; }
    inline void *get(const igObject *obj) const { return *(void *const *)getReadableMemory(obj); }
    virtual unsigned short computeSize();
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    virtual bool constructPerformsReset() const;
    virtual void commission(igObject *src);
    virtual void decommission(igObject *src);
    virtual int writeRawFieldMemory(const void *fieldMem, void *dstMem, igDirectory *dir, bool endianSwap) const;
    virtual int readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const;
    virtual igStringRef convertMemoryToString(const void *mem, int num, igDirectory *dir, const char *hdr, int fieldIndent);
    virtual int convertStringToMemory(const char *val, void *mem, int num, igDirectory *dir);
    virtual int compare(const igObject *obj1, const igObject *obj2) const;
    virtual int computeRequiredAlignment();
};
}
}

#endif
