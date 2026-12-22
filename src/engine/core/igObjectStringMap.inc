namespace Gap {
namespace Core {

void igObjectStringMap::addObject(const char *name, igObject *object)
{
    igSmartPointer<igNamedObject> entry = igNamedObject::_instantiateRefFromPool(getMemoryPool());
    entry->setName(name);
    _names->append(entry);
    _data->append(object);
}

igObject *igObjectStringMap::findObject(const char *name) const
{
    int index = find(name);
    if (index == -1) {
        return 0;
    }
    return _data->get(index);
}

int igObjectStringMap::find(const char *name) const
{
    igObject *entry = _names->search((igStringMetaField *)igNamedObject::k_name, name);
    if (entry == 0) {
        return -1;
    }
    return _names->find((igNamedObject *)entry, 0);
}

int igObjectStringMap::getCount() const
{
    return _names->getCount();
}

igObject *igObjectStringMap::getObject(int index)
{
    return _data->get(index);
}

const char *igObjectStringMap::getObjectName(int index)
{
    igNamedObject *entry = _names->get(index);
    if (entry == 0) {
        return 0;
    }
    return entry->getName();
}

void igObjectStringMap::removeAll()
{
    _names->removeAll();
    _data->removeAll();
}

/* The last entry takes the place of the one removed.
 * matching construct: each list's set, set and remove written out over its array. Through the lists' members 29 of the
 * 199 words differ: retail keeps the count and takes the last entry at -4 from it, their get does not. */
void igObjectStringMap::removeByIndex(int index)
{
    igObject *released;
    igObjectList *valuesEnd;
    int lastNameIndex;
    igObjectList *namesTail;
    int lastValueIndex;
    igObjectList *valuesTail;
    int count;
    igObject *lastName;
    igObject *lastValue;
    igObjectList *names;
    igObjectList *values;
    int countBytes;
    igObjectList *namesEnd;
    int indexBytes;

    count = getCount();
    values = _data.p;
    countBytes = 4 * count;
    lastValue = *(igObject **)((char *)values->_data + countBytes - 4);
    igObject::ref(lastValue);
    indexBytes = 4 * index;
    released = *(igObject **)((char *)values->_data + indexBytes);
    igObject::release(released);
    if (values->_count && index >= 0 && index < values->_count) {
        *(igObject **)((char *)values->_data + indexBytes) = lastValue;
    }
    valuesEnd = _data.p;
    released = *(igObject **)(countBytes + (char *)valuesEnd->_data - 4);
    igObject::release(released);
    if (valuesEnd->_count && count - 1 >= 0 && count - 1 < valuesEnd->_count) {
        *(igObject **)((char *)(countBytes + (int)valuesEnd->_data) - 4) = 0;
    }
    valuesTail = _data.p;
    lastValueIndex = valuesTail->_count - 1;
    released = *(igObject **)(valuesTail->_data + lastValueIndex * 4);
    igObject::release(released);
    List_RemoveWordAt((igDataList *)valuesTail, lastValueIndex);
    *(igObject **)(valuesTail->_data + 4 * valuesTail->_count) = 0;
    names = (igObjectList *)_names.p;
    lastName = *(igObject **)(countBytes + (char *)names->_data - 4);
    igObject::ref(lastName);
    released = *(igObject **)((char *)names->_data + indexBytes);
    igObject::release(released);
    if (names->_count && index >= 0 && index < names->_count) {
        *(igObject **)(indexBytes + (char *)names->_data) = lastName;
    }
    namesEnd = (igObjectList *)_names.p;
    released = *(igObject **)((char *)namesEnd->_data + countBytes - 4);
    igObject::release(released);
    if (namesEnd->_count && count - 1 >= 0 && count - 1 < namesEnd->_count) {
        *(igObject **)((char *)(countBytes + (int)namesEnd->_data) - 4) = 0;
    }
    namesTail = (igObjectList *)_names.p;
    lastNameIndex = namesTail->_count - 1;
    released = *(igObject **)(namesTail->_data + 4 * lastNameIndex);
    igObject::release(released);
    List_RemoveWordAt((igDataList *)namesTail, lastNameIndex);
    *(igObject **)(namesTail->_data + namesTail->_count * 4) = 0;
}
}
}
