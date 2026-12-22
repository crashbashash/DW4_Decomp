namespace Gap {
namespace Core {
int igCompoundMetaField::computeTypeSize()
{
    return getSize();
}

int igCompoundMetaField::computeRequiredAlignment()
{
    int alignment = 0;

    for (int i = 0; i < _fieldList->_count; i++) {
        int fieldAlignment = _fieldList->get(i)->computeRequiredAlignment();

        if (alignment < fieldAlignment) {
            alignment = fieldAlignment;
        }
    }
    return alignment;
}

void igCompoundMetaField::resetByValue(igObject *src)
{
    for (int i = 0; i < _fieldList->_count; i++) {
        _fieldList->get(i)->resetByValue(src);
    }
}

void igCompoundMetaField::resetByReference(igObject *src)
{
    for (int i = 0; i < _fieldList->_count; i++) {
        _fieldList->get(i)->resetByReference(src);
    }
}

void igCompoundMetaField::construct(igObject *src)
{
    for (int i = 0; i < _fieldList->_count; i++) {
        _fieldList->get(i)->construct(src);
    }
}

void igCompoundMetaField::destruct(igObject *src)
{
    for (int i = 0; i < _fieldList->_count; i++) {
        _fieldList->get(i)->destruct(src);
    }
}

void igCompoundMetaField::commission(igObject *src)
{
    for (int i = 0; i < _fieldList->_count; i++) {
        _fieldList->get(i)->commission(src);
    }
}

void igCompoundMetaField::decommission(igObject *src)
{
    for (int i = 0; i < _fieldList->_count; i++) {
        _fieldList->get(i)->decommission(src);
    }
}

void igCompoundMetaField::copyByValue(igObject *dst, const igObject *src)
{
    for (int i = 0; i < _fieldList->_count; i++) {
        _fieldList->get(i)->copyByValue(dst, src);
    }
}

void igCompoundMetaField::copyByReference(igObject *dst, const igObject *src)
{
    for (int i = 0; i < _fieldList->_count; i++) {
        _fieldList->get(i)->copyByReference(dst, src);
    }
}

void igCompoundMetaField::copyByReset(igObject *dst, const igObject *src)
{
    for (int i = 0; i < _fieldList->_count; i++) {
        _fieldList->get(i)->copyByReset(dst, src);
    }
}

void igCompoundMetaField::copyByNoCopy(igObject *dst, const igObject *src)
{
    for (int i = 0; i < _fieldList->_count; i++) {
        _fieldList->get(i)->copyByNoCopy(dst, src);
    }
}

void igCompoundMetaField::print(const igObject *src, unsigned int deep, const char *indent)
{
    unsigned int count = _fieldList->_count;

    for (unsigned int i = 0; i < count; i++) {
        _fieldList->get(i)->print(src, deep, indent);
    }
}

void igCompoundMetaField::traverse(igObject *obj, igVisitMetaFieldFuncRef visitFunc, void *traversalData)
{
    for (int i = 0; i < _fieldList->_count; i++) {
        _fieldList->get(i)->traverse(obj, visitFunc, traversalData);
    }
}

int igCompoundMetaField::addToDirectory(igObject *obj, igDirectory *dir)
{
    int count = 0;

    for (int i = 0; i < _fieldList->_count; i++) {
        count += _fieldList->get(i)->addToDirectory(obj, dir);
    }
    return count;
}

int igCompoundMetaField::compare(const igObject *obj1, const igObject *obj2) const
{
    for (int i = 0; i < _fieldList->_count; i++) {
        if (_fieldList->get(i)->compare(obj1, obj2) != 0) {
            return -1;
        }
    }
    return 0;
}

bool igCompoundMetaField::isAlikeCompareExactly(const igObject *obj1, const igObject *obj2) const
{
    for (int i = 0; i < _fieldList->_count; i++) {
        if (!_fieldList->get(i)->isAlikeCompareExactly(obj1, obj2)) {
            return false;
        }
    }
    return true;
}

bool igCompoundMetaField::isAlikeCompareDeep(const igObject *obj1, const igObject *obj2) const
{
    for (int i = 0; i < _fieldList->_count; i++) {
        if (!_fieldList->get(i)->isAlikeCompareDeep(obj1, obj2)) {
            return false;
        }
    }
    return true;
}

bool igCompoundMetaField::isAlikeCompareShallow(const igObject *obj1, const igObject *obj2) const
{
    for (int i = 0; i < _fieldList->_count; i++) {
        if (!_fieldList->get(i)->isAlikeCompareShallow(obj1, obj2)) {
            return false;
        }
    }
    return true;
}

bool igCompoundMetaField::isAlikeCompareNoCompare(const igObject *obj1, const igObject *obj2) const
{
    for (int i = 0; i < _fieldList->_count; i++) {
        if (!_fieldList->get(i)->isAlikeCompareNoCompare(obj1, obj2)) {
            return false;
        }
    }
    return true;
}

int igCompoundMetaField::getIoSize(const igObject *obj) const
{
    int size = 0;
    int padding = 0;    /* matching construct: always 0; without it the code differs */

    for (int i = 0; i < _fieldList->_count; i++) {
        size += _fieldList->get(i)->getIoSize(obj) + padding;
    }
    return size;
}

int igCompoundMetaField::writeRawFieldMemory(const void *fieldMem, void *dstMem, igDirectory *dir, bool endianSwap) const
{
    int size = 0;
    int count;

    int base = _offset;
    count = _fieldList->_count;

    for (int i = 0; i < count; i++) {
        igMetaField *field = _fieldList->get(i);
        int offset = field->_offset;

        size += field->writeRawFieldMemory((const char *)fieldMem + offset - base, (char *)dstMem + offset - base,
                                           dir, endianSwap);
    }
    return size;
}

int igCompoundMetaField::readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const
{
    int size = 0;
    int count;

    int base = _offset;
    count = _fieldList->_count;

    for (int i = 0; i < count; i++) {
        igMetaField *field = _fieldList->get(i);
        int offset = field->_offset;

        size += field->readRawFieldMemory((char *)fieldMem + offset - base, (const char *)srcMem + offset - base,
                                          dir, endianSwap);
    }
    return size;
}

void igCompoundMetaField::endianSwapMemory(void *fieldMem, int nFieldElts) const
{
    char *element = (char *)fieldMem;
    igMetaFieldList *fieldList = ((igCompoundMetaField *)getGenericMetaField())->_fieldList;

    for (int i = 0; i < nFieldElts; i++) {
        for (int j = 0; j < fieldList->_count; j++) {
            igMetaField *field = fieldList->get(j);

            field->endianSwapMemory(element + field->_offset, 1);
        }
        element += _size;
    }
}

void igCompoundMetaField::endianSwap(igObject *obj) const
{
    for (int i = 0; i < _fieldList->_count; i++) {
        _fieldList->get(i)->endianSwap(obj);
    }
}

int igCompoundMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int closeLength;
    int openLength = 0;

    sscanf(strVal, "{%n", &openLength);
    igMetaFieldList *fieldList = ((igCompoundMetaField *)getGenericMetaField())->_fieldList;
    for (int i = 0; i < fieldList->_count; i++) {
        igMetaField *field = fieldList->get(i);

        field->setMemoryByString((char *)dstMem + field->_offset, strVal + openLength, dir);
    }
    /* the original matches this against the start of the text, a "{", so closeLength stays unset */
    sscanf(strVal, "}%n", &closeLength);
    return openLength + closeLength;
}

/* The fields' texts, each with a space behind it, between " {  " and " } ". */
igStringRef igCompoundMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    const char *open = " { ";
    const char *close = " } ";
    igMetaFieldList *fieldList = ((igCompoundMetaField *)getGenericMetaField())->_fieldList;
    int count = fieldList->_count;
    igStringRef *strings = (igStringRef *)calloc(count, sizeof(igStringRef));
    int length = 9; /* four characters to open, three to close, the end of the text and one to spare */
    int i;

    for (i = 0; i < count; i++) {
        igMetaField *field = fieldList->get(i);

        strings[i] = field->getStringFromMemory((const char *)srcMem + field->_offset, dir);
        length += strlen(strings[i].p) + 1;
    }
    char *buffer = (char *)malloc(length);
    strcpy(buffer, open);
    char *cursor = buffer + 4;
    buffer[3] = ' '; /* the opening's second space, over the end strcpy wrote */
    for (i = 0; i < count; i++) {
        strcpy(cursor, strings[i].p);
        cursor += strlen(strings[i].p);
        *cursor = ' ';
        cursor++;
    }
    strcpy(cursor, close);
    igStringRef result(buffer);
    free(buffer);
    return result;
}
}
}
