#ifndef DW4_SCENEGRAPH_IGCOMPILEDTRANSFORM_H
#define DW4_SCENEGRAPH_IGCOMPILEDTRANSFORM_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringObj.h"
#include "dw4/scenegraph/igTransformSource.h"

struct igMatrix44f;

namespace Gap {
namespace Sg {
/* One transform of a compiled graph: its parent and where its matrix comes from. 36 bytes. */
class igCompiledTransform : public igObject {
public:
    int _parentIdx;                                /* +8 */
    igSmartPointer<igTransformSource> _source;     /* +12 */
    int _moIdx;                                    /* +16 */
    igMatrix44f *_invJoint;                        /* +20 */
    igSmartPointer<igStringObj> _name;             /* +24 */
    bool _isNode;                                  /* +28 */
    bool _isJointChainStart;                       /* +29 */
    char _pad30[2];
    int _boneIndex;                                /* +32 */
    IG_OBJECT_DEFINE(igCompiledTransform)
private:
    static igMetaField *k_parentIdx;
public:
    static igMetaField *k_source;
    static igMetaField *k_moIdx;
    static igMetaField *k_invJoint;
    static igMetaField *k_name;
    static igMetaField *k_isNode;
    static igMetaField *k_isJointChainStart;
    static igMetaField *k_boneIndex;
};
}
}

#endif
