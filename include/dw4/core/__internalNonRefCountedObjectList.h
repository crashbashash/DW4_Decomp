#ifndef DW4_CORE___INTERNALNONREFCOUNTEDOBJECTLIST_H
#define DW4_CORE___INTERNALNONREFCOUNTEDOBJECTLIST_H

#include "dw4/core/igObject.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* The object list that metaobjects use themselves, since it is there before the reflected lists are. 16 bytes. */
class __internalNonRefCountedObjectList : public igObject {
public:
    igObject **_data;                              /* +8 */
    int _count;                                    /* +12 */
    IG_BOOTSTRAP_OBJECT_DEFINE(__internalNonRefCountedObjectList)
private:
    static igMetaField *k_data;
    static igMetaField *k_count;
public:
    inline int getCapacity() const { return (int)(_data == 0 ? 0 : ((Gap::igMemoryRef)_data)->getSize() / sizeof(igObject *)); }
    inline const igObject **asArray() const { return (const igObject **)_data; }
    inline igObject **asArray() { return _data; }
    virtual void clean();
    void setCount(int cnt);
    void setCapacity(int capacity);
    int append(igObject *obj);
    void insert(int index, igObject *obj);
    int remove(int index);
    void set(int index, igObject *obj);
    inline igObject *get(int index) const { return (igObject *)asArray()[index]; }
    igObject *search(igStringMetaField *field, const char *name) const;
    int find(const igObject *obj) const;
    inline int findAndRemove(igObject *obj) { return remove(find(obj)); }
    inline igMetaObject *getMetaObject(int index) const { return (igMetaObject *)asArray()[index]; }
    inline igMetaObject *fastGetMetaObject(int index) { return (igMetaObject *)asArray()[index]; }
    inline int getCount() const { return _count; }
    inline void *getClassStorage() const { return (void *)this; }
};
}
}

#endif
