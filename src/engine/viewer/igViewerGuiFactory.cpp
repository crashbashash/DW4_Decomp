#include "dw4/gui/igMouseCursor.h"
#include "dw4/viewer/igViewerAction.h"
#include "dw4/viewer/igViewerGuiFactory.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/viewer/igViewerUIElements.h"

namespace Gap {
namespace Viewer {

static igViewerUIElements elements;

igSmartPointer<igViewerAction> igViewerGuiFactory::createAction(igViewerSceneInfoManager *app, igViewerFunction function)
{
    igSmartPointer<igViewerAction> action;
    action = igViewerAction::_instantiateRef();
    action->_ref = app;
    action->_function = function;
    return action;
}

igSmartPointer<igMouseCursor> igViewerGuiFactory::createCursor(CURSOR cursor)
{
    return 0;
}

/* The default colour of each state (highlighted, on, disabled) of every colour changer the factory hands out. */
void igViewerGuiFactory::userResetFields(bool resetPersistent)
{
    _menuBackColor->setColor(0, 0, 0, elements.BackgroundColor);
    _menuBackColor->setColor(0, 1, 0, elements.BackgroundColor);
    _menuBackColor->setColor(1, 0, 0, elements.ActiveBackgroundColor);
    _menuBackColor->setColor(1, 1, 0, elements.ActiveBackgroundColor);
    _menuBackColor->setColor(0, 0, 1, elements.BackgroundColor);
    _menuItemForeColor->setColor(0, 0, 0, elements.NormalForegroundColor);
    _menuItemForeColor->setColor(0, 1, 0, elements.NormalForegroundColor);
    _menuItemForeColor->setColor(1, 0, 0, elements.ActiveForegroundColor);
    _menuItemForeColor->setColor(1, 1, 0, elements.SelectedForegroundColor);
    _menuItemForeColor->setColor(0, 0, 1, elements.DisabledForegroundColor);
    _menuMarkColor->setColor(0, 0, 0, elements.InvisibleColor);
    _menuMarkColor->setColor(1, 0, 0, elements.InvisibleColor);
    _menuMarkColor->setColor(0, 1, 0, elements.SelectedForegroundColor);
    _menuMarkColor->setColor(1, 1, 0, elements.SelectedForegroundColor);
    _menuMarkColor->setColor(0, 0, 1, elements.InvisibleColor);
    _iconBackColor->setColor(0, 0, 0, elements.BackgroundColor);
    _iconBackColor->setColor(1, 0, 0, elements.BackgroundColor);
    _iconBackColor->setColor(0, 1, 0, elements.BackgroundColor);
    _iconBackColor->setColor(1, 1, 0, elements.BackgroundColor);
    _iconBackColor->setColor(0, 0, 1, elements.BackgroundColor);
    _bigIconColor->setColor(0, 0, 0, elements.NormalForegroundColor);
    _bigIconColor->setColor(1, 0, 0, elements.NormalForegroundColor);
    _bigIconColor->setColor(0, 1, 0, elements.NormalForegroundColor);
    _bigIconColor->setColor(1, 1, 0, elements.NormalForegroundColor);
    _bigIconColor->setColor(0, 0, 1, elements.NormalForegroundColor);
    _bigIconHighlightColor->setColor(0, 0, 0, elements.InvisibleColor);
    _bigIconHighlightColor->setColor(1, 0, 0, elements.ActiveForegroundColor);
    _bigIconHighlightColor->setColor(0, 1, 0, elements.SelectedForegroundColor);
    _bigIconHighlightColor->setColor(1, 1, 0, elements.SelectedForegroundColor);
    _bigIconHighlightColor->setColor(0, 0, 1, elements.InvisibleColor);
    _smallIconOnOffColor->setColor(0, 0, 0, elements.NormalForegroundColor);
    _smallIconOnOffColor->setColor(0, 1, 0, elements.SelectedForegroundColor);
    _smallIconOnOffColor->setColor(1, 0, 0, elements.ActiveForegroundColor);
    _smallIconOnOffColor->setColor(1, 1, 0, elements.SelectedForegroundColor);
    _smallIconOnOffColor->setColor(0, 0, 1, elements.DisabledForegroundColor);
}
}
}
