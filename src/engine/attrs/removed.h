#ifndef DW4_ATTRS_REMOVED_H
#define DW4_ATTRS_REMOVED_H

#include "dw4/attrs/igGeometryAttr.h"
#include "dw4/attrs/igGeometryAttr2.h"
#include "dw4/attrs/igTextureList.h"
#include "dw4/attrs/igVertexBlendMatrixAttr.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igInfo.h"
#include "dw4/core/igPointerList.h"
#include "dw4/core/igTObjectList.h"
#include "dw4/gfx/igPointSpriteExt.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/maths/igVec3fList.h"

/* Classes the original library has and the game does not use, so that the original's linker left them out: no byte of them is
 * in the game. They are known from the trace they leave: the compiler writes a function that several files share, such as
 * igSmartPointer<igVertexArray>'s destructor, where the library first needs it, and the original has these functions in places
 * where nothing that is left needs them.
 *
 * The game's GameCube version, whose linker removed less, registers the same classes in the same order, with these fields and
 * bases, and every trace stands exactly where one of them needs it. The few functions with a body here (igSpriteAttr.inc,
 * igPointSpriteSizeAttr.inc, igScissorTypeAttr.inc, igMorphedGeometryAttr.inc, igGeometryAttr2.inc) do what they do there.
 *
 * Each class has here only what leaves the trace, and what that needs. More were left out than are written down: those that
 * leave no trace. */
namespace Gap {
namespace Attrs {

/* Trace: igStringRef's destructor. */
class igVertexShaderAttr : public igVisualAttribute {
public:
    void *_binaryDefinition;                       /* +12 */
    igStringRef _textDefinition;                   /* +16 */
    igStringRef _entryPoint;                       /* +20 */
    igStringRef _profile;                          /* +24 */
    IG_OBJECT_DEFINE(igVertexShaderAttr)
};

/* Trace: igObjectList's getClassMeta. */
class igVertexBlendMatrixAttrList : public Core::igTObjectList<igVertexBlendMatrixAttr> {
public:
    IG_OBJECT_DEFINE(igVertexBlendMatrixAttrList)
};

/* Trace: the destructors of its field and of its bases, and igInfo's getClassMeta. */
class igTextureInfo : public igInfo {
public:
    igSmartPointer<igTextureList> _textureList;    /* +20 */
    IG_OBJECT_DEFINE(igTextureInfo)
};

/* Trace: the destructor of the pointer to its vertex array, and igPointSpriteExt's setSpriteSizeSpace. */
class igSpriteAttr : public igVisualAttribute {
public:
    int _spriteType;                               /* +12 */
    int _numPrims;                                 /* +16 */
    int _offset;                                   /* +20 */
    igSmartPointer<igVertexArray> _vertexArray;    /* +24 */
    IG_GFX_SPRITE_SIZE_SPACE _spriteSpace;         /* +28 */
    static igPointSpriteExt *_extension;           /* our name */
    IG_OBJECT_DEFINE(igSpriteAttr)
    virtual void apply(igVisualContext *vc);
};

/* Trace: igVisualContext's getScissorType. */
class igScissorTypeAttr : public igVisualAttribute {
public:
    IG_GFX_SCISSOR_TYPE _type;                     /* +12 */
    IG_OBJECT_DEFINE(igScissorTypeAttr)
    virtual void synchronizeDefault(igVisualContext *vc);
};

/* Trace: igPointSpriteExt's setSpriteSize. */
class igPointSpriteSizeAttr : public igVisualAttribute {
public:
    float _size;                                   /* +12 */
    static igPointSpriteExt *_extension;           /* our name */
    IG_OBJECT_DEFINE(igPointSpriteSizeAttr)
    virtual void apply(igVisualContext *vc);
};

/* What moves the vertices of igMorphedGeometryAttr. Trace: igObject's getClassMeta. */
class igMorphData : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igMorphData)
    virtual void morph(igVertexArray *vertices) = 0; /* our name */
};

class igMorphDataList : public Core::igTObjectList<igMorphData> {
public:
    IG_OBJECT_DEFINE(igMorphDataList)
};

/* Trace: igVec3fList's getMeta, getElementSize and clean. */
class igVec3fAlignedList : public igVec3fList {
public:
    IG_OBJECT_DEFINE(igVec3fAlignedList)
};

/* Trace: the destructors of the pointers to its two last fields. The trace has them in this order, the GameCube version the
 * other way round. */
class igVector3MorphData : public igMorphData {
public:
    igSmartPointer<igVec3fAlignedList> _base;
    igSmartPointer<igFloatList> _activeCoeff;
    igSmartPointer<igPointerList> _activeTargets;
    IG_OBJECT_DEFINE(igVector3MorphData)
    virtual void morph(igVertexArray *vertices);
};

/* Trace: the destructor of the pointer to its geometry, and igVertexArray's setUsageFlags. */
class igMorphedGeometryAttr : public igVisualAttribute {
public:
    igSmartPointer<igGeometryAttr> _geometry;      /* +12 */
    igSmartPointer<igMorphDataList> _morphList;    /* +16 */
    IG_OBJECT_DEFINE(igMorphedGeometryAttr)
    virtual void apply(igVisualContext *vc);
};
}
}

#endif
