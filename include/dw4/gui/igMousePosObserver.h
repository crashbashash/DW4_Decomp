#ifndef DW4_GUI_IGMOUSEPOSOBSERVER_H
#define DW4_GUI_IGMOUSEPOSOBSERVER_H

#include "dw4/gui/igGuiSystemModel.h"
#include "dw4/gui/igView.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igRay.h"
#include "dw4/scenegraph/igGraphPath.h"
#include "dw4/scenegraph/igIntersectTraversal.h"
#include "dw4/scenegraph/igSg.h"

class igHit;
namespace Gap { namespace Gui { class igNotifyEvent; } }

namespace Gap {
namespace Gui {
/* Finds the component under the mouse, by a ray into the scene. 100 bytes. */
class igMousePosObserver : public igView {
public:
    igGuiSystem *_guiSystem;                       /* +12 */
    igSmartPointer<igIntersectTraversal> _intersectTraversal; /* +16 */
    igSmartPointer<igRay> _ray;                    /* +20 */
    float _impactLength;                           /* +24 */
    bool _hit;                                     /* +28 */
    char _pad29[3];
    igSmartPointer<igGraphPath> _hitPath;          /* +32 */
    igMatrix44f _inverseProjectionMatrix;          /* +36 */
    IG_OBJECT_DEFINE(igMousePosObserver)
private:
    static igMetaField *k_guiSystem;
public:
    static igMetaField *k_intersectTraversal;
    static igMetaField *k_ray;
    static igMetaField *k_impactLength;
    static igMetaField *k_hit;
    static igMetaField *k_hitPath;
    static igMetaField *k_inverseProjectionMatrix;
    inline void setGuiSystem(igGuiSystem *guiSystemParam) { _guiSystem = guiSystemParam; }
    virtual int isCompatible(igModel *model) { return model->isOfType(igGuiSystemModel::getClassTypeSafe()); }
    virtual void userResetFields(bool resetPersistent);
    void hit(igHit *hit);
    static Gap::Sg::IG_TRAVERSAL_RETURN hitFunction(igTraversal *traversal, igNode *node, igHit *hit); /* our name */
protected:
    virtual void notify(const igNotifyEvent &event);
private:
    void setComponentUnderCursor(igGuiSystemModel *model);
};
}
}

#endif
