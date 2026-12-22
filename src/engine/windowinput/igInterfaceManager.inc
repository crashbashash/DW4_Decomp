namespace Gap {
namespace Display {

void igInterfaceManager::removeAllEventProducers()
{
    _devices->removeAll();
    _devices->setCapacity(0);
}

void igInterfaceManager::handleEvents()
{
    int count = _devices->getCount();
    for (int i = 0; i < count; i++)
        _devices->get(i)->getEvents(this);
}
}
}
