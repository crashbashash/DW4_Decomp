namespace Gap {
namespace Insight {

void igSerialScheduler::update()
{
    const unsigned int managerCount = _managerList->getCount();
    /* The managers updated are those of a copy, as an update may change the list. */
    _cachedManagerList->setCount(managerCount);
    unsigned int i;
    for (i = 0; i < managerCount; ++i) {
        _cachedManagerList->set((int)i, _managerList->get(i));
    }
    for (i = 0; i < managerCount; ++i) {
        _cachedManagerList->get((int)i)->update();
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
    int index = _managerList->find(manager);
    return index >= 0;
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
