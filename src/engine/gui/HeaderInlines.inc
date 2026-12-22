namespace Gap {
namespace Gui {

void igView::userRelease()
{
    if (_model) {
        _model->removeView(this);
    }
    igObject::userRelease();
}
}
}
