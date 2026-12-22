namespace Gap {
namespace Core {

void igStandardQueue::initDefaults()
{
    _insertLock->activate();
    _removeLock->activate();
    _queueSema->setInitialResourceCount(0);
    _queueSema->setMaxResourceCount(0x7FFFFFFF);
    _queueSema->activate();
}

void igStandardQueue::releaseDefaults()
{
    if (isActive()) {
        deactivate();
    }
    igQueue::releaseDefaults();
}

void igStandardQueue::activate()
{
    _data = (void **)malloc(_capacity * 4);
}

void igStandardQueue::deactivate()
{
    free(_data);
    _data = 0;
}

/* Predicate: true once the queue's element storage (`_data`, igMemoryRefMetaField, +36) has been
 * allocated. */
bool igStandardQueue::isActive() const
{
    return _data != 0;
}

igResult igStandardQueue::insert(void *item, bool block)
{
    if (isFull() && getCount() > _maxCapacity && !block) {
        return g_resultFailure;
    }
    while (isFull() && getCount() > _maxCapacity) {
        igThreadManager::getThreadManager()->_threadList->get(0)->internalSleep(100000000);
    }
    if (_insertLock->obtainResource(block) != g_resultSuccess) {
        return g_resultFailure;
    }
    if (isFull()) {
        if (_removeLock->obtainResource(block) != g_resultSuccess) {
            return g_resultFailure;
        }
        if (isFull()) {
            unsigned int maxCapacity = _maxCapacity;
            unsigned int doubled = _capacity * 2;
            resize((int)((maxCapacity < doubled) ? maxCapacity : doubled));
        }
        _removeLock->releaseResource();
    }
    _data[_insertElement] = item;
    _insertElement = (_insertElement + 1) % _capacity;
    _insertLock->releaseResource();
    _queueSema->releaseResource();
    return g_resultSuccess;
}

bool igStandardQueue::isFull() const
{
    return _capacity == _queueSema->getCurrentResourceCount();
}

igResult igStandardQueue::remove(void **item, bool block)
{
    if (_queueSema->obtainResource(block) != g_resultSuccess) {
        return g_resultFailure;
    }
    if (_removeLock->obtainResource(block) != g_resultSuccess) {
        return g_resultFailure;
    }
    *item = _data[_removeElement];
    _removeElement = (_removeElement + 1) % _capacity;
    _removeLock->releaseResource();
    return g_resultSuccess;
}

unsigned int igStandardQueue::getCount() const
{
    return _queueSema->getCurrentResourceCount();
}

void igStandardQueue::resize(int capacity)
{
    if (capacity != _capacity) {
        void **data = (void **)malloc(capacity * 4);
        unsigned int removeElement = _removeElement;
        unsigned int insertElement = _insertElement;
        if (removeElement < insertElement) {
            memmove(data, _data + removeElement, (insertElement - removeElement) * 4);
        } else {
            int tail = (_capacity - removeElement) * 4;
            memmove(data, _data + removeElement, tail);
            memmove((char *)data + tail, _data, _insertElement * 4);
        }
        free(_data);
        _data = data;
        _insertElement = getCount();
        _removeElement = 0;
        _capacity = capacity;
    }
}

igResult igStandardQueue::setCapacity(unsigned int capacity)
{
    if (capacity > _maxCapacity || capacity < getCount()) {
        return g_resultFailure;
    }
    if (_data == 0) {
        _capacity = capacity;
    } else {
        _removeLock->obtainResource(true);
        _insertLock->obtainResource(true);
        resize((int)capacity);
        _insertLock->releaseResource();
        _removeLock->releaseResource();
    }
    return g_resultSuccess;
}

/* Accessor: returns the queue's current `_capacity` (igUnsignedIntMetaField, +24). */
unsigned int igStandardQueue::getCapacity() const
{
    return _capacity;
}

igResult igStandardQueue::setMaxCapacity(unsigned int maxCapacity)
{
    if (maxCapacity >= _capacity || _data == 0) {
        _maxCapacity = maxCapacity;
        return g_resultSuccess;
    }
    igResult locked = _insertLock->obtainResource(true);
    if (maxCapacity < getCount()) {
        igResult unlocked = _insertLock->releaseResource();
        return g_resultFailure;
    }
    igResult removeLocked = _removeLock->obtainResource(true);
    resize(maxCapacity);
    _maxCapacity = _capacity;
    igResult inserted = _insertLock->releaseResource();
    igResult removed = _removeLock->releaseResource();
    return g_resultSuccess;
}

/* Accessor: returns the queue's `_maxCapacity` (igUnsignedIntMetaField, +40). */
unsigned int igStandardQueue::getMaxCapacity() const
{
    return _maxCapacity;
}
}
}

int **SystemAllocatorBase_Construct(int **self) {
    *self = &g_vtable[0];
    return self;
}

