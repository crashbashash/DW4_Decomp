namespace Gap {
namespace Gui {

void igGuiSystem::resetFields(int persistent)
{
    igEventReceiver::resetFields(persistent);
    igSmartPointer<igView> observer;
    observer = igWindowSizeObserver::_instantiateRefFromPool(getMemoryPool());
    observer->setModel(_model);
    _viewList->append(observer);
    igSmartPointer<igMousePosObserver> mousePosObserver = igMousePosObserver::_instantiateRefFromPool(getMemoryPool());
    mousePosObserver->setGuiSystem(this);
    mousePosObserver->setModel(_model);
    _viewList->append(mousePosObserver);
    observer = igActiveComponentsObserver::_instantiateRefFromPool(getMemoryPool());
    observer->setModel(_model);
    _viewList->append(observer);
    _root->appendChild(_mouseCursorTransform);
    _renderer->setRoot(_root);
    _renderer->setModel(_model);
}

void igGuiSystem::showCursor(bool visible)
{
    _mouseCursorVisible = visible;
    if (visible)
        _mouseCursor->getGeometryElement()->setColor(igVec4f(1.0f, 1.0f, 1.0f, 1.0f));
    else
        _mouseCursor->getGeometryElement()->setColor(g_vec4Zero);
}

void igGuiSystem::setMouseCursor(igMouseCursor *cursor)
{
    _mouseCursor = cursor;
    if (_mouseCursorTransform->getChildCount() > 0)
        _mouseCursorTransform->removeChild(0);
    if (cursor)
        _mouseCursorTransform->appendChild(cursor->getGeometryElement()->getGeometry());
    showCursor(_mouseCursorVisible);
    igNotifyEvent event(igGuiSystemModel::k_mousePosition);
    _model->notifyAllViews(event);
}

void igGuiSystem::updateMouseCursorPosition(igVec3f position)
{
    igMouseCursor *cursor = _mouseCursor;
    if (cursor) {
        float offsetX = cursor->_offset[0];
        float offsetY = cursor->_offset[1];
        float offsetZ = 0.0f;
        igMatrix44f matrix;
        position[0] -= offsetX;
        position[1] -= offsetY;
        position[2] -= offsetZ;
        igMatrix44f_SetTranslation(matrix.m, position.vec);
        _mouseCursorTransform->setMatrix(&matrix);
    }
}

void igGuiSystemModel::setFocusedComponent(igGuiComponent *component)
{
    _focusedComponent = component;
    igNotifyEvent event(k_focusedComponent);
    notifyAllViews(event);
}

void igGuiSystem::setRootComponent(igGuiComponent *component)
{
    if (_model->_rootComponent)
        _model->_rootComponent->setGuiSystem(0);
    _model->_rootComponent = component;
    igNotifyEvent event(igGuiSystemModel::k_rootComponent);
    _model->notifyAllViews(event);
    if (_root->getChildCount() > 1)
        _root->removeChild(0);
    if (component)
        _root->insertChild(0, (Sg::igNode *)component->getNode());
    if (component)
        component->setGuiSystem(this);
}

igGuiComponent *igGuiSystem::getNextComponent(igGuiComponent *component, IG_DIRECTION direction)
{
    igGuiComponent *next;
    if (component != 0) {
        while (1) {
            igGuiComponent *parent = component->getParent();
            if (parent == 0)
                return 0;
            next = parent->getNextChild(component, direction);
            component = parent;
            if (next != 0)
                break;
        }
    } else {
        next = _model->_rootComponent;
    }
    while (next != 0) {
        component = next;
        next = next->getNextChild(0, direction);
    }
    return component;
}

void igGuiSystem::move(IG_DIRECTION direction)
{
    igGuiComponent *component = _model->_focusedComponent;
    bool moved = false;
    if (component)
        moved = component->getController()->userMove(direction);
    if (!moved) {
        do {
            component = getNextComponent(component, direction);
        } while (component != _model->_focusedComponent && component && !component->isEnabled());
    }
    _model->setFocusedComponent(component);
}
}
}

