namespace Gap {
namespace Core {

void igStringTable::setCapacity(int capacity)
{
    _capacity = capacity;
}

void igStringTable::setHashCapacity(int capacity)
{
    _hashCapacity = capacity;
}

void igStringTable::activate()
{
    _strings->setCapacity(_capacity);
    rehash(_hashCapacity);
}

void igStringTable::deactivate()
{
    _strings->setCount(0);
    _strings->setCapacity(0);
    if (_hashIndex != 0) {
        _hashIndex->setCount(0);
        _hashIndex->setCapacity(0);
    }
}

void igStringTable::reset()
{
    setCount(0);
}

int igStringTable::getCount() const
{
    const char *string = _strings->getArray();
    int size = _strings->getCount();
    int count = 0;
    if (string == 0) {
        return 0;
    }
    for (int i = 0; i < size; i++) {
        if (*string == 0) {
            count++;
        }
        string++;
    }
    return count;
}

/* Meant to keep the first `count` strings; 0 empties the table.
 * A bug of the original: the search for their end looks at the first character again and again, so it fails and
 * changes nothing (or, when that character is 0, keeps `count` characters). */
igResult igStringTable::setCount(int count)
{
    const char *string = _strings->getArray();
    int size = _strings->getCount();
    int i;
    int found = 0;
    if (count == 0) {
        _strings->setCount(0);
        rehash(_hashCapacity);
        return g_resultSuccess;
    }
    for (i = 0; i < size; i++) {
        if (*string == 0) {
            found++;
            if (found == count) {
                _strings->setCount(i + 1);
                return g_resultSuccess;
            }
        }
    }
    return g_resultFailure;
}

/* The string at `offset`, null when no string starts there. */
const char *igStringTable::get(int offset) const
{
    if (offset < 0 || offset >= _strings->getCount() || _strings->getArray() == 0) {
        return 0;
    }
    const char *string = _strings->getArray() + offset;
    if (offset > 0 && string[-1] != 0) {
        return 0;
    }
    return string;
}

/* The offset the string is stored at. */
int igStringTable::append(const char *string)
{
    int length = strlen(string) + 1;
    int offset = _strings->getCount();
    if (length + offset > _strings->getCapacity()) {
        _strings->setCapacity(_strings->getCapacity() * 2);
    }
    _strings->append(length, string);
    if (_hashIndex != 0 && _hashIndex->getCount() != 0) {
        addHashString(_strings->getArray() + offset, offset);
    }
    return offset;
}

int igStringTable::appendUnique(const char *string)
{
    int offset = find(string);
    if (offset != -1) {
        return offset;
    }
    return append(string);
}

/* The offset of the string, -1 when the table does not hold it. */
int igStringTable::find(const char *string) const
{
    if (_hashIndex != 0 && _hashIndex->getCount() != 0) {
        int index = hash(string);
        int offset;
        int size = _hashIndex->getCount();
        int tries = 0;
        for (;;) {
            offset = _hashIndex->get(index);
            if (offset == -1) {
                return -1;
            }
            if (strcmp(_strings->getArray() + offset, string) == 0) {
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
    const char *entry = _strings->getArray();
    const char *end = entry + _strings->getCount();
    while (entry < end) {
        if (strcmp(string, entry) == 0) {
            return entry - _strings->getArray();
        }
        entry += strlen(entry) + 1;
    }
    return -1;
}

/* The offset of the string after the one at `offset`, -1 after the last. */
int igStringTable::next(int offset) const
{
    const char *string = _strings->getArray() + offset;
    int size = _strings->getCount();
    if (string == 0 || offset < 0) {
        return -1;
    }
    while (offset < size) {
        char character = *string;
        offset++;
        if (character == 0) {
            if (offset >= size) {
                break;
            }
            return offset;
        }
        string++;
    }
    return -1;
}

/* Lua's hash of a string (hash_s in lstring.c), over all its characters and from 0, by the number of buckets. */
int igStringTable::hash(const char *string) const
{
    unsigned int value = 0;
    unsigned int size;
    if (_hashIndex != 0) {
        size = _hashIndex->getCount();
    } else {
        size = 0;
    }
    if (string != 0 && size != 0) {
        while (*string != 0) {
            value ^= (value << 5) + (value >> 2) + (int)*string;
            string++;
        }
        value = value % size;
    } else {
        value = 0;
    }
    return value;
}

bool igStringTable::addHashString(const char *string, int stringOffset)
{
    int tries = 0;
    int size = _hashIndex->getCount();
    int maxTries = size / 2;
    if (size != 0) {
        int index = hash(string);
        igIntListNoClean *hashIndex = _hashIndex;
        for (;;) {
            if (hashIndex->get(index) == -1) {
                hashIndex->set(index, stringOffset);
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

/* Gives the hash index `size` buckets and enters every string; a size of 0 drops the index. */
void igStringTable::rehash(int size)
{
    setHashCapacity(size);
    if (size != 0) {
        if (_hashIndex == 0) {
            _hashIndex = igIntListNoClean::_instantiateRefFromPool(getMemoryPool());
        }
        _hashIndex->setCount(size);
        _hashIndex->setCapacity(size);
        _hashIndex->setAll(-1);
        const char *start = _strings->getArray();
        const char *end = start + _strings->getCount();
        const char *string = start;
        while (string < end) {
            if (!addHashString(string, string - start)) {
                return;
            }
            string += strlen(string) + 1;
        }
    } else if (_hashIndex != 0) {
        _hashIndex = 0;
    }
}
}
}
