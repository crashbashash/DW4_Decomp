namespace Gap {
namespace Core {
void igMemoryDirEntry::setMemType(igMetaField *type)
{
    __internalObjectList *types;
    int i;

    _memType = type;
    if (type != 0) {
        types = igMetaField::getMetaFieldTypes();
        int count = types->_count;
        for (i = 0; i < count; i++) {
            if (types->_data[i]->getMeta() == type->getMeta()) {
                _memTypeIndex = i;
                return;
            }
        }
    }
}

int igMemoryDirEntry::refNeedsEntryForPostFileReadCleanup()
{
    return _memType->isOfType(igRefMetaField::getClassMeta());
}

/* Takes the memory the entry's data will be read into: aligned as the file's list of alignments says, else as the type of
 * its elements needs, and from the pool the file names, else from the file's pool for data. */
void igMemoryDirEntry::readSetup(igIGBFile *file) {
    igMetaFieldList *fields = file->_metaFieldListInFile;
    int alignment = 16; /* when the file says nothing */
    igSmartPointer<igIntList> alignments(file->_alignmentListInFile);
    igMemoryPool *pool;

    if (0 <= _alignmentTypeIndex) {
        alignment = alignments->get(_alignmentTypeIndex);
    } else if (fields != 0) {
        if (0 <= _memTypeIndex) {
            _memType = fields->get(_memTypeIndex);
            alignment = _memType->computeRequiredAlignment();
        }
    }
    if (_memoryPoolHandle == -1 || _memoryPoolHandle == kIGMemoryPoolHandleDefaultID || _memoryPoolHandle == kIGMemoryPoolHandleCurrentID) {
        pool = file->_dataMemoryPool;
    } else {
        pool = igGetMemoryPool(_memoryPoolHandle);
        if (pool == 0) {
            pool = file->_dataMemoryPool;
        }
    }
    if (alignment <= 4) { /* a word's, which every block has */
        file->setRef(_index, pool->malloc(_memSize));
    } else {
        file->setRef(_index, pool->mallocAligned(_memSize, alignment & 0xFFFF)); /* the parameter is an unsigned short */
    }
}

/* Whether a memory type is a plain value, not a reference to an object, a block or a string. */
static inline int isPlainValue(igMetaField *type) {
    return (type->isOfType(igRefMetaField::getClassMeta()) != 0) ^ 1;
}

/* Appends this memory block to the file's memory section, which goes through a buffer of one chunk: a full chunk is
 * written out and the buffer begins again. The chunk's place, what is left of it and what has been written are carried
 * in the file object from block to block; the last chunk is as short as the section's rest. For the other byte order
 * plain values are swapped in the block itself and swapped back afterwards; references are written one by one in the
 * form they have in a file, an object as the index of its entry, and swapped on the way.
 * A bug of the original: the block that ends the section exactly is not swapped back. */
void igMemoryDirEntry::writeMemorySpecial(igIGBFile *file) {
    int chunkSize = file->_chunkSize;
    int place = file->_memoryBufferPlace;
    int copied = file->_memoryBytesCopied;
    int remaining = file->_bytesRemainingInChunk;
    char *chunk = file->_chunk;
    int size = _memSize;
    igMetaField *type = _memType;
    int elementSize = type->_size;
    int elementCount = size / elementSize;
    int bytes, elements, done, paddedPlace;
    char *src;
    int i;
    int left, elementsLeft, fileLeft;
    if (isPlainValue(type) && file->_endianSwap) {
        type->endianSwapMemory(_ref, elementCount);
    }
    elements = 0;
    done = 0;
    src = (char *)_ref;
    while (done < size) {
        left = size - done;
        bytes = left < remaining ? left : remaining;
        if (type->isOfType(igRefMetaField::getClassMeta()) != 0) {
            int fitting = bytes / elementSize;
            elementsLeft = elementCount - elements;
            elements = elementsLeft < fitting ? elementsLeft : fitting;
            char *dst = chunk + place;
            for (i = 0; i < elements; i++) {
                type->writeRawFieldMemory(src + i * elementSize, dst + i * elementSize, file, file->_endianSwap);
            }
        } else {
            memcpy(chunk + place, src, bytes);
        }
        src += bytes;
        place = (place + bytes) % chunkSize;
        remaining -= bytes;
        done += bytes;
        if (remaining == 0) { /* the chunk is full */
            copied += chunkSize * file->_file->fwrite(chunk, chunkSize, 1);
            fileLeft = file->_memoryRefBufferSize - copied;
            remaining = fileLeft < chunkSize ? fileLeft : chunkSize;
            chunkSize = remaining;
        }
    }
    if (chunkSize != 0) { /* 0 when the section is complete */
        /* the next block starts at a whole word; back at 0 when that fills the chunk */
        paddedPlace = ((place + 3) & ~3) % chunkSize;
        remaining -= paddedPlace - place;
        if (paddedPlace < place) {
            copied += chunkSize * file->_file->fwrite(chunk, chunkSize, 1);
            fileLeft = file->_memoryRefBufferSize - copied;
            remaining = fileLeft < chunkSize ? fileLeft : chunkSize;
            chunkSize = remaining;
        }
        if (isPlainValue(type) && file->_endianSwap) {
            type->endianSwapMemory(_ref, elementCount);
        }
        file->_memoryBytesCopied = copied;
        file->_bytesRemainingInChunk = remaining;
        file->_memoryBufferPlace = paddedPlace;
        file->_chunkSize = chunkSize;
    }
}

/* Adds this block to the sizes and counts of the file about to be written, its size rounded up to a word. */
void igMemoryDirEntry::writeComputeBufferSize(igIGBFile *file) {
    file->_memoryRefCount++;
    file->_memoryRefBufferSize += (_memSize + 3) & ~3;
}
}
}

static inline igObjectList *asEntryList(igObject *object) {
    if (object != 0 && object->isOfType(igObjectList::getClassMeta()) != 0) return (igObjectList *)object;
    return 0;
}

namespace Gap {
namespace Core {
igDirEntry *igMemoryDirEntry::share(igIGBFile *file) {
    igSmartPointer<igObjectList> lists(file->_entryPool);
    if (lists.p == 0) return this;
    int index = getMeta()->_index;
    if (lists->_count <= index) {
        lists->setCount(index + 1);
        lists->set(index, 0);
    }
    igSmartPointer<igObjectList> entries(asEntryList(lists->get(index)));
    if (entries.p == 0) {
        entries = igObjectList::_instantiateRefFromPool(file->_temporaryMemoryPool);
        lists->set(index, entries);
    }
    int i;
    int count = entries->_count;
    _index = -1;
    igObjectList *list = entries.p;
    for (i = 0; i < count; i++) {
        /* an entry already in the list with the same description stands for this one too */
        igMemoryDirEntry *entry = (igMemoryDirEntry *)list->get(i);
        if (entry->_memTypeIndex == _memTypeIndex && entry->_memSize == _memSize &&
            entry->_refCounted == _refCounted && entry->_memoryPoolHandle == _memoryPoolHandle &&
            entry->_alignmentTypeIndex == _alignmentTypeIndex) {
            return entry;
        }
    }
    list->append(this);
    return this;
}

void igMemoryDirEntry::readMemorySpecial(igIGBFile *file) {
    int done = 0;
    int size = _memSize;
    char *dst = (char *)_ref;
    int chunkSize = file->_chunkSize;
    int place = file->_memoryBufferPlace;
    int copied = file->_memoryBytesCopied;
    int remaining = file->_bytesRemainingInChunk;
    char *base = file->_chunk;
    while (done < size) {
        if (remaining == 0) {
            int fileSize = file->_memoryRefBufferSize;
            if (fileSize < chunkSize + copied) {
                chunkSize = fileSize - copied;
            }
            copied += chunkSize * file->_file->fread(base, chunkSize, 1);
            remaining = chunkSize;
        }
        int left = size - done;
        int bytes = left < remaining ? left : remaining;
        memcpy(dst, base + place, bytes);
        dst += bytes;
        remaining -= bytes;
        done += bytes;
        place = (place + bytes) % chunkSize;
    }
    int end = place;
    if (chunkSize > 0) {
        place = ((place + 3) & ~3) % chunkSize;
    }
    remaining -= place - end;
    if (place < end) remaining = 0;
    file->_chunkSize = chunkSize;
    file->_memoryBufferPlace = place;
    file->_memoryBytesCopied = copied;
    file->_bytesRemainingInChunk = remaining;
}

void igMemoryDirEntry::readFinishConstruction(bool doMakeConcrete)
{
}

void igMemoryDirEntry::readReadVersion3(igIGBFile *file)
{
    readRead(file);
}

/* The data is read. Plain elements only change their byte order; elements that refer to objects or memory hold the indices
 * of directory entries, and each becomes the entry's reference. */
void igMemoryDirEntry::readRead(igIGBFile *file) {
    igMetaField *type = file->_metaFieldListInFile->get(_memTypeIndex);
    _memType = type;
    if (isPlainValue(type) && file->_endianSwap) {
        type->endianSwapMemory(_ref, _memSize / type->_size);
    }
    if (type->isOfType(igRefMetaField::getClassMeta()) != 0) {
        int elementSize = type->_size;
        int count = _memSize / elementSize;
        char *base = (char *)_ref;
        /* the field reads as counted or not as this entry says */
        bool saved = 0;
        int holdsObjects = type->isOfType(igObjectRefMetaField::getClassMeta()) & 0xff;
        if (holdsObjects != 0) {
            saved = ((igObjectRefMetaField *)type)->_refCounted;
            ((igObjectRefMetaField *)type)->_refCounted = _refCounted;
        }
        for (int i = 0; i < count; i++) {
            void *element = base + i * elementSize;
            type->readRawFieldMemory(element, element, file, file->_endianSwap);
        }
        if (holdsObjects != 0) {
            ((igObjectRefMetaField *)type)->_refCounted = saved;
        }
    }
}

void igMemoryDirEntry::setMemoryPoolHandle(int memoryPoolHandle) {
    _memoryPoolHandle = memoryPoolHandle;
}

int igMemoryDirEntry::getMemoryPoolHandle() {
    return _memoryPoolHandle;
}
}
}
