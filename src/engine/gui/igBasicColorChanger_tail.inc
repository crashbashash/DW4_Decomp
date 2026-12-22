namespace Gap {
namespace Gui {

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
}
}

