#ifndef DW4_GUI_IGGUICOMPONENTMODEL_H
#define DW4_GUI_IGGUICOMPONENTMODEL_H

#include "dw4/gui/igModel.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Gui {
/* The state of a component: enabled, focused, pressed, its size. 36 bytes. */
class igGuiComponentModel : public igModel {
public:
    bool _enabled;                                 /* +12 */
    bool _hasFocus;                                /* +13 */
    bool _mouseOver;                               /* +14 */
    bool _pushed;                                  /* +15 */
    igVec3f _size;                                 /* +16 */
    bool _childHasFocus;                           /* +28 */
    char _pad29[3];
    igGuiComponent *_component;                    /* +32 */
    IG_OBJECT_DEFINE(igGuiComponentModel)
    static igMetaField *k_enabled;
    static igMetaField *k_hasFocus;
    static igMetaField *k_mouseOver;
    static igMetaField *k_pushed;
    static igMetaField *k_size;
    static igMetaField *k_childHasFocus;
protected:
    static igMetaField *k_component;
public:
    inline void setComponent(igGuiComponent *componentParam) { _component = componentParam; }
    inline igGuiComponent *getComponent() const { return _component; }
    inline bool getEnabled() const { return _enabled; }
    inline bool getHasFocus() const { return _hasFocus; }
    inline bool getMouseOver() const { return _mouseOver; }
    inline bool getPushed() const { return _pushed; }
    inline bool getChildHasFocus() const { return _childHasFocus; }
    void setHasFocus(bool hasFocus);
    void setChildHasFocus(bool hasFocus);
    void setMouseOver(bool mouseOver);
    void setPushed(bool pushed);
};
}
}

#endif
