struct LocationRecord { Gap::Core::igCodeAddress address; int name; int offset; int file; int line; };
/* The list of locations is one of integers. */
enum { kLocationWords = sizeof(LocationRecord) / sizeof(int) };

namespace Gap {
namespace Core {
void igLocationTable::setCapacity(int capacity)
{
    _capacity = capacity;
}

void igLocationTable::setHashCapacity(int capacity)
{
    _hashCapacity = capacity;
}

/* Makes room in the tables: for the names four characters for each location, for the source files 4096 in all. They
 * grow. */
void igLocationTable::activate()
{
    _locations->setCapacity(_capacity * kLocationWords);
    rehash(_hashCapacity);
    _symbolNames->setCapacity(_capacity * 4);
    _symbolNames->setHashCapacity(_capacity);
    _symbolNames->activate();
    _sourceFileNames->setCapacity(0x1000);
    _sourceFileNames->setHashCapacity(0x100);
    _sourceFileNames->activate();
}

void igLocationTable::deactivate()
{
    _locations->setCount(0);
    _locations->setCapacity(0);
    if (_hashIndex != 0) {
        _hashIndex->setCount(0);
        _hashIndex->setCapacity(0);
    }
    _symbolNames->deactivate();
    _sourceFileNames->deactivate();
}

bool igLocationTable::isActive() const
{
    return _capacity != 0;
}

int igLocationTable::getCount() const
{
    return _locations->getCount() / kLocationWords;
}

igResult igLocationTable::setCount(int count)
{
    _locations->setCount(count * kLocationWords);
    return g_resultSuccess;
}

igResult igLocationTable::get(int index, igCodeAddress &address, char *symbolName, int symbolNameMaxLen, int &symbolOffset,
                              char *sourceFileName, int sourceFileNameMaxLen, int &sourceLine)
{
    igResult result = g_resultFailure;
    if (index >= 0 && index * kLocationWords < _locations->getCount()) {
        const LocationRecord *location = &((const LocationRecord *)_locations->getArray())[index];
        address = location->address;
        if (symbolName != 0) {
            const char *name;
            if ((name = _symbolNames->get(location->name)) != 0) {
                strncpy(symbolName, name, symbolNameMaxLen);
            } else {
                *symbolName = 0;
            }
        }
        symbolOffset = location->offset;
        if (sourceFileName != 0) {
            const char *file;
            if ((file = _sourceFileNames->get(location->file)) != 0) {
                strncpy(sourceFileName, file, sourceFileNameMaxLen);
            } else {
                *sourceFileName = 0;
            }
        }
        sourceLine = location->line;
        result = g_resultSuccess;
    }
    return result;
}

/* The index of the location at `address`, -1 when there is none. */
int igLocationTable::find(igCodeAddress address)
{
    int index = hash(address);
    int entry;
    int size = _hashIndex->getCount();
    int tries = 0;
    int found = -1;
    do {
        entry = _hashIndex->get(index);
        if (entry == -1) {
            return found;
        }
        const LocationRecord *location = &((const LocationRecord *)_locations->getArray())[entry];
        if (location->address == address) {
            found = entry;
            break;
        }
        index++;
        if (index >= size) {
            index = 0;
        }
        tries++;
    } while (tries < size);
    return found;
}

igResult igLocationTable::find(igCodeAddress address, char *symbolName, int symbolNameMaxLen, int &symbolOffset,
                               char *sourceFileName, int sourceFileNameMaxLen, int &sourceLine)
{
    int index = hash(address);
    int size = _hashIndex->getCount();
    int tries = 0;
    igResult result = g_resultFailure;
    do {
        int entry = _hashIndex->get(index);
        if (entry == -1) {
            return result;
        }
        const LocationRecord *location = &((const LocationRecord *)_locations->getArray())[entry];
        if (location->address == address) {
            if (symbolName != 0) {
                const char *name;
                if ((name = _symbolNames->get(location->name)) != 0) {
                    strncpy(symbolName, name, symbolNameMaxLen);
                } else {
                    *symbolName = 0;
                }
            }
            symbolOffset = location->offset;
            if (sourceFileName != 0) {
                const char *file;
                if ((file = _sourceFileNames->get(location->file)) != 0) {
                    strncpy(sourceFileName, file, sourceFileNameMaxLen);
                } else {
                    *sourceFileName = 0;
                }
            }
            sourceLine = location->line;
            result = g_resultSuccess;
            break;
        }
        index++;
        if (index >= size) {
            index = 0;
        }
        tries++;
    } while (tries < size);
    return result;
}

int igLocationTable::appendUnique(igCodeAddress address, const char *symbolName, int symbolOffset, const char *sourceFileName,
                                  int sourceLine)
{
    int index = find(address);
    if (index != -1) {
        return index;
    }
    return append(address, symbolName, symbolOffset, sourceFileName, sourceLine);
}

/* The index the location is stored at, or the one its address has already. Its symbol name and source file are
 * offsets into their tables, -1 for none. */
int igLocationTable::append(igCodeAddress address, const char *symbolName, int symbolOffset, const char *sourceFileName, int sourceLine)
{
    int index = find(address);
    if (index != -1) {
        return index;
    }
    int name = -1;
    int file = -1;
    index = _locations->getCount() / kLocationWords;
    if (symbolName != 0 && *symbolName != 0) {
        name = _symbolNames->appendUnique(symbolName);
    }
    if (sourceFileName != 0 && *sourceFileName != 0) {
        file = _sourceFileNames->appendUnique(sourceFileName);
    }
    LocationRecord location;
    location.name = name;
    location.offset = symbolOffset;
    location.file = file;
    location.line = sourceLine;
    location.address = address;
    if (_locations->getCount() + kLocationWords > _locations->getCapacity()) {
        _locations->setCapacity(_locations->getCapacity() * 2);
    }
    _locations->append(kLocationWords, (const unsigned int *)&location);
    addHashLocation(address, index);
    return index;
}

int igLocationTable::hash(igCodeAddress address) const
{
    unsigned int hashCapacity = _hashCapacity;
    if (hashCapacity != 0) {
        return address % hashCapacity;
    }
    return 0;
}

/* Enters a location in the hash index. When half the index is searched in vain the index doubles, which enters all the
 * locations anew, this one too: false then. */
bool igLocationTable::addHashLocation(igCodeAddress address, int locationOffset)
{
    int tries = 0;
    int size = _hashIndex->getCount();
    int maxTries = size / 2;
    if (size != 0) {
        int index = hash(address);
        igIntListNoClean *hashIndex = _hashIndex;
        for (;;) {
            if (hashIndex->get(index) == -1) {
                hashIndex->set(index, locationOffset);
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

/* Gives the hash index `size` buckets and enters every location. */
void igLocationTable::rehash(int size)
{
    setHashCapacity(size);
    _hashIndex->setCapacity(size);
    _hashIndex->setCount(size);
    _hashIndex->setAll(-1);
    const LocationRecord *start = (const LocationRecord *)_locations->getArray();
    const LocationRecord *end = start + _locations->getCount() / kLocationWords;
    for (const LocationRecord *location = start; location < end; location++) {
        if (!addHashLocation(location->address, location - start)) {
            break;    /* a larger index was made meanwhile */
        }
    }
}
}
}
