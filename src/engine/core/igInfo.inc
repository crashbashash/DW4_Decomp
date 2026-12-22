namespace Gap {
namespace Core {
bool igInfo::attemptResolve(igDirectory *parentDir, void *ref) {
    igMetaObject *meta = getMeta();
    for (int i = 0; i < meta->getMetaFieldCount(); i++) {
        igMetaField *field = meta->getIndexedMetaField(i);
        if (field->isOfType(igRefMetaField::getClassMeta())) {
            if (*(void **)((char *)this + field->_offset) == ref) {
                igDirectory_AddExternalInfoRef(parentDir, this, field->_fieldName.p, (igObject *)ref);
                return true;
            }
        }
    }
    return false;
}

/* The value of the info's own field of that name. */
void *igInfo::resolve(const char *key) {
    if (key == 0) {
        return 0;
    }
    igMetaField *field = getMeta()->getMetaField(key);
    if (field == 0) {
        return 0;
    }
    return *(void **)((char *)this + field->_offset);
}
}
}
