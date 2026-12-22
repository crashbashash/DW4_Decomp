namespace Gap {
namespace Core {

unsigned short igStructMetaField::computeSize()
{
    return _size;
}

int igStructMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    return strlen(strVal);
}

igStringRef igStructMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    return igStringRef(getFieldName());
}

int igStructMetaField::computeRequiredAlignment()
{
    return getAlignment();
}

void igStructMetaField::construct(igObject *src)
{
    if (_cppConstructor != 0) {
        _cppConstructor(getWritableMemory(src));
        return;
    }
    igMetaField::construct(src);
}

void igStructMetaField::destruct(igObject *src)
{
    if (_cppDestructor != 0) {
        _cppDestructor(getWritableMemory(src));
        return;
    }
    igMetaField::destruct(src);
}

void igStructMetaField::resetByValue(igObject *src)
{
    if (_cppConstructor != 0) {
        _cppDestructor(getWritableMemory(src));
        _cppConstructor(getWritableMemory(src));
        return;
    }
    igMetaField::resetByValue(src);
}

void igStructMetaField::resetByReference(igObject *src)
{
    resetByValue(src);
}

bool igStructMetaField::constructPerformsReset() const
{
    return _cppConstructor != 0;
}
}
}
