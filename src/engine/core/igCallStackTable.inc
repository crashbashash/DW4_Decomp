namespace Gap {
namespace Core {
void igCallStackTable::setCapacity(int capacity)
{
    _capacity = capacity;
}

void igCallStackTable::setHashCapacity(int capacity)
{
    _hashCapacity = capacity;
}

void igCallStackTable::activate()
{
    _callStacks->setCapacity(_capacity);
    rehash(_hashCapacity);
}

void igCallStackTable::deactivate()
{
    _callStacks->setCount(0);
    _callStacks->setCapacity(0);
    _hashIndex->setCount(0);    /* A bug of the original: used before the test for none */
    if (_hashIndex != 0) {
        _hashIndex->setCount(0);
        _hashIndex->setCapacity(0);
    }
}

void igCallStackTable::reset()
{
    setCount(0);
}

int igCallStackTable::getCount() const
{
    int count = 0;
    igCallStack address = _callStacks->getArray();
    int size = _callStacks->getCount();
    for (int i = 0; i < size; i++) {
        if (*address == 0) {
            count++;
        }
        address++;
    }
    return count;
}

/* Meant to keep the first `count` call stacks. A bug of the original: `address` stays on the first entry, so with a
 * table that holds any it fails for every count but 0. */
igResult igCallStackTable::setCount(int count)
{
    igCallStack address = _callStacks->getArray();
    int size = _callStacks->getCount();
    int i;
    int found = 0;
    if (count == 0) {
        _callStacks->setCount(0);
        return g_resultSuccess;
    }
    for (i = 0; i < size; i++) {
        if (*address == 0) {
            found++;
            if (found == count) {
                _callStacks->setCount(i + 1);
                return g_resultSuccess;
            }
        }
    }
    return g_resultFailure;
}

/* The call stack at `offset`, null when none starts there. */
igCallStack igCallStackTable::get(int offset) const
{
    if (offset < 0 || offset >= _callStacks->getCount() || _callStacks->getArray() == 0) {
        return 0;
    }
    igCallStack callStack = _callStacks->getArray() + offset;
    if (offset > 0 && callStack[-1] != 0) {
        return 0;
    }
    return callStack;
}
}
}

static inline int getCallStackLength(Gap::Core::igCallStack callStack)
{
    int length = 0;
    while (*callStack++ != 0) {
        length++;
    }
    return length;
}

namespace Gap {
namespace Core {
/* The offset the call stack is stored at. */
int igCallStackTable::append(igCallStack callStack)
{
    int length = getCallStackLength(callStack) + 1;
    int offset = _callStacks->getCount();
    if (length + offset > _callStacks->getCapacity()) {
        _callStacks->setCapacity(_callStacks->getCapacity() * 2);
    }
    _callStacks->append(length, callStack);
    if (_hashIndex != 0 && _hashIndex->getCount() != 0) {
        addHashCallStack(_callStacks->getArray() + offset, offset);
    }
    return offset;
}

int igCallStackTable::appendUnique(igCallStack callStack)
{
    int offset = find(callStack);
    if (offset != -1) {
        return offset;
    }
    return append(callStack);
}
}
}

/* 0 when the call stacks are alike, 1 when the first has the lower address where they part, -1 when it has the higher. */
static inline int compareCallStacks(Gap::Core::igCallStack callStack1, Gap::Core::igCallStack callStack2)
{
    while (*callStack1 && *callStack2 && *callStack1 == *callStack2) {
        callStack1++;
        callStack2++;
    }
    if (*callStack1 < *callStack2) {
        return 1;
    }
    if (*callStack1 > *callStack2) {
        return -1;
    }
    return 0;
}

namespace Gap {
namespace Core {
/* The offset of the call stack, -1 when the table does not hold it. */
int igCallStackTable::find(igCallStack callStack) const
{
    if (_hashIndex != 0 && _hashIndex->getCount() != 0) {
        int index = hash(callStack);
        int offset;
        int size = _hashIndex->getCount();
        int tries = 0;
        for (;;) {
            offset = _hashIndex->get(index);
            if (offset == -1) {
                return -1;
            }
            if (compareCallStacks(_callStacks->getArray() + offset, callStack) == 0) {
                return offset;
            }
            index++;
            if (index >= size) {
                index = 0;
            }
            tries++;
            if (tries >= size) {
                return -1;
            }
        }
    }
    igCallStack entry = _callStacks->getArray();
    igCallStack end = entry + _callStacks->getCount();
    while (entry < end) {
        if (compareCallStacks(callStack, entry) == 0) {
            return entry - _callStacks->getArray();
        }
        entry += getCallStackLength(entry) + 1;
    }
    return -1;
}

/* The sum of the addresses, by the number of buckets. */
int igCallStackTable::hash(igCallStack callStack) const
{
    unsigned int sum = 0;
    unsigned int size;
    if (_hashIndex != 0) {
        size = _hashIndex->getCount();
    } else {
        size = 0;
    }
    if (callStack != 0 && _hashIndex != 0 && size != 0) {
        while (*callStack != 0) {
            sum += *callStack;
            callStack++;
        }
        return sum % size;
    }
    return 0;
}

bool igCallStackTable::addHashCallStack(igCallStack callStack, int callStackOffset)
{
    int tries = 0;
    int size = _hashIndex->getCount();
    int maxTries = size / 2;
    if (size != 0) {
        int index = hash(callStack);
        igIntListNoClean *hashIndex = _hashIndex;
        for (;;) {
            if (hashIndex->get(index) == -1) {
                hashIndex->set(index, callStackOffset);
                break;
            }
            index++;
            if (index >= size) {
                index = 0;
            }
            tries++;
            if (tries >= maxTries) {
                rehash(size * 2);
                return false;
            }
        }
    }
    return true;
}

/* Gives the hash index `size` buckets and enters every call stack; a size of 0 drops the index. */
void igCallStackTable::rehash(int size)
{
    setHashCapacity(size);
    if (size != 0) {
        if (_hashIndex == 0) {
            _hashIndex = igIntListNoClean::_instantiateRefFromPool(getMemoryPool());
        }
        _hashIndex->setCapacity(size);
        _hashIndex->setCount(size);
        _hashIndex->setAll(-1);
        igCallStack start = _callStacks->getArray();
        igCallStack end = start + _callStacks->getCount();
        igCallStack callStack = start;
        while (callStack < end) {
            if (!addHashCallStack(callStack, callStack - start)) {
                return;
            }
            callStack += getCallStackLength(callStack) + 1;
        }
    } else if (_hashIndex != 0) {
        _hashIndex = 0;
    }
}
}
}
