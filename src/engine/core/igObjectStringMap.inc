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

/* Removes an entry; the last one takes its place, in the objects (_data) and then in the names. In each of the two lists:
 * the last element is set at `index`, 0 is set at the end, and the last place is removed. Setting releases what was
 * there; an index outside the list sets nothing.
 * matching construct: these set, set and remove written out over each list's array. Written with the lists' members, the
 * two offsets have each other's register (12 of 199 words). */
void igObjectStringMap::removeByIndex(int index)
{
    igObjectList *valuesEnd;
    int lastNameIndex;
    int lastValueIndex;
    igObjectList *valuesTail;
    int count;
    igObject *lastName;
    igObject *lastValue;
    igObjectList *names;
    igObjectList *values;

    count = getCount();
    /* the objects: the last one to `index` */
    values = _data.p;
    int countBytes = 4 * count;
    lastValue = *(igObject **)((char *)values->_data + countBytes - 4);
    igObject::ref(lastValue);
    int indexBytes = 4 * index;
    igObject *released = *(igObject **)((char *)values->_data + indexBytes);
    igObject::release(released);
    if (values->_count && index >= 0 && index < values->_count) {
        *(igObject **)((char *)values->_data + indexBytes) = lastValue;
    }
    /* 0 at the end */
    valuesEnd = _data.p;
    released = *(igObject **)(countBytes + (char *)valuesEnd->_data - 4);
    igObject::release(released);
    if (valuesEnd->_count && count - 1 >= 0 && count - 1 < valuesEnd->_count) {
        *(igObject **)((char *)(countBytes + (int)valuesEnd->_data) - 4) = 0;
    }
    /* the last place away */
    valuesTail = _data.p;
    lastValueIndex = valuesTail->_count - 1;
    released = *(igObject **)(valuesTail->_data + lastValueIndex * 4);
    igObject::release(released);
    List_RemoveWordAt((igDataList *)valuesTail, lastValueIndex);
    *(igObject **)(valuesTail->_data + 4 * valuesTail->_count) = 0;

    /* the names, in the same three steps */
    names = (igObjectList *)_names.p;
    lastName = *(igObject **)(countBytes + (char *)names->_data - 4);
    igObject::ref(lastName);
    released = *(igObject **)((char *)names->_data + indexBytes);
    igObject::release(released);
    if (names->_count && index >= 0 && index < names->_count) {
        *(igObject **)(indexBytes + (char *)names->_data) = lastName;
    }
    igObjectList *namesEnd = (igObjectList *)_names.p;
    released = *(igObject **)((char *)namesEnd->_data + countBytes - 4);
    igObject::release(released);
    if (namesEnd->_count && count - 1 >= 0 && count - 1 < namesEnd->_count) {
        *(igObject **)((char *)(countBytes + (int)namesEnd->_data) - 4) = 0;
    }
    igObjectList *namesTail = (igObjectList *)_names.p;
    lastNameIndex = namesTail->_count - 1;
    released = *(igObject **)(namesTail->_data + 4 * lastNameIndex);
    igObject::release(released);
    List_RemoveWordAt((igDataList *)namesTail, lastNameIndex);
    *(igObject **)(namesTail->_data + namesTail->_count * 4) = 0;
}
}
}
