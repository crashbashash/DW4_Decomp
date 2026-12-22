#ifndef DW4_GAME_BESAVEDATADELIVER_H
#define DW4_GAME_BESAVEDATADELIVER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A block of save data and its size. 16 bytes. */
class beSaveDataDeliver : public igObject {
public:
    char *_data;                                   /* +8 */
    int _size;                                     /* +12 */
    IG_OBJECT_DEFINE(beSaveDataDeliver)
private:
    static igMetaField *k_size;
public:
    static igMetaField *k_data;
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    void allocateData(int size);
    void freeData();
};
}
}

#endif
