namespace Gap {
namespace Core {

igObject *igNonRefCountedObjectList::search(igIntMetaField *field, int val) const {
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
