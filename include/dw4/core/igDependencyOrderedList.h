#ifndef DW4_CORE_IGDEPENDENCYORDEREDLIST_H
#define DW4_CORE_IGDEPENDENCYORDEREDLIST_H

#include "dw4/core/igObject.h"
#include "dw4/core/igDependencyList.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igPointerList.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRefList.h"

namespace Gap {
namespace Core {
/* A list whose order fulfils rules of the form "this one before that one". 28 bytes. */
class igDependencyOrderedList : public igObject {
public:
    igSmartPointer<igObjectList> _objectList;      /* +8 */
    igSmartPointer<igDependencyList> _dependencies; /* +12 */
    igSmartPointer<igPointerList> _order;          /* +16 */
    igSmartPointer<igStringRefList> _checkPoints;  /* +20 */
    bool _hasCircularDependencies;                 /* +24 */
    char _pad25[3];
    IG_OBJECT_DEFINE(igDependencyOrderedList)
private:
    static igMetaField *k_objectList;
public:
    static igMetaField *k_dependencies;
    static igMetaField *k_order;
    static igMetaField *k_checkPoints;
    static igMetaField *k_hasCircularDependencies;
    inline bool getHasCircularDependencies() const { return _hasCircularDependencies; }
    inline unsigned int getCount() const { return (unsigned int)_objectList->getCount(); }
    inline igObject *get(unsigned int index) const { return _objectList->get((int)index); }
    inline void append(igObject *object) { internalAppend(object, false); }
    inline void appendUnique(igObject *object) { internalAppend(object, true); }
    igResult remove(igObject *object);
    void removeAll();
    inline int find(igObject *object) const { return _objectList->find(object, 0); }
    void appendCheckPoint(const char *name);
    void appendDependency(const void *before, const void *after);
    igResult removeDependency(const void *before, const void *after);
    void removeAllDependencies(const void *object);
private:
    void computeOrder();
public:
    void reOrderObjects();
    void internalAppend(igObject *object, bool unique);
};
}
}

#endif
