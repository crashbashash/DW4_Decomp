#ifndef DW4_GAME_BELOA_H
#define DW4_GAME_BELOA_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/attrs/igAttrList.h"
#include "dw4/attrs/igBlendFunctionAttr.h"
#include "dw4/attrs/igBlendStateAttr.h"
#include "dw4/attrs/igColorAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/scenegraph/igSg.h"

namespace Gap {
namespace Bec {
/* Makes its children transparent while the camera is near them, and fades them in again afterwards. 96 bytes. */
class beLOA : public igGroup {
public:
    float _range;                                  /* +32 */
    float _maxAlpha;                               /* +36 */
    float _addAlpha;                               /* +40 */
    char _pad44[4];
    long long _oldTime;                            /* +48 */
    int _status;                                   /* +56 */
    igVec4f _color;                                /* +60 */
    igSmartPointer<igAttrList> _overrideAttrList;  /* +76 */
    igSmartPointer<igBlendStateAttr> _blendStateAttr; /* +80 */
    igSmartPointer<igBlendFunctionAttr> _blendFunctionAttr; /* +84 */
    igSmartPointer<igColorAttr> _colorAttr;        /* +88 */
    char _pad92[4];
    IG_OBJECT_DEFINE(beLOA)
    static igMetaField *k_range;
    static igMetaField *k_maxAlpha;
    static igMetaField *k_addAlpha;
    static igMetaField *k_oldTime;
    static igMetaField *k_status;
    static igMetaField *k_color;
    static igMetaField *k_overrideAttrList;
    static igMetaField *k_blendStateAttr;
    static igMetaField *k_blendFunctionAttr;
    static igMetaField *k_colorAttr;
    Gap::Sg::IG_TRAVERSAL_RETURN traverse(igCommonTraversal *traversal);
    static void userRegister();
private:
    static Gap::Sg::IG_TRAVERSAL_RETURN traversalFunction(igTraversal *traversal, igObject *node);
public:
    static void arkRegisterUser();
};
}
}

#endif
