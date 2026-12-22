namespace Gap {
namespace Insight {

void igSerialScheduler::update()
{
    unsigned int count = _managerList->getCount();
    int i;

    _cachedManagerList->setCount(count);
    /* matching construct: the manager is read through the ordered list's igObjectList with the int index (the
     * template's get takes an unsigned one, and retail shares one scaled index between the read and the set). */
    for (i = 0; i < count; i++) {
        _cachedManagerList->set(i, (igInfoManager *)_managerList->_objectList->get(i));
    }
    for (i = 0; i < count; i++) {
        _cachedManagerList->get(i)->update();
    }
    _cachedManagerList->setCount(0);
}

void igSerialScheduler::schedule(igInfoManager *manager)
{
    _managerList->appendUnique(manager);
}

void igSerialScheduler::unschedule(igInfoManager *manager)
{
    _managerList->remove(manager);
}

/* Whether the scheduler already holds manager. */
bool igSerialScheduler::isScheduled(igInfoManager *manager)
{
    return _managerList->find(manager) >= 0;
}

void igSerialScheduler::appendDependency(const void *before, const void *after)
{
    _managerList->appendDependency(before, after);
}

void igSerialScheduler::removeDependency(const void *before, const void *after)
{
    _managerList->removeDependency(before, after);
}

void igSerialScheduler::removeAllDependencies(const void *object)
{
    _managerList->removeAllDependencies(object);
}
}
}
