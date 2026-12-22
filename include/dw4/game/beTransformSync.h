#ifndef DW4_GAME_BETRANSFORMSYNC_H
#define DW4_GAME_BETRANSFORMSYNC_H

#include "dw4/scenegraph/igTransform.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igTransformList.h"

struct igMatrix44f;

namespace Gap {
namespace Bec {
/* A node that gives its place to other nodes too. 112 bytes. */
class beTransformSync : public igTransform {
public:
    igSmartPointer<igTransformList> _syncTransformList; /* +108 */
    IG_OBJECT_DEFINE(beTransformSync)
    static igMetaField *k_syncTransformList;
    virtual void setMatrix(const igMatrix44f *matrix);
};
}
}

#endif
