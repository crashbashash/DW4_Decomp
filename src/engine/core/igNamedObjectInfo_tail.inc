typedef igSmartPointer<igTDataList<igNamedObject *> > igNamedObjectListRef;

namespace Gap {
namespace Core {

/* Writes the directory entry for `object`: under its own name when the info lists it, else through
 * the base class, which looks for the object among the info's reference fields. */
bool igNamedObjectInfo::attemptResolve(igDirectory *parentDir, void *ref)
{
    for (int i = 0; i < getCount(); i++) {
        igNamedObject *named = get(i);
        if (named == ref) {
            return igDirectory_AddExternalInfoRef(parentDir, this, named->getName(), (igObject *)ref);
        }
    }
    return igInfo::attemptResolve(parentDir, ref);
}

/* The listed object of the given name, else the base class's lookup among the reference fields. */
/* The listed object of the given name, else the base class's lookup among the reference fields. */
void *igNamedObjectInfo::resolve(const char *key)
{
    if (key == 0) {
        return 0;
    }
    for (int i = 0; i < getCount(); i++) {
        igNamedObject *named = get(i);
        if (strcmp(named->getName(), key) == 0) {
            return get(i);
        }
    }
    return igInfo::resolve(key);
}
}
}

int igObjectList_FindByIntField(igTDataList<int> *list, igMetaField *field, int value) {
    int i;
    int v;
    if (field == 0) {
        return 0;
    }
    for (i = 0; i < list->_count; i++) {
        v = list->_data[i];
        if (v != 0 && value == *(int *)(v + field->_offset)) {
            return v;
        }
    }
    return 0;
}

