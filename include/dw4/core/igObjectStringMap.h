#ifndef DW4_CORE_IGOBJECTSTRINGMAP_H
#define DW4_CORE_IGOBJECTSTRINGMAP_H

#include "dw4/core/igObject.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Core {
/* 16 bytes */
class igObjectStringMap : public igObject {
public:
    igSmartPointer<igNamedObjectList> _names;      /* +8 */
    igSmartPointer<igObjectList> _data;            /* +12 */
    IG_OBJECT_DEFINE(igObjectStringMap)
private:
    static igMetaField *k_names;
public:
    static igMetaField *k_data;
    igObject *findObject(const char *name) const;
    int find(const char *name) const;
    void addObject(const char *name, igObject *object);
    void removeAll();
    void removeByIndex(int index);
    int getCount() const;
    igObject *getObject(int index);
    const char *getObjectName(int index);
    inline const igObjectList *getDataList() const { return _data; }
    inline const igNamedObjectList *getNamedObjectList() const { return _names; }
};
}
}

#endif
