namespace Gap {
namespace Gfx {

unsigned int igIndexArray::configure(unsigned int num, unsigned int usageFlags, IG_GFX_INDEX_DATA_SIZE dataSize, igVisualContext *context)
{
    unsigned int size;

    if (_indexData != 0) {
        return 0;
    }
    _numIndices = num;
    _dataSize = dataSize;
    _usageFlags = usageFlags;
    if (dataSize == IG_GFX_INDEX_SIZE_16_BIT) {
        size = _numIndices * 2;
    } else {
        size = _numIndices * 4;
    }
    if (_memPool == 0) {
        _memPool = getMemoryPool();
    }
    _indexData = (unsigned char *)_memPool.p->malloc(size);
    return size;
}

unsigned int igIndexArray::reconfigure(unsigned int num, unsigned int usageFlags, IG_GFX_INDEX_DATA_SIZE dataSize, igVisualContext *context)
{
    unsigned int i;

    unsigned int count = _numIndices;
    count = count < num ? count : num;
    unsigned int *oldIndices32 = 0;
    unsigned short *oldIndices16 = 0;
    reset();
    /* A bug of the original: the old indices are taken to have the new size, so a change of size converts them wrongly. */
    if (dataSize == IG_GFX_INDEX_SIZE_16_BIT) {
        oldIndices16 = (unsigned short *)_indexData;
    } else {
        oldIndices32 = (unsigned int *)_indexData;
    }
    _indexData = 0;
    _numIndices = 0;
    unsigned int result = configure(num, usageFlags, dataSize, context);
    if (oldIndices16 != 0) {
        if (dataSize == IG_GFX_INDEX_SIZE_16_BIT) {
            memcpy(_indexData, oldIndices16, count * 2);
        } else {
            unsigned int *indices32 = (unsigned int *)_indexData;
            for (i = 0; i < count; i++) {
                indices32[i] = oldIndices16[i];
            }
        }
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)oldIndices16);
    } else {
        if (dataSize == IG_GFX_INDEX_SIZE_32_BIT) {
            memcpy(_indexData, oldIndices32, count * 4);
        } else {
            unsigned short *indices16 = (unsigned short *)_indexData;
            for (i = 0; i < count; i++) {
                indices16[i] = oldIndices32[i];
            }
        }
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)oldIndices32);
    }
    cache();
    return result;
}

void igIndexArray::setIndex16(unsigned int indexNumber, unsigned short value)
{
    ((unsigned short *)_indexData)[indexNumber] = value;
}

void igIndexArray::setIndex32(unsigned int indexNumber, unsigned int value)
{
    ((unsigned int *)_indexData)[indexNumber] = value;
}

/* A bug of the original: this and getIndex cut the position of a 16-bit index to 16 bits. */
void igIndexArray::setIndex(unsigned int indexNumber, unsigned int value)
{
    switch (_dataSize) {
    case IG_GFX_INDEX_SIZE_32_BIT:
        setIndex32(indexNumber, value);
        break;
    case IG_GFX_INDEX_SIZE_16_BIT:
        setIndex16((unsigned short)indexNumber, value);
        break;
    }
}

unsigned short igIndexArray::getIndex16(unsigned int indexNumber)
{
    return ((unsigned short *)_indexData)[indexNumber];
}

unsigned int igIndexArray::getIndex32(unsigned int indexNumber)
{
    return ((unsigned int *)_indexData)[indexNumber];
}

unsigned int igIndexArray::getIndex(unsigned int indexNumber)
{
    switch (_dataSize) {
    case IG_GFX_INDEX_SIZE_32_BIT:
        return getIndex32(indexNumber);
    case IG_GFX_INDEX_SIZE_16_BIT:
        return getIndex16((unsigned short)indexNumber);
    default:
        return 0;
    }
}

unsigned short *igIndexArray::getEditableIndices16(unsigned int editFlags, unsigned int startIndex, unsigned int num)
{
    return (unsigned short *)_indexData + startIndex;
}

unsigned int *igIndexArray::getEditableIndices32(unsigned int editFlags, unsigned int startIndex, unsigned int num)
{
    return (unsigned int *)_indexData + startIndex;
}

void igIndexArray::commitIndexEdits(unsigned short *indices, unsigned int commitFlags, unsigned int startIndex, unsigned int num) {

}

void igIndexArray::commitIndexEdits(unsigned int *indices, unsigned int commitFlags, unsigned int startIndex, unsigned int num) {

}
}
}
