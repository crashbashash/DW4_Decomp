#ifndef DW4_CORE_IGNAMEDOBJECTINFO_H
#define DW4_CORE_IGNAMEDOBJECTINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Core {
/* An info over a plain list of named objects. 24 bytes. */
class igNamedObjectInfo : public igInfo {
public:
    igSmartPointer<igNamedObjectList> _objects;    /* +20 */
    IG_OBJECT_DEFINE(igNamedObjectInfo)
private:
    static igMetaField *k_objects;
public:
    virtual bool attemptResolve(igDirectory *parentDir, void *ref);
    virtual void *resolve(const char *key);
    inline igNamedObject *get(const char *objectName) { return (igNamedObject *)resolve(objectName); }
    inline igNamedObject *get(int index) const { return _objects->get(index); }
    inline int getCount() const { return _objects->getCount(); }
    inline void append(igNamedObject *object) { _objects->append(object); }
};
}
}

#endif
