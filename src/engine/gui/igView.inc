namespace Gap {
namespace Gui {

void igView::setModel(igModel *model)
{
    if (_model) {
        _model->removeView(this);
    }
    _model = model;

    if (_model) {
        _model->appendView(this);
    }
}
}
}
