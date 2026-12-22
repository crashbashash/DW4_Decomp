#ifndef DW4_ATTRS_IGATTRPOOL_H
#define DW4_ATTRS_IGATTRPOOL_H

#include "dw4/core/igObject.h"
#include "dw4/attrs/igAttrListList.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Attrs {
/* One shared copy for all attributes that are alike. 20 bytes. */
class igAttrPool : public igObject {
public:
    igSmartPointer<igMetaObjectList> _metaList;    /* +8 */
    igSmartPointer<igMetaObjectList> _nonSharableMetaList; /* +12 */
    igSmartPointer<igAttrListList> _attributeList; /* +16 */
    IG_OBJECT_DEFINE(igAttrPool)
private:
    static igMetaField *k_metaList;
    static igMetaField *k_nonSharableMetaList;
    static igMetaField *k_attributeList;
public:
    igSmartPointer<igAttr> getSharedAttr(igSmartPointer<igAttr> attribute);
    void addNonSharableType(igMetaObject *meta);
    static igAttrPool *getStaticAttrPool();
    static void userUnregister();
    static void userRegister();
    virtual void userResetFields(bool resetPersistent);
private:
    static void arkRegisterUser();
    static void _classDestructor();
};
}
}

#endif
