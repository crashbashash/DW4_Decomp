#ifndef DW4_SCENEGRAPH_IGATTRSTACK_H
#define DW4_SCENEGRAPH_IGATTRSTACK_H

#include "dw4/datapump/igNonRefCountedObjectStack.h"
#include "dw4/attrs/igAttr.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Sg {
/* The attributes of one class in force during a traversal, the innermost on top. 52 bytes. */
class igAttrStack : public igNonRefCountedObjectStack {
public:
    igSmartPointer<igAttr> _default;               /* +20 */
    int _cachedOverride;                           /* +24 */
    int _popProc;                                  /* +28 */
    bool _hasChangedFromLastIncrementalFlush;      /* +32 */
    char _pad33[3];
    igAttr *_lastIncrementalFlushedAttr;           /* +36 */
    bool _hasChangedFromRoot;                      /* +40 */
    char _pad41[3];
    igAttr *_lastFlushedAttr;                      /* +44 */
    igRenderPackage *_cachedRenderPackage;         /* +48 */
    IG_OBJECT_DEFINE(igAttrStack)
    static igMetaField *k_default;
    static igMetaField *k_cachedOverride;
    static igMetaField *k_popProc;
    static igMetaField *k_hasChangedFromLastIncrementalFlush;
    static igMetaField *k_lastIncrementalFlushedAttr;
    static igMetaField *k_hasChangedFromRoot;
    static igMetaField *k_lastFlushedAttr;
    static igMetaField *k_cachedRenderPackage;
    inline igAttr *getTop() const { const int last = _count - 1; igAttr **data = (igAttr **)_data; return data[last]; }
    void customReset();
    inline bool isEmpty() const { return _count == 0; }
    inline igAttr *getTopOrDefault() const {
        if (_cachedOverride >= 0) return ((igAttr **)_data)[_cachedOverride];
        if (!isEmpty()) return getTop();
        return _default;
    }
    inline int pushItem(igObject *const &item) { const int count = (const int &)_count; if (count < _capacity) { _count++; } else { resizeAndSetCount(count + 1, sizeof(igObject *)); } ((igObject **)_data)[count] = item; return count; } /* our name */
    inline int push(const igAttr *object) { return pushItem((igObject *const &)object); }
    inline void pop() { _count--; }
    inline void pushOverride(const igAttr *override) { if (_cachedOverride < 0) { _cachedOverride = _count; } push(override); }
    inline void popOverride() { pop(); if (_count == _cachedOverride) { _cachedOverride = -1; } }
};
}
}

#endif
