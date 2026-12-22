namespace Gap {
namespace Gui {

int igGuiComponentController::isCompatible(igModel *model)
{
    return model->isOfType(igGuiComponentModel::getClassTypeSafe());
}

void igGuiComponentController::notify(const igNotifyEvent &event)
{
    igGuiComponentModel *model = (igGuiComponentModel *)_model;
    igMetaField *field = event._field;
    if (field == igGuiComponentModel::k_enabled) {
        if (model->_enabled)
            onEnable();
        else
            onDisable();
    } else if (field == igGuiComponentModel::k_hasFocus) {
        if (model->_hasFocus)
            onGetFocus();
        else
            onLoseFocus();
    } else if (field == igGuiComponentModel::k_mouseOver) {
        if (model->_mouseOver)
            onMouseEnter();
        else
            onMouseLeave();
    } else if (field == igGuiComponentModel::k_pushed) {
        if (model->_pushed)
            onPush();
        else
            onPull();
    }
}

igGuiComponent *igGuiComponentController::getNextChild(igGuiComponent *component, IG_DIRECTION direction)
{
    return 0;
}
}
}
