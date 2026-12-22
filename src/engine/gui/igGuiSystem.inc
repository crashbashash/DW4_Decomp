namespace Gap {
namespace Gui {

int igMousePosObserver::hitFunction(igTraversal *traversal, igNode *node, igHit *hit)
{
    if (g_activeMousePosObserver)
        g_activeMousePosObserver->hit(hit);
    return 0;
}

void igGuiSystemModel::resetFields(int persistent)
{
    igObject::resetFields(persistent);
    if (persistent) {
        igMatrix44f_SetIdentity(_viewMatrix.m);
        igVec3f texelCenter(0.375f, 0.375f, -0.5f);
        igMatrix44f_SetTranslation(_viewMatrix.m, texelCenter.vec);
        notifyAllViews(igNotifyEvent(k_viewMatrix));
    }
}

void igWindowSizeObserver::notify(const igNotifyEvent &event)
{
    if (event._field == igGuiSystemModel::k_windowSize || event._eventType == igNotifyEvent::ATTACH) {
        igGuiSystemModel *model = (igGuiSystemModel *)_model;
        model->_projectionMatrix.makeOrthographicProjection(0.0f, model->_windowSize[0], model->_windowSize[1], 0.0f, 0.0f, 2.0f);
        model->notifyAllViews(igNotifyEvent(igGuiSystemModel::k_projectionMatrix, this));
    }
}

void igMousePosObserver::resetFields(int persistent)
{
    igObject::resetFields(persistent);
    igSmartPointer<igProbe> probe = igProbe::_instantiateRefFromPool(getMemoryPool());
    probe->appendRay(_ray, igRay::BOTH_SIDES);
    _intersectTraversal->setProbe(probe);
    _intersectTraversal->_mode = 0;
    _intersectTraversal->setMode(igIntersectTraversal::RAYS_POLYGON);
    _intersectTraversal->setHitFunction(hitFunction);
}

void igMousePosObserver::notify(const igNotifyEvent &event)
{
    igGuiSystemModel *model = (igGuiSystemModel *)_model;
    igMetaField *field = event._field;
    if (field == igGuiSystemModel::k_mousePosition) {
        igVec3f position(model->_mousePosition[0], model->_mousePosition[1], 0.0f);
        Vec3f_TransformProjective((float *)&position, (const float *)&position, (const float *)&_inverseProjectionMatrix);
        _guiSystem->updateMouseCursorPosition(position);
        setComponentUnderCursor(model);
    } else if (field == igGuiSystemModel::k_projectionMatrix) {
        igMatrix44f_Invert(_inverseProjectionMatrix.m, model->_projectionMatrix.m);
    } else if (field == igGuiSystemModel::k_mousePressed) {
        igGuiComponent *under = model->_componentUnderMouse;
        if (model->_focusedComponent != under)
            model->setFocusedComponent(under);
        if (model->_mousePressed)
            model->_pushedComponent = under;
        else
            model->_pushedComponent = 0;
        model->notifyAllViews(igNotifyEvent(igGuiSystemModel::k_pushedComponent));
    } else if (event._eventType == igNotifyEvent::ATTACH) {
        igMatrix44f_Invert(_inverseProjectionMatrix.m, model->_projectionMatrix.m);
    }
}

void igMousePosObserver::hit(igHit *hit)
{
    igNodeList *path = hit->_path;
    if (hit->_len <= _impactLength) {
        _hit = true;
        _impactLength = hit->_len;
        _hitPath = igSmartPointer<igGraphPath>(igGraphPath::_instantiateFromPool(getMemoryPool()));
        _hitPath->configure(path);
    }
}

void igMousePosObserver::setComponentUnderCursor(igGuiSystemModel *model)
{
    igGuiComponent *under = 0;
    if (model->_rootComponent) {
        _intersectTraversal->reset();
        float x = model->_mousePosition[0];
        float y = model->_mousePosition[1];
        igVec3f start(x, y, -10.0f);
        igVec3f end(x, y, 10.0f);
        _ray->make(start, end);
        _ray->transform(_inverseProjectionMatrix);
        _impactLength = _ray->_len;
        _hit = false;
        _hitPath = 0;
        g_activeMousePosObserver = this;
        _intersectTraversal->apply(model->_rootComponent->_node);
        g_activeMousePosObserver = 0;
        if (_hit)
            under = igGuiComponent::getFromPath(_hitPath);
    }
    model->_componentUnderMouse = under;
    model->notifyAllViews(igNotifyEvent(igGuiSystemModel::k_componentUnderMouse, this));
}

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

void igGuiSystemRenderer::initializeDrawing()
{
    _commonTraversal->setVisualContext(_visualContext);
    igMatrix44f viewMatrix(_model->_viewMatrix);
    _commonTraversal->setViewMatrix(&viewMatrix);
}

void igGuiSystemRenderer::terminateDrawing()
{

}

void igGuiSystemRenderer::traverse()
{
    _commonTraversal->reset();
    _commonTraversal->apply(_root);
    _displayListAttr = _commonTraversal->getOutput();
}

void igGuiSystemRenderer::draw()
{
    _visualContext->setMatrix(IG_GFX_MATRIX_STACK_PROJECTION, _model->_projectionMatrix);
    _displayListAttr->apply(_visualContext);
}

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

bool igGuiSystem::keyEvent(Display::igKey::KEY_VALUES key, bool status)
{
    if (!_model->_active)
        return false;
    bool handled = false;
    switch (key) {
    case Display::igKey::UP_ARROW:
        if (status)
            move(IG_DIRECTION_UP);
        handled = true;
        break;
    case Display::igKey::DOWN_ARROW:
        if (status)
            move(IG_DIRECTION_DOWN);
        handled = true;
        break;
    case Display::igKey::LEFT_ARROW:
        if (status)
            move(IG_DIRECTION_LEFT);
        handled = true;
        break;
    case Display::igKey::RIGHT_ARROW:
        if (status)
            move(IG_DIRECTION_RIGHT);
        handled = true;
        break;
    case Display::igKey::TAB:
        if (status)
            move(IG_DIRECTION_NEXT);
        handled = true;
        break;
    case Display::igKey::RETURN:
    case Display::igKey::SPACE:
        if (status)
            pressFocusedComponent();
        handled = true;
        break;
    default:
        break;
    }
    return handled;
}

void igGuiSystem::pressFocusedComponent()
{
    igGuiComponent *component = _model->_focusedComponent;
    if (component) {
        bool pushed = component->isPushed();
        component->setPushed(!pushed);
        component->setPushed(pushed);
    }
}

bool igGuiSystem::mouseMotionEvent(float x, float y)
{
    igGuiSystemModel *model = _model;
    if (!model->_active)
        return false;
    model->_mousePosition[0] = x;
    model->_mousePosition[1] = y;
    igNotifyEvent event(igGuiSystemModel::k_mousePosition);
    _model->notifyAllViews(event);
    return _model->_pushedComponent != 0;
}

bool igGuiSystem::windowResizeEvent(int width, int height)
{
    igGuiSystemModel *model = _model;
    model->_windowSize[0] = (float)width;
    model->_windowSize[1] = (float)height;
    igNotifyEvent event(igGuiSystemModel::k_windowSize);
    _model->notifyAllViews(event);
    return false;
}

bool igGuiSystem::windowCloseEvent()
{
    _model->_windowCloseRequested = true;
    igNotifyEvent event(igGuiSystemModel::k_windowCloseRequested);
    _model->notifyAllViews(event);
    return true;
}

bool igGuiSystem::mouseButtonEvent(Display::igMouse::MOUSE_BUTTON button, bool status)
{
    igGuiSystemModel *model = _model;
    if (!model->_active)
        return false;
    if (button != Display::igMouse::LEFT_BUTTON)
        return false;
    model->_mousePressed = status;
    igNotifyEvent event(igGuiSystemModel::k_mousePressed);
    _model->notifyAllViews(event);
    return _model->_componentUnderMouse != 0;
}

bool igGuiSystem::controllerButtonEvent(int controllerNum, Display::igController::BUTTONS button, bool status)
{
    if (!_model->_active)
        return false;
    bool handled = false;
    switch (button) {
    case Display::igController::LEFT_PAD_UP_BUTTON:
        if (status)
            move(IG_DIRECTION_UP);
        handled = true;
        break;
    case Display::igController::LEFT_PAD_DOWN_BUTTON:
        if (status)
            move(IG_DIRECTION_DOWN);
        handled = true;
        break;
    case Display::igController::LEFT_PAD_LEFT_BUTTON:
        if (status)
            move(IG_DIRECTION_LEFT);
        handled = true;
        break;
    case Display::igController::LEFT_PAD_RIGHT_BUTTON:
        if (status)
            move(IG_DIRECTION_RIGHT);
        handled = true;
        break;
    case Display::igController::LOWER_LEFT_TRIGGER:
        if (status)
            move(IG_DIRECTION_PREV);
        handled = true;
        break;
    case Display::igController::LOWER_RIGHT_TRIGGER:
        if (status)
            move(IG_DIRECTION_NEXT);
        handled = true;
        break;
    case Display::igController::RIGHT_PAD_RIGHT_BUTTON:
        if (status)
            pressFocusedComponent();
        handled = true;
        break;
    }
    return handled;
}

bool igGuiSystem::controllerMotionEvent(int controllerNum, unsigned short joystick, float x, float y)
{
    return false;
}
}
}
