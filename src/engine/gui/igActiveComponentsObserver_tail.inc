namespace Gap {
namespace Gui {

void igActiveComponentsObserver::notify(const igNotifyEvent &event)
{
    igGuiSystemModel *model = (igGuiSystemModel *)_model;
    igMetaField *field = event._field;
    if (field == igGuiSystemModel::k_componentUnderMouse) {
        igGuiComponent *under = model->_componentUnderMouse;
        if (_oldComponentUnderMouse != under) {
            if (_oldComponentUnderMouse)
                _oldComponentUnderMouse->setMouseOver(false);
            if (under)
                under->setMouseOver(true);
        }
        if (under && under->isEnabled() && under != model->_focusedComponent)
            model->setFocusedComponent(under);
        _oldComponentUnderMouse = under;
    } else if (field == igGuiSystemModel::k_focusedComponent) {
        igGuiComponent *focused = model->_focusedComponent;
        igGuiComponent *common = findFocusedComponentUp(focused);
        if (_oldFocusedComponent) {
            _oldFocusedComponent->setHasFocus(false);
            propagateChildHasFocus(_oldFocusedComponent, common, false);
        }
        if (focused) {
            focused->setHasFocus(true);
            propagateChildHasFocus(focused, common, true);
        }
        _oldFocusedComponent = focused;
    } else if (field == igGuiSystemModel::k_pushedComponent) {
        igGuiComponent *pushed = model->_pushedComponent;
        if (_oldPushedComponent)
            _oldPushedComponent->setPushed(false);
        if (pushed)
            pushed->setPushed(true);
        _oldPushedComponent = pushed;
    } else if (event._eventType == igNotifyEvent::ATTACH) {
        _oldPushedComponent = model->_pushedComponent;
        _oldFocusedComponent = model->_focusedComponent;
        _oldComponentUnderMouse = model->_componentUnderMouse;
        if (_oldPushedComponent)
            _oldPushedComponent->setPushed(true);
        if (_oldFocusedComponent)
            _oldFocusedComponent->setHasFocus(true);
        if (_oldComponentUnderMouse)
            _oldComponentUnderMouse->setMouseOver(true);
    }
}

void igActiveComponentsObserver::propagateChildHasFocus(igGuiComponent *component, igGuiComponent *stop, bool childHasFocus)
{
    if (!component || component == stop)
        return;
    component->getModel()->setChildHasFocus(childHasFocus);
    propagateChildHasFocus(component->getParent(), stop, childHasFocus);
}

igGuiComponent *igActiveComponentsObserver::findFocusedComponentUp(igGuiComponent *component)
{
    if (!component)
        return 0;
    if (component->getModel()->_childHasFocus)
        return component;
    return findFocusedComponentUp(component->getParent());
}
}
}

