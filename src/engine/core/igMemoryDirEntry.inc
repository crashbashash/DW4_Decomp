namespace Gap {
namespace Core {

void igMemoryDirEntry::setMemType(igMetaField *type)
{
    __internalObjectList *l;
    int i;
    int n;
    igObject *o;
    igMetaObject *r;

    _memType = type;
    if (type != 0) {
        l = igMetaField::getMetaFieldTypes();
        n = l->_count;
        for (i = 0; i < n; i++) {
            o = l->_data[i];
            r = o->getMeta();
            if (r == type->getMeta()) {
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

void igMemoryDirEntry::readSetup(igIGBFile *file) {
    igMetaFieldList *fields = file->_metaFieldListInFile;
    int align = 16;
    igSmartPointer<igIntList> alignments(file->_alignmentListInFile);
    igMemoryPool *pool;

    if (0 <= _alignmentTypeIndex) {
        align = alignments->get(_alignmentTypeIndex);
    } else if (fields != 0) {
        if (0 <= _memTypeIndex) {
            _memType = fields->get(_memTypeIndex);
            align = _memType->computeRequiredAlignment();
        }
    }
    if ((_memoryPoolHandle == -1) || (_memoryPoolHandle == 1) || (_memoryPoolHandle == 2)) {
        pool = file->_dataMemoryPool;
    } else {
        pool = igGetMemoryPool(_memoryPoolHandle);
        if (pool == 0) {
            pool = file->_dataMemoryPool;
        }
    }
    if (align < 5) {
        file->setRef(_index, pool->malloc(_memSize));
    } else {
        file->setRef(_index, pool->mallocAligned(_memSize, align & 0xFFFF));
    }
}

void igMemoryDirEntry::writeMemorySpecial(igIGBFile *file) {
    int s4 = file->_chunkSize;
    int s3 = file->_memoryBufferPlace;
    int s6 = file->_memoryBytesCopied;
    int s2 = file->_bytesRemainingInChunk;
    char *s8 = file->_chunk;
    int cnt = _memSize;
    igMetaField *s1 = _memType;
    int esz = s1->_size;
    int per = cnt / esz;
    int s0, s7, i;
    char *src;
    int j;
    char *dst;
    int t0, t1, t2;
    if (((s1->isOfType(igRefMetaField::getClassMeta()) != 0) ^ 1) && file->_endianSwap != 0) {
        s1->endianSwapMemory(_ref, per);
    }
    s7 = 0;
    i = 0;
    src = (char *)_ref;
    while (i < cnt) {
        t0 = cnt - i;
        s0 = (t0 < s2) ? t0 : s2;
        if (s1->isOfType(igRefMetaField::getClassMeta()) != 0) {
            int q = s0 / esz;
            t1 = per - s7;
            s7 = (t1 < q) ? t1 : q;
            dst = s8 + s3;
            for (j = 0; j < s7; j++) {
                s1->writeRawFieldMemory(src + j * esz, dst + j * esz, file, file->_endianSwap);
            }
        } else {
            memcpy(s8 + s3, src, s0);
        }
        src += s0;
        s3 = (s3 + s0) % s4;
        s2 -= s0;
        i += s0;
        if (s2 == 0) {
            s6 += s4 * file->_file->fwrite(s8, s4, 1);
            t2 = file->_memoryRefBufferSize - s6;
            s2 = (t2 < s4) ? t2 : s4;
            s4 = s2;
        }
    }
    if (s4 != 0) {
        s0 = ((s3 + 3) & ~3) % s4;
        s2 = s2 - (s0 - s3);
        if (s0 < s3) {
            s6 += s4 * file->_file->fwrite(s8, s4, 1);
            t2 = file->_memoryRefBufferSize - s6;
            s2 = (t2 < s4) ? t2 : s4;
            s4 = s2;
        }
        if (((s1->isOfType(igRefMetaField::getClassMeta()) != 0) ^ 1) && file->_endianSwap != 0) {
            s1->endianSwapMemory(_ref, per);
        }
        file->_memoryBytesCopied = s6;
        file->_bytesRemainingInChunk = s2;
        file->_memoryBufferPlace = s0;
        file->_chunkSize = s4;
    }
}

/* Adds this block to the sizes and counts of the file about to be written, its size rounded up to a word. */
void igMemoryDirEntry::writeComputeBufferSize(igIGBFile *file) {
    file->_memoryRefCount = file->_memoryRefCount + 1;
    file->_memoryRefBufferSize = file->_memoryRefBufferSize + ((_memSize + 3) & ~3);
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
    int s6;
    int s8;
    char *s7;
    int s4;
    int s3;
    int s2;
    int s1;
    char *base;
    int s0;
    int t;
    s6 = 0;
    s8 = _memSize;
    s7 = (char *)_ref;
    s4 = file->_chunkSize;
    s3 = file->_memoryBufferPlace;
    s2 = file->_memoryBytesCopied;
    s1 = file->_bytesRemainingInChunk;
    base = file->_chunk;
    while (s6 < s8) {
        if (s1 == 0) {
            t = file->_memoryRefBufferSize;
            if (t < s4 + s2) {
                s4 = t - s2;
            }
            s2 += s4 * file->_file->fread(base, s4, 1);
            s1 = s4;
        }
        s0 = s8 - s6;
        s0 = s0 < s1 ? s0 : s1;
        memcpy(s7, base + s3, s0);
        s7 += s0;
        s1 -= s0;
        s6 += s0;
        s3 = (s3 + s0) % s4;
    }
    t = s3;
    if (s4 > 0) {
        s3 = ((s3 + 3) & ~3) % s4;
    }
    s1 = s1 - (s3 - t);
    if (s3 < t) s1 = 0;
    file->_chunkSize = s4;
    file->_memoryBufferPlace = s3;
    file->_memoryBytesCopied = s2;
    file->_bytesRemainingInChunk = s1;
}

void igMemoryDirEntry::readFinishConstruction(bool doMakeConcrete)
{

}

void igMemoryDirEntry::readReadVersion3(igIGBFile *igb)
{
    readRead(igb);
}

void igMemoryDirEntry::readRead(igIGBFile *igb) {
    igMetaField *f = igb->_metaFieldListInFile->get(_memTypeIndex);
    _memType = f;
    if (((f->isOfType(igRefMetaField::getClassMeta()) != 0) ^ 1) && igb->_endianSwap != 0) {
        f->endianSwapMemory(_ref, _memSize / f->_size);
    }
    if (f->isOfType(igRefMetaField::getClassMeta()) != 0) {
        int esize = f->_size;
        int count = _memSize / esize;
        char *base = (char *)_ref;
        bool saved = 0;
        int isSwap = f->isOfType(igObjectRefMetaField::getClassMeta()) & 0xff;
        int i;
        if (isSwap != 0) {
            saved = ((igObjectRefMetaField *)f)->_refCounted;
            ((igObjectRefMetaField *)f)->_refCounted = _refCounted;
        }
        for (i = 0; i < count; i++) {
            void *p = base + i * esize;
            f->readRawFieldMemory(p, p, igb, igb->_endianSwap);
        }
        if (isSwap != 0) {
            ((igObjectRefMetaField *)f)->_refCounted = saved;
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
