#ifndef DW4_GAME_BESAVEMEMORYOBJ_H
#define DW4_GAME_BESAVEMEMORYOBJ_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Memory for one image of the save file. 12 bytes. */
class beSaveMemoryObj : public igObject {
public:
    char *_mem;                                    /* +8 */
    IG_OBJECT_DEFINE(beSaveMemoryObj)
    static igMetaField *k_mem;
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    void allocate(int size, int alignment);
    void free();
};
}
}

#endif
