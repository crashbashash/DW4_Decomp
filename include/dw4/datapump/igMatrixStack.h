#ifndef DW4_DATAPUMP_IGMATRIXSTACK_H
#define DW4_DATAPUMP_IGMATRIXSTACK_H

#include "dw4/datapump/igTDataStack.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Utils {
/* A stack of matrices whose top is multiplied from the left or from the right. 20 bytes. */
class igMatrixStack : public Utils::igTDataStack<igMatrix44f> {
public:
    IG_OBJECT_DEFINE(igMatrixStack)
private:
    static igMetaField *k_data;
    typedef igTDataStack<igMatrix44f> Parent;
public:
    int pushPreMultiply(const igMatrix44f &matrix);
    int pushPostMultiply(const igMatrix44f &matrix);
    void preMultiply(const igMatrix44f &matrix);
    void postMultiply(const igMatrix44f &matrix);
    inline int push() {
        if (getCount() == 0) return 0;
        const int count = _count;
        if (count < _capacity) {
            _count = getCount() + 1;
        } else {
            Parent::resizeAndSetCount(count + 1, sizeof(igMatrix44f));
        }
        ((igMatrix44f *)_data)[count] = ((igMatrix44f *)_data)[count - 1];
        return count;
    }
    inline int push(const igMatrix44f &matrix) { return Parent::push(matrix); }
};
}
}

#endif
