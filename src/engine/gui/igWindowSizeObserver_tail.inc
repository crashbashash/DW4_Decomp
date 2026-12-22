namespace Gap {
namespace Gui {

void igWindowSizeObserver::notify(const igNotifyEvent &event)
{
    if (event._field == igGuiSystemModel::k_windowSize || event._eventType == igNotifyEvent::ATTACH) {
        igGuiSystemModel *model = (igGuiSystemModel *)_model;
        igMatrix44f_MakeOrthographic(model->_projectionMatrix.m, 0.0f, model->_windowSize[0], model->_windowSize[1], 0.0f, 0.0f, 2.0f);
        model->notifyAllViews(igNotifyEvent(igGuiSystemModel::k_projectionMatrix, this));
    }
}
}
}

