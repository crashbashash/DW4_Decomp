#ifndef DW4_GAME_BESHADOW01INFO_H
#define DW4_GAME_BESHADOW01INFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igNode.h"
#include "dw4/scenegraph/igProjectiveShadowShader.h"

namespace Gap {
namespace Bec {
/* 40 bytes */
class beShadow01Info : public beBaseInfo {
public:
    igSmartPointer<igNode> _receiverNode;          /* +28 */
    igSmartPointer<igNode> _casterNode;            /* +32 */
    igSmartPointer<igProjectiveShadowShader> _projShadowShader; /* +36 */
    IG_OBJECT_DEFINE(beShadow01Info)
    static igMetaField *k_receiverNode;
    static igMetaField *k_casterNode;
    static igMetaField *k_projShadowShader;
};
}
}

#endif
