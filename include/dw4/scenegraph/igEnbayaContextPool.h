#ifndef DW4_SCENEGRAPH_IGENBAYACONTEXTPOOL_H
#define DW4_SCENEGRAPH_IGENBAYACONTEXTPOOL_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igPointerList.h"
#include "dw4/core/igPointerListList.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igUnsignedIntList.h"

class PgAnimationContextImp;

namespace Gap {
namespace Sg {
/* Enbaya decoders kept ready for the animations that start, by their number of bones. 20 bytes. */
class igEnbayaContextPool : public igObject {
public:
    igSmartPointer<igPointerListList> _poolList;   /* +8 */
    igSmartPointer<igUnsignedIntList> _boneCountList; /* +12 */
    igSmartPointer<igUnsignedIntList> _freeIndexList; /* +16 */
    IG_OBJECT_DEFINE(igEnbayaContextPool)
protected:
    inline igPointerList *getPool(int poolIndex) const { return (igPointerList *)((igObjectList *)_poolList.get())->get(poolIndex); } /* our name */
public:
    static igMetaField *k_poolList;
    static igMetaField *k_boneCountList;
    static igMetaField *k_freeIndexList;
    virtual void userResetFields(bool resetPersistent);
    virtual void userDeallocateFields();
    PgAnimationContextImp *allocate(unsigned int boneCount);
    void deallocate(PgAnimationContextImp *context, unsigned int boneCount);
    void setCapacity(unsigned int boneCount, unsigned int capacity);
    void appendPool(unsigned int boneCount);
protected:
    void setPoolCapacity(igPointerList *pool, unsigned int boneCount, unsigned int capacity);
public:
    inline int getPoolIndex(unsigned int boneCount) { return _boneCountList->find(boneCount); }
};
}
}

#endif
