#ifndef DW4_CORE_IGSTRINGREFLIST_H
#define DW4_CORE_IGSTRINGREFLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igStringRefList : public Core::igTDataList<igStringRef> {
public:
    IG_OBJECT_DEFINE(igStringRefList)
private:
    static igMetaField *k_data;
    typedef igTDataList<igStringRef> Parent;
    inline void releaseStrings(int start, int num) {
        const int end = start + num;
        for (int i = start; i < end; i++) ((igStringRef *)_data)[i] = (const char *)0;
    }
public:
    void setCount(int newCount);
    inline void removeAll() { releaseStrings(0, _count); _count = 0; }
    virtual void releaseDefaults();
    inline virtual void preWrite() { clean(); }
    inline virtual void clean() { setCapacityToCount(); }
    inline igStringRef get(int index) const { return ((igStringRef *)_data)[index]; }
    inline igStringRef getFirst() const { return ((igStringRef *)_data)[0]; }
    inline void append(igStringRef string) { const int count = _count; setCount(count + 1); ((igStringRef *)_data)[count] = string; }
    inline int find(igStringRef string, int startIndex = 0) const { return Parent::find(string, startIndex); }
    inline void remove(int index) { get(index).release(); Parent::remove(index); ((char **)_data)[_count] = 0; }
    inline void removeFirst() { remove(0); }
    inline int sortedFind(igStringRef string) const { return Parent::sortedFind(string); }
    inline int sortedAdd(igStringRef string) { retainString(string.p); return Parent::sortedAdd(string); }
};
}
}

#endif
