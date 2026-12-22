#ifndef DW4_CORE_IGSTRUCTMETAFIELD_H
#define DW4_CORE_IGSTRUCTMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* A field with a structure that reflection does not describe; it can have a C++ constructor and destructor.
 * 64 bytes. */
class igStructMetaField : public igMetaField {
public:
    int _alignment;                                /* +52 */
    CppConstructorFunction *_cppConstructor;       /* +56 */
    CppDestructorFunction *_cppDestructor;         /* +60 */
    IG_OBJECT_DEFINE(igStructMetaField)
    IG_METAFIELD_SETUP(igStructMetaField)
private:
    static igUnsignedShortMetaField *k_size;
    static igMetaField *k_alignment;
    static igMetaField *k_cppConstructor;
    static igMetaField *k_cppDestructor;
public:
    inline void setAlignment(int alignmentParam) { _alignment = alignmentParam; }
    inline int getAlignment() const { return _alignment; }
    virtual unsigned short computeSize();
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    virtual void construct(igObject *src);
    virtual void destruct(igObject *src);
    virtual void resetByValue(igObject *src);
    virtual void resetByReference(igObject *src);
    virtual bool constructPerformsReset() const;
    virtual int computeRequiredAlignment();
};
}
}

#endif
