#ifndef DW4_VIEWER_IGVIEWERGUIFACTORY_H
#define DW4_VIEWER_IGVIEWERGUIFACTORY_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igBasicColorChanger.h"
#include "dw4/gui/igBitmapFont.h"
#include "dw4/gui/igOnOffColorChanger.h"
#include "dw4/viewer/igViewerFunction.h"

namespace Gap {
namespace Viewer {
/* Makes the parts of the viewer's menus in one set of colours. 40 bytes. */
class igViewerGuiFactory : public igObject {
public:
    enum CURSOR { NORMAL_CURSOR, PICK_CURSOR };
    igSmartPointer<igBasicColorChanger> _menuBackColor; /* +8 */
    igSmartPointer<igBasicColorChanger> _menuItemForeColor; /* +12 */
    igSmartPointer<igOnOffColorChanger> _menuMarkColor; /* +16 */
    igSmartPointer<igBasicColorChanger> _iconBackColor; /* +20 */
    igSmartPointer<igOnOffColorChanger> _bigIconColor; /* +24 */
    igSmartPointer<igOnOffColorChanger> _bigIconHighlightColor; /* +28 */
    igSmartPointer<igOnOffColorChanger> _smallIconOnOffColor; /* +32 */
    igSmartPointer<igBitmapFont> _font;            /* +36 */
    IG_OBJECT_DEFINE(igViewerGuiFactory)
    static igMetaField *k_menuBackColor;
    static igMetaField *k_menuItemForeColor;
    static igMetaField *k_menuMarkColor;
    static igMetaField *k_iconBackColor;
    static igMetaField *k_bigIconColor;
    static igMetaField *k_bigIconHighlightColor;
    static igMetaField *k_smallIconOnOffColor;
    static igMetaField *k_font;
    virtual void userResetFields(bool resetPersistent);
    igSmartPointer<igViewerAction> createAction(igViewerSceneInfoManager *app, igViewerFunction function);
    igSmartPointer<igMouseCursor> createCursor(CURSOR cursor);
};
}
}

#endif
