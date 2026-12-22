namespace Gap {
namespace Gui {

void igGuiComponent::userResetFields(bool resetPersistent)
{
    igObject::userResetFields(resetPersistent);
    _node->_component = this;
}

void igGuiComponent::unlink()
{
    if (_linked) {
        if (_aspect) {
            _aspect.p->setModel(0);
            _aspect->_node = 0;
        }
        _controller.p->setModel(0);
        _model->setComponent(0);
        _linked = false;
    }
}

void igGuiComponent::userRelease()
{
    igObject::userRelease();
    if (_linked)
        unlink();
}

igGuiComponent *igGuiComponent::getFromPath(igGraphPath *gp)
{
    int depth = gp->getDepth();
    if (depth <= 0)
        return 0;
    for (int i = depth - 1; i >= 0; i--) {
        igGuiComponentNode *node = igGuiComponentNode::dynamicCast(gp->_path->get(i));
        if (node != 0)
            return node->_component;
    }
    return 0;
}

igGuiComponent *igGuiComponent::getNextChild(igGuiComponent *child, IG_DIRECTION direction)
{
    return _controller->getNextChild(child, direction);
}

bool igGuiComponent::isEnabled()
{
    return _model->_enabled;
}

void igGuiComponent::setHasFocus(bool hasFocus)
{
    _model->setHasFocus(hasFocus);
}

void igGuiComponent::setMouseOver(bool mouseOver)
{
    _model->setMouseOver(mouseOver);
}

void igGuiComponent::setPushed(bool pushed)
{
    _model->setPushed(pushed);
}

bool igGuiComponent::isPushed()
{
    return _model->_pushed;
}
}
}
