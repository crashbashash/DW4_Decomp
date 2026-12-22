namespace Gap {
namespace Gui {

void igView::userRelease()
{
    if (_model) {
        _model->removeView(this);
    }
    igObject::userRelease();
}

int igActiveComponentsObserver::isCompatible(igModel *model)
{
    return model->isOfType(igGuiSystemModel::getClassTypeSafe());
}

int igMousePosObserver::isCompatible(igModel *model)
{
    return model->isOfType(igGuiSystemModel::getClassTypeSafe());
}

int igWindowSizeObserver::isCompatible(igModel *model)
{
    return model->isOfType(igGuiSystemModel::getClassTypeSafe());
}

int igDefaultAspect::isCompatible(igModel *model)
{
    return model->isOfType(igGuiComponentModel::getClassTypeSafe());
}
}
}
