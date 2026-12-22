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

igObject *igObjectList::search(igIntMetaField *field, int val) const {
    int i;
    igObject *object;
    if (field == 0) {
        return 0;
    }
    for (i = 0; i < _count; i++) {
        object = get(i);
        if (object != 0 && val == *(int *)((char *)object + field->_offset)) {
            return object;
        }
    }
    return 0;
}
}
}

