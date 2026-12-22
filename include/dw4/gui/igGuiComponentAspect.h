#ifndef DW4_GUI_IGGUICOMPONENTASPECT_H
#define DW4_GUI_IGGUICOMPONENTASPECT_H

#include "dw4/gui/igView.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec3f.h"

namespace Gap { namespace Gui { class igNotifyEvent; } }

namespace Gap {
namespace Gui {
/* What a component looks like. 40 bytes. */
class igGuiComponentAspect : public igView {
public:
    igGuiComponentNode *_node;                     /* +12 */
    igVec3f _minSize;                              /* +16 */
    igVec3f _maxSize;                              /* +28 */
    IG_ABSTRACT_OBJECT_DEFINE(igGuiComponentAspect)
protected:
    static igMetaField *k_node;
public:
    static igMetaField *k_minSize;
    static igMetaField *k_maxSize;
    inline void setNode(igGuiComponentNode *nodeParam) { _node = nodeParam; }
    inline igGuiComponentNode *getNode() const { return _node; }
    inline const igVec3f &getMinSize() { return _minSize; }
    inline const igVec3f &getMaxSize() { return _maxSize; }
protected:
    virtual void initialize() = 0;
public:
    virtual void uninitialize() = 0;
    virtual void modelChanged(const igNotifyEvent &event) = 0;
};
}
}

#endif
