namespace Gap {
namespace Core {

void igObjectList::setAll(igObject *object)
{
    int count = _count;
    if (object != 0) {
        for (int i = 0; i < count; i++) {
            object->ref();
        }
    }
    for (int j = 0; j < count; j++) {
        igObject *element = get(j);
        igObject::release(element);
    }
    int newCount = _count;
    igObject **data = (igObject **)_data;
    for (int k = 0; k < newCount; k++) {
        data[k] = object;
    }
}

void igObjectList::clearAll()
{
    int count = _count;
    for (int i = 0; i < count; i++) {
        igObject *element = get(i);
        igObject::release(element);
    }
    if (_count != 0) {
        memset(_data, 0, _count * sizeof(igObject *));
    }
}

void igObjectList::append(igObject *object)
{
    igObject::ref(object);
    int count = _count;
    if (count < _capacity) {
        _count = count + 1;
        Parent::get(count) = object;
        return;
    }
    resizeAndSetCount4For1((int)object);
}

void igObjectList::concatenate(const igObjectList *list)
{
    igObject *const *data = list->getArray();
    int count = list->_count;

    for (int i = 0; i < count; i++) {
        igObject *object = data[i];
        igObject::ref(object);
    }
    append4(list->_count, list->_data);
}

void igObjectList::setCount(int newCount)
{
    int oldCount = _count;
    if (newCount <= oldCount) {
        for (int j = newCount; j < oldCount; j++) {
            igObject *element = get(j);
            igObject::release(element);
        }
        for (int k = newCount; k < oldCount; k++) {
            Parent::get(k) = 0;
        }
        _count = newCount;
        return;
    }
    if (newCount >= 0) {
        if (newCount <= _capacity) {
            _count = newCount;
        } else {
            resizeAndSetCount(newCount, sizeof(igObject *));
        }
    }
    memset(_data + oldCount * sizeof(igObject *), 0, (newCount - oldCount) * sizeof(igObject *));
}

igResult igObjectList::removeByValue(const igObject *obj, int startIndex)
{
    int i = find(obj, startIndex);

    if (i >= 0) {
        igObject *element = get(i);
        unsigned int index = i;
        igObject::release(element);
        remove4(index);
        Parent::get(_count) = 0;
        return g_resultSuccess;
    }
    return g_resultFailure;
}

int igObjectList::removeAllByValue(const igObject *obj, int startIndex)
{
    int removed = 0;
    int i = find(obj, startIndex);

    while (i >= 0) {
        igObject *element = get(i);
        igObject::release(element);
        remove4(i);
        Parent::get(_count) = 0;
        removed++;
        i = find(obj, i);
    }
    return removed;
}

int igObjectList::appendUnique(igObject *obj)
{
    int index = find(obj, 0);

    if (index == -1) {
        index = getCount();
        append(obj);
    }
    return index;
}

igObject *igObjectList::search(igStringMetaField *field, const char *name) const
{
    int i;

    if (field == 0 || name == 0) {
        return 0;
    }
    int count = _count;
    for (i = 0; i < count; i++) {
        igObject *item = get(i);
        const char *text = field->get(item);
        if (text != 0 && strcmp(text, name) == 0) {
            return item;
        }
    }
    return 0;
}

igObject *igObjectList::search(igObjectRefMetaField *field, const igObject *obj) const
{
    int i;

    int count = _count;
    if (field == 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        igObject *item = get(i);
        if (item != 0) {
            if (field->get(item) == obj) {
                return item;
            }
        }
    }
    return 0;
}

igObject *igObjectList::sortedSearch(const igRefMetaField *field, const void *val) const
{
    if (field == 0) {
        return 0;
    }
    int index = fastBinaryFind(field, val);
    if (index >= _count) {
        return 0;
    }
    igObject *item = get(index);
    if (field->get(item) != val) {
        return 0;
    }
    return item;
}

int igObjectList::fastBinaryFind(const igRefMetaField *field, const void *val) const
{
    int lo;
    igObject *item;

    if (field == 0) {
        return -1;
    }
    int count = _count;
    if (count <= 0) {
        return 0;
    }
    int hi = count - 1;
    lo = 0;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        item = get(mid);
        const void *key = field->get(item);
        if (key < val) {
            lo = mid + 1;
        } else if (val < key) {
            hi = mid - 1;
        } else {
            return mid;
        }
    }
    item = get(lo);
    if (field->get(item) < val) {
        return lo + 1;
    }
    return lo;
}

void igObjectList::bubbleSort(igRefMetaField *field)
{
    if (field == 0) {
        return;
    }
    int i;
    int count = _count;
    int swapped = 1;
    if (count < 2) {
        return;
    }
    while (swapped > 0) {
        swapped = 0;
        const void *previousValue = field->get(get(0));
        for (i = 1; i < count; i++) {
            igObject *current = get(i);
            const void *currentValue = field->get(current);
            if (currentValue < previousValue) {
                set(i, get(i - 1));
                set(i - 1, current);
                swapped = 1;
            }
            previousValue = currentValue;
        }
    }
}
}
}
