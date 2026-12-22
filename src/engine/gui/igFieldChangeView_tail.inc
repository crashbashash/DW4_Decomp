namespace Gap {
namespace Gui {

void igFieldChangeView::notify(const igNotifyEvent &event)
{
    if (event._eventType == igNotifyEvent::ATTACH || _field.get() == event._field) {
        if (_synchronizer) {
            _synchronizer->synchronizeTo(this);
        }
    }
}

void igFieldChangeView::synchronizeTo(igModel *model, igMetaField *field)
{
    _field->setFromField(_model, field, model);
    _model->notifyAllViews(igNotifyEvent(_field, this));
}

void igFieldSynchronizer::appendModelAndField(igModel *model, igMetaField *field)
{
    igSmartPointer<igFieldChangeView> view = igFieldChangeView::_instantiateRefFromPool(getMemoryPool());

    _views->append(view);
    view->setSynchronizer(this);
    view->setField(field);
    view->setModel(model);
}

void igFieldSynchronizer::synchronizeTo(igFieldChangeView *view)
{
    int count = _views->getCount();

    for (int i = 0; i < count; i++) {
        igFieldChangeView *other = _views->get(i);

        if (other != view) {
            other->synchronizeTo(view->_model, view->_field);
        }
    }
}

int igFont::getTriangleCount(const char *string)
{
    int count = 0;
    const char *character = string;
    while (*character != 0) {
        count += getCharTriangleCount(*character);
        character++;
    }
    return count;
}

int igFont::getTriangleCount(const unsigned short *string)
{
    int count;
    const unsigned short *character;
    unsigned short c;
    character = string;
    count = 0;
    while ((c = *character) != 0) {
        count += getCharTriangleCount(c);
        character += 1;
    }
    return count;
}
}
}

