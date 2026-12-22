namespace Gap {
namespace Gui {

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
