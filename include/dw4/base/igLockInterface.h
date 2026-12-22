#ifndef DW4_BASE_IGLOCKINTERFACE_H
#define DW4_BASE_IGLOCKINTERFACE_H

#include "dw4/base/igInterface.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igObjectListList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRefList.h"

namespace Gap {
namespace Opt {
/* Asks every kind of lock whether an object is locked. 44 bytes. */
class igLockInterface : public igInterface {
public:
    igSmartPointer<igStringRefList> _objectCacheNames; /* +32 */
    igSmartPointer<igBoolList> _objectCacheValids; /* +36 */
    igSmartPointer<igObjectListList> _objectCacheLists; /* +40 */
    IG_OBJECT_DEFINE(igLockInterface)
private:
    static igMetaField *k_objectCacheNames;
public:
    static igMetaField *k_objectCacheValids;
    static igMetaField *k_objectCacheLists;
    virtual bool isLocked(igObject *instance);
};
}
}

#endif
