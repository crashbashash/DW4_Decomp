namespace Gap {
namespace Gui {

void igDefaultAspect::initialize()
{
    for (int i = 0; i < _elementList->getCount(); i++)
        _node->appendChild(_elementList->get(i)->_transform);
    setColors();
    updateSize();
}

/* Grows the aspect's minimum size to the largest element and notifies the model. */
void igDefaultAspect::updateSize()
{
    igVec3f size(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < _elementList->getCount(); i++)
        size.makeMax(_elementList->get(i)->getMinSize());
    _minSize = size;
    ((igGuiComponentModel *)_model)->_size = size;
    ((igGuiComponentModel *)_model)->notifyAllViews(igNotifyEvent(igGuiComponentModel::k_size));
}

void igDefaultAspect::uninitialize()
{
    for (int i = _elementList->getCount() - 1; i >= 0; i--)
        _node->removeChild(i);
    ((igGuiComponentModel *)_model)->_size = g_vec3Zero;
    ((igGuiComponentModel *)_model)->notifyAllViews(igNotifyEvent(igGuiComponentModel::k_size));
}

void igDefaultAspect::modelChanged(const igNotifyEvent &event)
{
    igMetaField *field = event._field;
    if (field == igGuiComponentModel::k_hasFocus || field == igGuiComponentModel::k_pushed
        || field == igOnOffModel::k_value || field == igGuiComponentModel::k_enabled) {
        setColors();
        return;
    }
    if (field == igGuiComponentModel::k_size)
        setSizes();
}

void igDefaultAspect::setColors()
{
    for (int i = 0; i < _elementList->getCount(); i++)
        _elementList->get(i)->setColor((igGuiComponentModel *)_model);
}

void igDefaultAspect::setSizes()
{
    for (int i = 0; i < _elementList->getCount(); i++)
        _elementList->get(i)->setSize(((igGuiComponentModel *)_model)->_size);
}

void igEventDispatcher::setWindow(Display::igWindow *window)
{
    _controllerManager->initializeControllers(window);
    addEventProducer(_controllerManager);
    addEventProducer(window);
    int width, height;
    window->getSize(&width, &height);
    windowResize(window, width, height);
}

void igEventDispatcher::appendReceiver(igEventReceiver *receiver)
{
    _receivers->append(receiver);
}

void igEventDispatcher::removeReceiver(igEventReceiver *receiver)
{
    _receivers->remove(receiver);
}

void igEventDispatcher::appendReceiverDependency(igEventReceiver *before, igEventReceiver *after)
{
    _receivers->appendDependency(before, after);
}

void igEventDispatcher::removeReceiverDependency(igEventReceiver *before, igEventReceiver *after)
{
    _receivers->removeDependency(before, after);
}
}
}

