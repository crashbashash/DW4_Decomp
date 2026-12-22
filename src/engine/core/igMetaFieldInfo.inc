namespace Gap {
namespace Core {

bool igMetaFieldInfo::attemptResolve(igDirectory *parentDir, void *ref)
{
    bool result = false;
    igSmartPointer<igMetaField> held((igMetaField *)ref);
    igMetaField *field = asMetaField(held.get());
    igMemoryPool *allocator = igMemoryPool::getCurrentMemoryPool();
    if (field != 0) {
        char *name = field->getMangledName(allocator);
        if (ArkCore->getObjectMetaList()->find(field->_parentMetaObject) != -1 || resolve(name) != 0) {
            result = igDirectory_AddExternalInfoRef(parentDir, this, name, (igObject *)ref);
        }
        allocator->free(name);
    }
    return result;
}

void *igMetaFieldInfo::resolve(const char *key)
{
    igMetaField *found = 0;
    if (strncmp(key, g_metaFieldNamePrefix, strlen(g_metaFieldNamePrefix)) == 0) {
        key += strlen(g_metaFieldNamePrefix);
        const char *separator = strstr(key, g_metaFieldScopeSeparator);
        if (separator != 0) {
            const char *fieldName = separator + strlen(g_metaFieldScopeSeparator);
            int i;
            int j;
            __internalObjectList *registry = ArkCore->getObjectMetaList();
            int count = registry->getCount();
            for (i = 0; i < count; i++) {
                igMetaObject *meta = 0;
                if (i < registry->getCount()) {
                    meta = registry->getMetaObject(i);
                }
                const char *className = meta->getName();
                if (strncmp(className, key, strlen(className)) == 0) {
                    int fieldCount = meta->getMetaFieldCount();
                    for (j = 0; j < fieldCount; j++) {
                        igMetaField *field = meta->getIndexedMetaField(j);
                        if (strcmp(field->_fieldName, fieldName) == 0) {
                            found = field;
                            break;
                        }
                    }
                }
            }
        }
    }
    return found;
}
}
}
