namespace Gap {
namespace Core {

/* Adds object to the list, in front of the first listed object that the order ranks after it. An
 * object the order does not rank goes at the end, and with `unique` set one already listed is left
 * alone. */
void igDependencyOrderedList::internalAppend(igObject *object, bool unique)
{
    int rank = _order->find(object);
    if (rank < 0) {
        if (unique)
            _objectList->appendUnique(object);
        else
            _objectList->append(object);
        return;
    }
    int j = 0;
    for (int i = 0; i < _objectList->getCount(); i++) {
        igObject *listed = _objectList->get(i);
        if (unique && listed == object)
            return;
        while (j < rank && listed != _order->get(j))
            j++;
        if (!(j < rank)) {
            _objectList->insert(i, object);
            return;
        }
    }
    _objectList->append(object);
}

void igDependencyOrderedList::appendDependency(const void *before, const void *after)
{
    _dependencies->append(igDependency(before, after));
    computeOrder();
    reOrderObjects();
}

void igDependencyOrderedList::reOrderObjects()
{
    igSmartPointer<igObjectList> copy(igObjectList::_instantiateFromPool(getMemoryPool()));
    copy->concatenate(_objectList);
    _objectList->removeAll();
    for (int i = 0; i < copy->getCount(); i++)
        internalAppend(copy->get(i), false);
}

/* Lists everything the dependencies name in an order that respects them: over and over, the nodes with no
 * unlisted node before them move from the pending ones to the end of the order. When every pending node has one,
 * the dependencies are circular, and the first pending node goes in to break the circle. */
void igDependencyOrderedList::computeOrder()
{
    _hasCircularDependencies = false;
    _order->removeAll();
    igSmartPointer<igPointerList> pending(igPointerList::_instantiateFromPool(getMemoryPool()));
    int count = _dependencies->getCount();
    const igDependency *dependencies = _dependencies->getArray();
    for (int i = 0; i < count; i++) {
        pending->sortedAddUnique((void *const &)dependencies[i]._before);
        pending->sortedAddUnique((void *const &)dependencies[i]._after);
    }
    igSmartPointer<igPointerList> ready(igPointerList::_instantiateFromPool(getMemoryPool()));
    while (pending->getCount() > 0) {
        ready->removeAll();
        ready->concatenate(pending);
        for (int i = 0; i < count; i++) {
            if (_order->find((void *const &)dependencies[i]._before) < 0)
                ready->removeByValue((void *const &)dependencies[i]._after);
        }
        if (ready->isEmpty()) {
            _hasCircularDependencies = true;
            ready->append(pending->get(0));
        }
        for (int i = 0; i < ready->getCount(); i++)
            pending->sortedRemoveByValue(ready->get(i));
        _order->concatenate(ready);
    }
}

void igDependencyOrderedList::removeAll()
{
    _objectList->removeAll();
}

igResult igDependencyOrderedList::remove(igObject *object)
{
    return _objectList->removeByValue(object, 0);
}

igResult igDependencyOrderedList::removeDependency(const void *before, const void *after)
{
    int index = _dependencies->find(igDependency(before, after));
    igResult result;
    if (index >= 0) {
        _dependencies->remove(index);
        result = g_resultSuccess;
    } else {
        result = g_resultFailure;
    }
    if (_hasCircularDependencies) {
        computeOrder();
        reOrderObjects();
    }
    return result;
}

void igDependencyOrderedList::removeAllDependencies(const void *object)
{
    for (int i = _dependencies->getCount() - 1; i >= 0; i--) {
        igDependency dependency = _dependencies->get(i);
        if (dependency._before == object || dependency._after == object)
            _dependencies->remove(i);
    }
    if (_hasCircularDependencies) {
        computeOrder();
        reOrderObjects();
    }
}

void igDependencyOrderedList::appendCheckPoint(const char *name) {
    void *checkPoint;
    int *header;
    int references;
    int pool;
    void *interned;

    if (name == 0) {
        interned = (void *)(0);
    } else {
        if (g_stringPool == 0) {
            pool = ((int)StringPool_Allocate(0x10));
            if (pool != 0) {
                pool = ((int)StringPool_Construct((StringPool *)pool));
            }
            g_stringPool = (StringPool *)pool;
        }
        interned = (void *)(StringPool_Intern((StringPool *)g_stringPool, name));
    }
    checkPoint = (void *)(interned);
    StringList_AppendRetained((::igStringRefList *)_checkPoints.p, (char *const *)&checkPoint);
    if (checkPoint != 0) {
        header = (int *)((char *)checkPoint - 8);
        references = *(int *)((char *)(checkPoint) - 4) - 1;
        *(int *)((char *)(checkPoint) - 4) = references;
        if (references == 0) {
            StringChunk_ReleaseHeader((StringChunk *)(*header), (StringTokenHeader *)header);
        }
    }
}
}
}

