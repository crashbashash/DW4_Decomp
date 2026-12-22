typedef igSmartPointer<igTDataList<igNamedObject *> > igNamedObjectListRef;

/* Writes the directory entry for `object`: under its own name when the info lists it, else through
 * the base class, which looks for the object among the info's reference fields. */
void igNamedObjectInfo_FindObjectReference(igNamedObjectInfo *self, int file, igNamedObject *object) {
    for (int i = 0; i < ((igNamedObjectListRef &)self->_objects)->count(); i++) {
        igNamedObject *named = ((igNamedObjectListRef &)self->_objects)->get(i);
        if (named == object) {
            igDirectory_AddExternalInfoRef((Gap::Core::igDirectory *)file, (Gap::Core::igInfo *)self, named->_name ? (char *)named->_name : (char *)emptyString, (Gap::Core::igObject *)object);
            return;
        }
    }
    igInfo_FindObjectReference((igInfo *)self, (igDirectory *)file, object);
}

/* The listed object of the given name, else the base class's lookup among the reference fields. */
igNamedObject *igNamedObjectInfo_GetFieldValueByName(igNamedObjectInfo *self, const char *name) {
    int i;
    if (name == 0) {
        return 0;
    }
    for (i = 0; i < ((igNamedObjectListRef &)self->_objects)->count(); i++) {
        igNamedObject *named = ((igNamedObjectListRef &)self->_objects)->get(i);
        if (strcmp((const char *)(named->_name != 0 ? (int *)named->_name : (int *)emptyString), name) == 0) {
            return ((igNamedObjectListRef &)self->_objects)->get(i);
        }
    }
    return (igNamedObject *)igObject_GetFieldValueByName((igInfo *)self, name);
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

