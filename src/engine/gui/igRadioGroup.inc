namespace Gap {
namespace Gui {

void igRadioGroup::userResetFields(bool resetPersistent)
{
    igObject::userResetFields(resetPersistent);
    _selectedObserver->setGroup(this);
    _selectedObserver->setModel(_model);
}

void igRadioGroup::globalValueChanged()
{
    if (_lastSelected != _model->_selected) {
        igOnOffValueObserverList *observers = _observerList;

        if (_model->_selected < observers->getCount()) {
            if (_model->_selected >= 0) {
                observers->get(_model->_selected)->setSelected(true);
            }
            if (_lastSelected >= 0) {
                _observerList->get(_lastSelected)->setSelected(false);
            }
            _lastSelected = _model->_selected;
        }
    }
}

void igRadioGroup::itemValueChanged(igOnOffValueObserver *observer)
{
    bool selected = ((igOnOffModel *)observer->getModel())->_value;
    int index = _observerList->find(observer, 0);

    if (selected) {
        if (index != _model->_selected) {
            _model->_selected = index;
            _model->notifyAllViews(igNotifyEvent(igRadioGroupModel::k_selected));
        }
    } else if (index == _model->_selected) {
        if (_alwaysSelected) {
            observer->setSelected(true);
            return;
        }
        _model->_selected = -1;
        _model->notifyAllViews(igNotifyEvent(igRadioGroupModel::k_selected));
    }
}

void igRadioGroupSelectedObserver::notify(const igNotifyEvent &event)
{
    if (event._field == igRadioGroupModel::k_selected) {
        _group->globalValueChanged();
    }
}

void igOnOffValueObserver::notify(const igNotifyEvent &event)
{
    if (event._field == igOnOffModel::k_value || event._eventType == igNotifyEvent::ATTACH) {
        _group->itemValueChanged(this);
    }
}

void igOnOffValueObserver::setSelected(bool selected)
{
    igOnOffModel *model = (igOnOffModel *)getModel();

    if (model) {
        bool &value = model->_value;
        if (value != selected) {
            value = selected;
            getModel()->notifyAllViews(igNotifyEvent(igOnOffModel::k_value));
        }
    }
}
}
}
