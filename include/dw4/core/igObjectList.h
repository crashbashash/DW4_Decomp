#ifndef DW4_CORE_IGOBJECTLIST_H
#define DW4_CORE_IGOBJECTLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igObjectList : public Core::igTDataList<igObject *> {
public:
    IG_OBJECT_DEFINE(igObjectList)
private:
    static igMetaField *k_data;
    typedef igTDataList<igObject *> Parent;
public:
    inline igObject *get(int index) const { return ((igObject **)(void *)_data)[index]; }
    inline virtual void preWrite() { clean(); }
    inline virtual igMetaObject *getElementType() const { return igObject::getClassMeta(); }
    void append(igObject *object);
    inline void insert(int index, igObject *object) { igObject::ref(object); Parent::insert(index, object); }
    void concatenate(const igObjectList *list);
    inline void insert(int index, int numObjects, igObject **objects) {
        refObjects(0, numObjects, objects);
        Parent::insert(index, numObjects, objects);
    }
    inline void refObjects(int start, int num, igObject **objects) {
        const int end = start + num;
        for (int i = start; i < end; i++) igObject::ref(objects[i]);
    }
    inline void set(int index, igObject *object) { igObject::ref(object); igObject::release(get(index)); Parent::set(index, object); }
    void setAll(igObject *object);
    igObject *search(igStringMetaField *field, const char *name) const;
    igObject *search(igObjectRefMetaField *field, const igObject *obj) const;
    void bubbleSort(igRefMetaField *field);
    igObject *sortedSearch(const igRefMetaField *field, const void *val) const;
    int fastBinaryFind(const igRefMetaField *field, const void *val) const;
    inline int sortedFind(const igObject *value, igCompareFunction *compare) const { return Parent::sortedFind((igObject *const &)value, compare); }
    inline int sortedAdd(igObject *object, igCompareFunction *compare) {
        igObject::ref(object);
        return Parent::sortedAdd(object, compare);
    }
    inline int find(const igObject *obj, int startIndex) const { return Parent::find((igObject *const &)obj, startIndex); }
    inline int sortedFind(const igObject *obj) const { return Parent::sortedFind((igObject *const &)obj); }
    inline int sortedAdd(igObject *object) { igObject::ref(object); return Parent::sortedAdd(object); }
    igResult removeByValue(const igObject *obj, int startIndex);
    int removeAllByValue(const igObject *obj, int startIndex);
    int appendUnique(igObject *obj);
    void setCount(int newCount);
    void clearAll();
    inline void remove(int index) { igObject::release(get(index)); Parent::remove(index); ((igObject **)_data)[_count] = 0; }
    inline void removeAll() { releaseObjects(0, _count); clearPointers(0, _count); _count = 0; }
private:
    inline void releaseObjects(int start, int num) {
        const int end = start + num;
        for (int i = start; i < end; i++) igObject::release(((igObject **)_data)[i]);
    }
    inline void clearPointers(int start, int num) {
        const int end = start + num;
        for (int i = start; i < end; i++) ((igObject **)_data)[i] = 0;
    }
};
}
}

#endif
