#include "dw4/core/igMetaObject.h"

/* The object when it is an igAttr, otherwise none. */
static inline igObject *asAttr(igObject *object) {
    if (object != 0 && object->isOfType(igAttr::getClassMeta()) != 0) {
        return object;
    }
    return 0;
}

namespace Gap {
namespace Attrs {

/* createDefault: instantiate `meta`, and when it is an igAttr seed it from the managed context. */
igSmartPointer<igAttr> igVisualContextAttrDefaultManager::createDefaultAttr(igMetaObject *meta, int unitID) const
{
    if (meta == 0 || _visualContext == 0) {
        return igSmartPointer<igAttr>(0, kRetainReference);
    }
    igObjectPointer created = meta->createInstanceRef(getMemoryPool());
    igSmartPointer<igAttr> attr(igAttr::dynamicCast(created.get()), kRetainReference);
    if (attr != 0) {
        attr.get()->setUnitID(unitID);
        attr.get()->synchronizeDefault(_visualContext);
    }
    return attr;
}
}
}
