namespace Gap {
namespace Gui {

const igVec4f &igColorChanger::getColor(igGuiComponentModel *model)
{
    return g_vec4Zero;
}

void igBasicColorChanger::setColor(int focused, int pushed, int disabled, const igVec4f &color)
{
    if (disabled) {
        _disabledColor = color;
        return;
    }

    int index = 0;
    if (focused)
        index += 1;
    if (pushed)
        index += 2;
    _colors[index] = color;
}

const igVec4f &igBasicColorChanger::getColor(igGuiComponentModel *model)
{
    if (!model->_enabled)
        return _disabledColor;

    int index = 0;
    if (model->_hasFocus)
        index += 1;
    if (model->_pushed)
        index += 2;
    return _colors[index];
}

const igVec4f &igOnOffColorChanger::getColor(igGuiComponentModel *model)
{
    igOnOffModel *onOff = (igOnOffModel *)model;
    if (!onOff->_enabled)
        return _disabledColor;

    bool hasFocus = onOff->_hasFocus;
    int index = 0;
    if (hasFocus)
        index += 1;
    bool down = onOff->_pushed && hasFocus;
    if (onOff->_value ^ down)
        index += 2;
    return _colors[index];
}

void igOnOffColorChanger::setColor(int focused, int value, int disabled, const igVec4f &color)
{
    igBasicColorChanger::setColor(focused, value, disabled, color);
}

igVec3f igDefaultAspectElement::getMinSize()
{
    igVec3f size = _geometryElement->getDefaultSize();
    size += igVec3f(2.0f * _hMargin, 2.0f * _vMargin, 0.0f);
    return size;
}

/* Places the element's geometry inside the aspect's area according to its fit mode. */
void igDefaultAspectElement::setSize(const igVec3f &size)
{
    igMatrix44f matrix;
    const igVec3f &geometry = _geometryElement->getDefaultSize();
    float width = geometry[0];
    float y = (size[1] - geometry[1]) / 2.0f;
    switch (_fitMode) {
    case LEFT_ALIGN: {
        igMatrix44f_SetIdentity(matrix.m);
        igVec3f translation(_hMargin, y, 0.0f);
        igMatrix44f_SetTranslation(matrix.m, translation.vec);
        _transform->setMatrix(&matrix);
        break;
    }
    case RIGHT_ALIGN: {
        igMatrix44f_SetIdentity(matrix.m);
        igVec3f translation(size[0] - width, y, 0.0f);
        igMatrix44f_SetTranslation(matrix.m, translation.vec);
        _transform->setMatrix(&matrix);
        break;
    }
    case CENTER: {
        igMatrix44f_SetIdentity(matrix.m);
        igVec3f translation((size[0] - width) / 2.0f, y, 0.0f);
        igMatrix44f_SetTranslation(matrix.m, translation.vec);
        _transform->setMatrix(&matrix);
        break;
    }
    case FIT_TO_PARENT: {
        igMatrix44f_SetIdentity(matrix.m);
        igVec3f translation(_hMargin, _vMargin, 0.0f);
        igMatrix44f_SetTranslation(matrix.m, translation.vec);
        _transform->setMatrix(&matrix);
        float areaWidth = size[0];
        igVec3f area(areaWidth - 2.0f * _hMargin, size[1] - 2.0f * _vMargin, size[2]);
        _geometryElement->setCurrentSize(area);
        break;
    }
    }
}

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
}
}
