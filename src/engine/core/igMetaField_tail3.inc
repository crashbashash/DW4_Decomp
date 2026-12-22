namespace Gap {
namespace Core {

void *igMetaFieldInfo::resolve(const char *key)
{
    igMetaField *found = 0;
    if (strncmp(key, g_metaFieldNamePrefix, strlen(g_metaFieldNamePrefix)) == 0) {
        key += strlen(g_metaFieldNamePrefix);
        const char *separator = strstr(key, g_metaFieldScopeSeparator);
        if (separator != 0) {
            const char *fieldName = separator + strlen(g_metaFieldScopeSeparator);
            int count;
            int i;
            int j;
            int fieldCount;
            igMetaObject *meta;
            __internalObjectList *registry = g_objectSystem->metaRegistry;
            count = registry->getCount();
            for (i = 0; i < count; i++) {
                meta = 0;
                if (i < registry->getCount()) {
                    meta = registry->getMetaObject(i);
                }
                const char *className = (const char *)meta->_name;
                if (strncmp(className, key, strlen(className)) == 0) {
                    fieldCount = igMetaObject_GetFieldCount(meta);
                    for (j = 0; j < fieldCount; j++) {
                        igMetaField *field = (igMetaField *)igMetaObject_GetFieldAt(meta, j);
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

