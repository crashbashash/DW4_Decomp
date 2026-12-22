namespace Gap {
namespace Gui {

int igGuiComponentController::isCompatible(igModel *model)
{
    return model->isOfType(igGuiComponentModel::getClassTypeSafe());
}

void igGuiComponentController::notify(const igNotifyEvent &event)
{
    igGuiComponentModel *model = (igGuiComponentModel *)_model;
    igMetaField *field = event._field;
    if (field == igGuiComponentModel::k_enabled) {
        if (model->_enabled)
            onEnable();
        else
            onDisable();
    } else if (field == igGuiComponentModel::k_hasFocus) {
        if (model->_hasFocus)
            onGetFocus();
        else
            onLoseFocus();
    } else if (field == igGuiComponentModel::k_mouseOver) {
        if (model->_mouseOver)
            onMouseEnter();
        else
            onMouseLeave();
    } else if (field == igGuiComponentModel::k_pushed) {
        if (model->_pushed)
            onPush();
        else
            onPull();
    }
}

void igGuiComponentModel::setHasFocus(bool hasFocus)
{
    if (_hasFocus != hasFocus) {
        _hasFocus = hasFocus;
        notifyAllViews(igNotifyEvent(k_hasFocus));
    }
}

void igGuiComponentModel::setMouseOver(bool mouseOver)
{
    if (_mouseOver != mouseOver) {
        _mouseOver = mouseOver;
        notifyAllViews(igNotifyEvent(k_mouseOver));
    }
}

void igGuiComponentModel::setPushed(bool pushed)
{
    if (_pushed != pushed) {
        _pushed = pushed;
        notifyAllViews(igNotifyEvent(k_pushed));
    }
}

void igGuiComponentModel::setChildHasFocus(bool hasFocus)
{
    if (_childHasFocus != hasFocus) {
        _childHasFocus = hasFocus;
        notifyAllViews(igNotifyEvent(k_childHasFocus));
    }
}
}
}

