namespace Gap {
namespace Gui {

void igMousePosObserver::resetFields(int persistent)
{
    igObject::resetFields(persistent);
    igSmartPointer<igProbe> probe = igProbe::_instantiateRefFromPool(getMemoryPool());
    probe->appendRay(_ray, igRay::BOTH_SIDES);
    _intersectTraversal->setProbe(probe);
    _intersectTraversal->_mode = 0;
    _intersectTraversal->setMode(igIntersectTraversal::RAYS_POLYGON);
    _intersectTraversal->_hitProc = (int)&hitFunction;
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
        igMatrix44f_Invert((float *)&_inverseProjectionMatrix, (const float *)&model->_projectionMatrix);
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
        igMatrix44f_Invert((float *)&_inverseProjectionMatrix, (const float *)&model->_projectionMatrix);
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
}
}

