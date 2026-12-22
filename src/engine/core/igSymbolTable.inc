/* A symbol as _symbols holds it, a list of words. */
struct SymbolRecord {
    int name;   /* its offset in _symbolNames, -1 for none */
    Gap::Core::igCodeAddress address;
    int size;
    int path;   /* its offset in _sourceFileNames */
};
enum { kSymbolWords = sizeof(SymbolRecord) / sizeof(int) };

namespace Gap {
namespace Core {

void igSymbolTable::setCapacity(int capacity)
{
    _capacity = capacity;
}

void igSymbolTable::setHashCapacity(int capacity)
{
    _hashCapacity = capacity;
}

void igSymbolTable::setAddressRange(unsigned int lowAddress, unsigned int highAddress)
{
    _lowAddress = lowAddress;
    _highAddress = highAddress;
    computeHashIncrement();
}

/* Makes room in the tables, which grow when it is not enough: for the names four characters and one place in the hash table
 * for each symbol, for the paths of the source files 4096 characters and 256 places in all. */
void igSymbolTable::activate()
{
    _symbols->setCapacity(_capacity * kSymbolWords);
    rehash(_hashCapacity);
    _symbolNames->setCapacity(_capacity * 4);
    _symbolNames->setHashCapacity(_capacity);
    _symbolNames->activate();
    _sourceFileNames->setCapacity(4096);
    _sourceFileNames->setHashCapacity(256);
    _sourceFileNames->activate();
}

int igSymbolTable::getCount() const
{
    return _symbols->getCount() / kSymbolWords;
}

igResult igSymbolTable::setCount(int count)
{
    _symbols->setCount(count * kSymbolWords);
    return g_resultSuccess;
}

igResult igSymbolTable::get(int index, char *symbolName, int symbolNameMaxLen, igCodeAddress &symbolAddress, int &symbolSize,
                            char *sourceFileName, int sourceFileNameMaxLen)
{
    igResult result = g_resultFailure;
    if (index >= 0 && index * kSymbolWords < _symbols->getCount()) {
        const SymbolRecord *symbol = &((const SymbolRecord *)_symbols->getArray())[index];
        symbolAddress = symbol->address;
        if (symbolName != 0) {
            const char *name;
            if ((name = _symbolNames->get(symbol->name)) != 0) {
                strncpy(symbolName, name, symbolNameMaxLen);
            } else {
                *symbolName = 0;
            }
        }
        symbolSize = symbol->size;
        if (sourceFileName != 0) {
            const char *path;
            if ((path = _sourceFileNames->get(symbol->path)) != 0) {
                strncpy(sourceFileName, path, sourceFileNameMaxLen);
            } else {
                *sourceFileName = 0;
            }
        }
        result = g_resultSuccess;
    } else {
        if (symbolName != 0) {
            *symbolName = 0;
        }
        symbolAddress = 0;
        symbolSize = 0;
        if (sourceFileName != 0) {
            *sourceFileName = 0;
        }
    }
    return result;
}

/* The index of the symbol the address lies in, -1 for none. The buckets follow the addresses (hash), so a symbol that
 * begins before `address` is in this bucket or an earlier one, or further on when its own bucket was taken: the filled
 * buckets from the address's own on are searched first, then the nearest filled ones before it.
 * A symbol of no size holds its own address and the next. */
int igSymbolTable::find(igCodeAddress address)
{
    int first = hash(address);
    int index = first;
    const igIntListNoClean *hashIndex = _hashIndex;
    int entry;
    int size = hashIndex->getCount();
    igCodeAddress end;
    int tries = 0;
    igCodeAddress previousStart;
    for (;;) {
        entry = hashIndex->get(index);
        if (entry == -1) {
            break;
        }
        const SymbolRecord *symbol = &((const SymbolRecord *)_symbols->getArray())[entry];
        igCodeAddress start;
        /* matching construct: both cases add the size (natural, one address and one added when the size is 0: 4 bytes less) */
        if (symbol->size != 0) {
            start = symbol->address;
            end = start + symbol->size;
        } else {
            start = symbol->address;
            end = start + symbol->size + 1;
        }
        if (address >= start && address <= end) {
            return entry;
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
    /* back to the nearest filled bucket */
    int previous = first - 1;
    while (previous > 0) {
        if (hashIndex->get(previous) != -1) {
            break;
        }
        previous--;
    }
    /* and through the filled ones there, as above */
    while (previous > 0) {
        int entry = hashIndex->get(previous);
        if (entry == -1) {
            return -1;
        }
        const SymbolRecord *symbols = (const SymbolRecord *)_symbols->getArray();
        if (symbols[entry].size != 0) {
            previousStart = symbols[entry].address;
            end = previousStart + symbols[entry].size;
        } else {
            previousStart = symbols[entry].address;
            end = previousStart + symbols[entry].size + 1;
        }
        if (address >= previousStart && address <= end) {
            return entry;
        }
        previous--;
    }
    return -1;
}

igResult igSymbolTable::find(igCodeAddress address, char *symbolName, int symbolNameMaxLen, igCodeAddress &symbolAddress,
                             int &symbolSize, char *sourceFileName, int sourceFileNameMaxLen, int &sourceLine)
{
    int index = find(address);
    igResult result = g_resultFailure;
    sourceLine = 0;
    if (index != -1) {
        result = get(index, symbolName, symbolNameMaxLen, symbolAddress, symbolSize, sourceFileName, sourceFileNameMaxLen);
    }
    return result;
}

int igSymbolTable::appendUnique(const char *symbolName, igCodeAddress symbolAddress, int symbolSize, const char *sourceFileName)
{
    int index = find(symbolAddress);
    if (index != -1) {
        return index;
    }
    return append(symbolName, symbolAddress, symbolSize, sourceFileName);
}

/* The index the symbol is stored at. Its name and source file are offsets into their tables, -1 for none. */
int igSymbolTable::append(const char *symbolName, igCodeAddress symbolAddress, int symbolSize, const char *sourceFileName)
{
    int name = -1;
    int path = -1;
    int index = _symbols->getCount() / kSymbolWords;
    if (symbolName != 0 && *symbolName != 0) {
        name = _symbolNames->appendUnique(symbolName);
    }
    if (sourceFileName != 0 && *sourceFileName != 0) {
        path = _sourceFileNames->appendUnique(sourceFileName);
    }
    SymbolRecord symbol;
    symbol.name = name;
    symbol.path = path;
    symbol.address = symbolAddress;
    symbol.size = symbolSize;
    if (_symbols->getCount() + kSymbolWords > _symbols->getCapacity()) {
        _symbols->setCapacity(_symbols->getCapacity() * 2);
    }
    _symbols->append(kSymbolWords, (const unsigned int *)&symbol);
    addHashSymbol(symbolAddress, symbolSize, index);
    return index;
}

int igSymbolTable::hash(igCodeAddress address) const
{
    unsigned int hashCapacity = _hashCapacity;
    int index = 0;
    if (hashCapacity != 0 && _hashIncrement != 0) {
        index = ((address - _lowAddress) / _hashIncrement) % hashCapacity;
    }
    return index;
}

bool igSymbolTable::addHashSymbol(igCodeAddress address, unsigned int size, int symbolOffset)
{
    int tries = 0;
    int bucketCount = _hashIndex->getCount();
    int maxTries = bucketCount / 2;
    if (bucketCount != 0) {
        int index = hash(address);
        igIntListNoClean *hashIndex = _hashIndex;
        for (;;) {
            if (hashIndex->get(index) == -1) {
                hashIndex->set(index, symbolOffset);
                break;
            }
            index++;
            if (index >= bucketCount) {
                index = 0;
            }
            tries++;
            if (tries >= maxTries) {
                rehash(bucketCount * 2);
                return false;
            }
        }
    }
    return true;
}

/* Gives the hash index `size` buckets and enters every symbol. */
void igSymbolTable::rehash(int size)
{
    setHashCapacity(size);
    _hashIndex->setCapacity(size);
    _hashIndex->setCount(size);
    _hashIndex->setAll(-1);
    computeHashIncrement();
    const SymbolRecord *start = (const SymbolRecord *)_symbols->getArray();
    const SymbolRecord *end = start + _symbols->getCount() / kSymbolWords;
    for (const SymbolRecord *symbol = start; symbol < end; symbol++) {
        if (!addHashSymbol(symbol->address, symbol->size, symbol - start)) {
            break;
        }
    }
}
}
}
