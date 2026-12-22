/* not-found status */

namespace Gap {
namespace Core {

igResult igMetaEnum::getEnumValue(const char *enumName, igEnum &value) const
{
    if (_names) {
        int count = _names->getCount();
        for (int i = 0; i < count; i++) {
            if (strcmp(_names->get(i), enumName) == 0) {
                value = _values->get(i);
                return g_resultSuccess;
            }
        }
    }
    return g_resultFailure;
}

igStringRef igMetaEnum::getEnumName(igEnum enumValue) const
{
    int i;
    if (_names != 0) {
        const int count = _values->getCount();
        for (i = 0; i < count; i++) {
            if (_values->get(i) == enumValue) {
                return _names->get(i);
            }
        }
    }
    return igStringRef();
}

int igMetaEnum::getEnumCount() const
{
    return _names->getCount();
}

igStringRef igMetaEnum::getIndexedEnumName(int index) const
{
    igStringRefList *names = _names;

    if ((names != 0) && (index >= 0) && (index < names->getCount())) {
        return names->get(index);
    }
    return igStringRef();
}

igEnum igMetaEnum::getIndexedEnumValue(int index) const
{
    igIntList *values = _values;

    if (values != 0) {
        if ((index >= 0) && (index < values->getCount())) {
            return values->get(index);
        }
    }
    return 0;
}
}
}

namespace Gap {
namespace Core {

igMetaEnum *igMetaEnum::createMetaEnum(const char *name, const char **names, igEnum *values, int count)
{
    igMetaEnum *metaEnum = _instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    metaEnum->_name = name;
    metaEnum->_names = igStringRefList::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    metaEnum->_names->setCount(count);
    metaEnum->_values = igIntList::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    metaEnum->_values->setCount(count);
    for (int i = 0; i < count; i++) {
        metaEnum->_names->set(i, names[i]);
        metaEnum->_values->set(i, values[i]);
    }
    igObjectSystem_AppendMetaEnum((int *)g_objectSystem, (int)metaEnum);
    metaEnum->release();
    return metaEnum;
}
}
}

