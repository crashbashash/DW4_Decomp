#ifndef DW4_SCENEGRAPH_IGTRANSFORM_H
#define DW4_SCENEGRAPH_IGTRANSFORM_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/scenegraph/igTransformSource.h"

namespace Gap {
namespace Sg {
/* A group that moves what is below it, by a matrix or by an animation. It can move texture coordinates instead.
 * 108 bytes. */
class igTransform : public igGroup {
public:
    enum TARGET { MODEL_VIEW_MATRIX, VERTEX_BLEND_MATRIX_0, VERTEX_BLEND_MATRIX_1, VERTEX_BLEND_MATRIX_2, VERTEX_BLEND_MATRIX_3, VERTEX_BLEND_MATRIX_4, VERTEX_BLEND_MATRIX_5, VERTEX_BLEND_MATRIX_6, VERTEX_BLEND_MATRIX_7, TEXTURE_MATRIX_0, TEXTURE_MATRIX = TEXTURE_MATRIX_0, TEXTURE_MATRIX_1, TEXTURE_MATRIX_2, TEXTURE_MATRIX_3, TEXTURE_MATRIX_4, TEXTURE_MATRIX_5, TEXTURE_MATRIX_6, TEXTURE_MATRIX_7 };
    igMatrix44f _m;                                /* +32 */
    int _target;                                   /* +96 */
    igSmartPointer<igVisualAttribute> _mvm;        /* +100 */
    igSmartPointer<igTransformSource> _transformInput; /* +104 */
    IG_OBJECT_DEFINE(igTransform)
private:
    static igMetaField *k_m;
public:
    static igMetaField *k_target;
    static igMetaField *k_mvm;
protected:
    static igMetaField *k_transformInput;
public:
    virtual void userInstantiate(bool fromPersistentObject);
    inline virtual void setMatrix(const igMatrix44f *matrix) { _m = *matrix; }
    inline igMatrix44f *getMatrix() { return &_m; }
    inline const igMatrix44f *getMatrix() const { return &_m; }
    inline virtual void setTarget(int tgt) { _target = tgt; }
    inline int getTarget() const { return _target; }
    inline void setTransformSource(igTransformSource *transformInput) { _transformInput = transformInput; }
    inline igTransformSource *getTransformSource() { return _transformInput; }
    inline const igTransformSource *getTransformSource() const { return _transformInput; }
    inline virtual void update(long long time) {
        if (_transformInput != 0) {
            _transformInput->getMatrix(_m, time);
        }
    }
    virtual bool isTransformable() const;
    virtual void transform(const igMatrix44f &matrix);
    virtual void reset();
    virtual unsigned int getInherantFlags();
};
}
}

#endif
