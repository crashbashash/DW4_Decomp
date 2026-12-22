#ifndef DW4_BASE_IGLISTENERINTERFACE_H
#define DW4_BASE_IGLISTENERINTERFACE_H

#include "dw4/base/igInterface.h"
#include "dw4/base/igListenerListList.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Opt {
/* Which listeners there are for which object and which class. 48 bytes. */
class igListenerInterface : public igInterface {
public:
    igSmartPointer<igObjectList> _instances;       /* +32 */
    igSmartPointer<igListenerListList> _instancesListener; /* +36 */
    igSmartPointer<igMetaObjectList> _types;       /* +40 */
    igSmartPointer<igListenerListList> _typesListener; /* +44 */
    IG_OBJECT_DEFINE(igListenerInterface)
private:
    static igMetaField *k_instances;
public:
    static igMetaField *k_instancesListener;
    static igMetaField *k_types;
    static igMetaField *k_typesListener;
    virtual void userResetFields(bool resetPersistent);
};
}
}

#endif
