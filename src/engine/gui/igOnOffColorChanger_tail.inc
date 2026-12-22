namespace Gap {
namespace Gui {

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
    float matrix[16];
    igMatrix44f_SetIdentity(matrix);
    const igVec3f &geometry = _geometryElement->getDefaultSize();
    float width = geometry[0];
    float y = (size[1] - geometry[1]) / 2.0f;
    switch (_fitMode) {
    case LEFT_ALIGN: {
        igMatrix44f_SetIdentity(matrix);
        igVec3f translation(_hMargin, y, 0.0f);
        igMatrix44f_SetTranslation(matrix, (const float *)&translation);
        _transform->setMatrix((const igMatrix44f *)matrix);
        break;
    }
    case RIGHT_ALIGN: {
        igMatrix44f_SetIdentity(matrix);
        igVec3f translation(size[0] - width, y, 0.0f);
        igMatrix44f_SetTranslation(matrix, (const float *)&translation);
        _transform->setMatrix((const igMatrix44f *)matrix);
        break;
    }
    case CENTER: {
        igMatrix44f_SetIdentity(matrix);
        igVec3f translation((size[0] - width) / 2.0f, y, 0.0f);
        igMatrix44f_SetTranslation(matrix, (const float *)&translation);
        _transform->setMatrix((const igMatrix44f *)matrix);
        break;
    }
    case FIT_TO_PARENT: {
        igMatrix44f_SetIdentity(matrix);
        igVec3f translation(_hMargin, _vMargin, 0.0f);
        igMatrix44f_SetTranslation(matrix, (const float *)&translation);
        _transform->setMatrix((const igMatrix44f *)matrix);
        float areaWidth = size[0];
        igVec3f area(areaWidth - 2.0f * _hMargin, size[1] - 2.0f * _vMargin, size[2]);
        _geometryElement->setCurrentSize(area);
        break;
    }
    }
}
}
}
