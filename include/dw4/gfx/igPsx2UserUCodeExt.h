#ifndef DW4_GFX_IGPSX2USERUCODEEXT_H
#define DW4_GFX_IGPSX2USERUCODEEXT_H

#include "dw4/gfx/igUserUCodeExt.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Gfx {
/* 36 bytes */
class igPsx2UserUCodeExt : public igUserUCodeExt {
public:
    igPsx2VisualContext *_context;                 /* +20 */
    igSmartPointer<igIntMetaField> _currentDListHandle; /* +24 */
    igSmartPointer<igRawRefMetaField> _pDLists;    /* +28 */
    bool _bCompiling;                              /* +32 */
    char _pad33[3];
    IG_OBJECT_DEFINE(igPsx2UserUCodeExt)
protected:
    static igMetaField *k_context;
    static igMetaField *k_currentDListHandle;
    static igMetaField *k_pDLists;
    static igMetaField *k_bCompiling;
public:
    virtual void setContext(igContext *context);
};
}
}

#endif
