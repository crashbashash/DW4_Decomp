namespace Gap {
namespace Display {

void igControllerManager::getEvents(igInterfaceManager *manager)
{
    int count = _controllers->getCount();
    for (int i = 0; i < count; i++)
        _controllers->get(i)->getEvents(manager);
}
}
}
