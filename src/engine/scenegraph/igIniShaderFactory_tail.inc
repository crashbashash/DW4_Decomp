namespace Gap {
namespace Sg {

/* Reads the registry the implementation's name gives, once unless forced; a new one drops the interface read from the old. */
bool igIniShaderFactory::loadImplementationFile(unsigned char forceReload)
{
    if (!forceReload && _implementation != 0) {
        return true;
    }
    igSmartPointer<igRegistry> loaded = loadRegistryFile(_implementationName.p);
    if (loaded != _implementation) {
        _interface = (igRegistry *)0;
        _interfaceFileName = (const char *)0;
        _interfaceSection = -1;
        _implementation = loaded;
    }
    return _implementation != 0;
}

/* Reads the interface the implementation's `Interface` section names: a file, the implementation's own when none is
 * given, and the section in it. */
bool igIniShaderFactory::loadInterfaceFile(unsigned char forceReload)
{
    if (!forceReload && _interface != 0) {
        return true;
    }
    if (!loadImplementationFile(forceReload)) {
        return false;
    }
    _interface = (igRegistry *)0;
    _interfaceFileName = (const char *)0;
    _interfaceSection = -1;
    int section = _implementation->findSection("Interface", 0);
    if (section < 0) {
        return false;
    }
    igStringRef fileName;
    igStringRef sectionName;
    bool named = _implementation->getValue(section, "fileName", fileName, "", 0);
    igSmartPointer< ::igStringObj> interfacePath((::igStringObj *)0, kRetainReference);
    igSmartPointer< ::igStringObj> implementationPath((::igStringObj *)0, kRetainReference);
    if (!named) {
        fileName = _implementationName;
    }
    if ((unsigned char)_implementation->getValue(section, "section", sectionName, "", 0) == 0) {
        return false;
    }
    implementationPath = igIniShaderManager::getShaderFilePath(_implementationName.p);
    interfacePath = igIniShaderManager::getShaderFilePath(fileName.p);
    if (interfacePath == 0) {
        return false;
    }
    if (igStrcasecmp(stringText(interfacePath), stringText(implementationPath)) == 0) {
        _interface = _implementation;
    } else {
        _interface = loadRegistryFile(fileName.p);
        if (_interface == 0) {
            return false;
        }
    }
    _interfaceSection = _interface->findSection(sectionName.p, 0);
    if (_interfaceSection == -1) {
        _interface = (igRegistry *)0;
        return false;
    }
    _interfaceFileName = fileName;
    return true;
}

/* The driver database file the `configuration` section names, or null. */
igStringRef igIniShaderFactory::getConfigurationFileName()
{
    if (!loadImplementationFile(0)) {
        return igStringRef();
    }
    int section = _implementation->findSection("configuration", 0);
    if (section == -1) {
        return igStringRef();
    }
    igStringRef fileName;
    if ((unsigned char)_implementation->getValue(section, "fileName", fileName, "", 0) == 0) {
        return igStringRef();
    }
    return fileName;
}
}
}

/* Sets `field` of the shader object `target` from `value`: an object field takes the object, any other
 * field copies the object's `_value` field. With a data-pump interface, a pump from the interface's
 * output into the same field joins the shader data's pumps, so the field keeps following it. */
int igIniShaderFactory_SetFieldValue(Gap::Sg::igIniShaderFactory *self, Gap::Core::igObject *target, Gap::Core::igMetaField *field,
                 Gap::Core::igObject *value, Gap::Utils::igDataPumpInterface *source) {
    if (field->isOfType(Gap::Core::igObjectRefMetaField::getClassMeta())) {
        if (value != 0 && !value->isOfType((igMetaObject *)((Gap::Core::igObjectRefMetaField *)field)->_metaObject)) {
            return 0;
        }
        ((Gap::Core::igObjectRefMetaField *)field)->set(target, value);
    } else {
        Gap::Core::igMetaField *valueField = (Gap::Core::igMetaField *)igMetaObject_FindFieldByName(value->getMeta(), "_value");
        if (valueField == 0) {
            return 0;
        }
        /* the answer is made a truth value and then negated, not tested directly */
        if (((valueField->isOfType(field->getMeta()) != 0) ^ 1) != 0) {
            return 0;
        }
        field->setFromField(target, valueField, value);
    }
    if (source != 0) {
        Gap::Core::igMetaField *output = source->getOutputField();
        igSmartPointer<Gap::Utils::igDataPump> pump(Gap::Utils::igDataPump::_instantiateFromPool(self->getMemoryPool()));
        igMetaObject *fieldType = field->getMeta();
        /* as above, the answer is made a truth value before it is negated */
        if (((igMetaObject_IsOfType(output->getMeta(), fieldType) != 0) ^ 1) != 0) {
            return 0;
        }
        pump->setDataPumpInterface(igSmartPointer<Gap::Utils::igDataPumpInterface>(source, kRetainReference));
        pump->setDestByFieldName(igSmartPointer<Gap::Core::igObject>(target, kRetainReference), field->getFieldName());
        if (self->_data->getDataPumps() == 0) {
            igSmartPointer<Gap::Utils::igDataPumpInfo> pumps(Gap::Utils::igDataPumpInfo::_instantiateFromPool(self->getMemoryPool()));
            self->_data->setDataPumps(pumps);
        }
        self->_data->getDataPumps()->append(pump);
    }
    return 1;
}

namespace Gap {
namespace Sg {

igSmartPointer<igStringObj> igIniShaderFactory::getInterfaceParameterString(const char *name) {
    igStringObjRef shader(0, kRetainReference);
    if (!loadInterfaceFile(0)) {
        return igStringObjRef(0, kRetainReference);
    }
    if (!_interface->getValue(_interfaceSection, name, shader, "", 0)) {
        return igStringObjRef(0, kRetainReference);
    }
    return shader;
}
}
}

igSmartPointer<igObject> *igSmartPointer_igDataPumpInterface_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

namespace Gap {
namespace Sg {

/* Sets a field of `instance` from the one entry the implementation gives it in a section: `<name>.userValue` names one of
 * the shader data's mapped objects, `<name>.value` the value itself, `<name>.file` a text file holding it and
 * `<name>.function` a shader function that computes it. A list field takes an element per name of its value. Fails
 * unless there is exactly one entry and it can be read; a user value turns the instance's caching off. */
bool igIniShaderFactory::readFieldValue(int objectSection, const char *fieldName, igObject *instance, igMetaField *field, unsigned char &disableCaching)
{
    igSmartPointer<igStringObj> name = igSmartPointer<igStringObj>((igStringObj *)igStringObj_Create((int)getMemoryPool()));
    int count = 0;
    igStringRef value;
    igStringObj_Set(name, fieldName);
    appendText(name, ".userValue");
    if (_implementation->getValue(objectSection, stringText(name), value, "", 0)) {
        disableCaching = 1;
        count++;
        igObject *object = (igObject *)igObjectStringMap_GetObject(_data->_objectMappings, value.p);
        if (object == 0) {
            return false;
        }
        igSmartPointer<igStringObj> pumpName = igSmartPointer<igStringObj>((igStringObj *)igStringObj_Create((int)getMemoryPool()));
        igStringObj_Set(pumpName, value.p);
        appendText(pumpName, "_dataPump");
        igDataPumpInterface *pump = (igDataPumpInterface *)igObjectStringMap_GetObject(_data->_objectMappings, stringText(pumpName));
        if (pump != 0 && isNotOfType(pump, Gap::Utils::igDataPumpInterface::getClassMeta())) {
            pump = 0;
        }
        if (!igIniShaderFactory_SetFieldValue(this, instance, field, object, pump)) {
            return false;
        }
    }
    igStringObj_Set(name, fieldName);
    appendText(name, ".value");
    if (_implementation->getValue(objectSection, stringText(name), value, "", 0)) {
        count++;
        if (field->isOfType(igRefMetaField::getClassMeta())) {
            if (field->isOfType(igObjectRefMetaField::getClassMeta())) {
                igObjectRefMetaField *objectField = (igObjectRefMetaField *)field;
                igMetaObject *objectType = (igMetaObject *)objectField->_metaObject;
                if (igMetaObject_IsOfType(objectType, igDataList::getClassMeta())) {
                    igSmartPointer<igStringRefList> names = igSmartPointer<igStringRefList>(igStringRefList_Create((int)getMemoryPool()));
                    igSmartPointer<igStringRefList> unused = igSmartPointer<igStringRefList>(igStringRefList_Create((int)getMemoryPool()));
                    _implementation->getValue(objectSection, stringText(name), names, 0);
                    int itemCount = names->_count;
                    igObject *list = *(igObject **)((char *)instance + field->_offset);
                    if (list == 0) {
                        igSmartPointer< ::igObject> created = igMetaObject_CreateInstanceRef(objectType, (igMemoryPoolView *)_mp.p);
                        objectField->set(instance, (igObject *)(::igObject *)created);
                        list = (igObject *)(::igObject *)created;
                    }
                    igMetaField *dataField = (igMetaField *)igMetaObject_FindFieldByName(list->getMeta(), "_data");
                    igMetaField *elementField = (igMetaField *)((igMemoryRefMetaField *)dataField)->_memType;
                    igMetaField *countField = (igMetaField *)igMetaObject_FindFieldByName(list->getMeta(), "_count");
                    igMetaField *capacityField = (igMetaField *)igMetaObject_FindFieldByName(list->getMeta(), "_capacity");
                    *(int *)((char *)list + countField->_offset) = itemCount;
                    *(int *)((char *)list + capacityField->_offset) = itemCount;
                    igMetaField_AllocateArray((::igMemoryRefMetaField *)dataField, list, itemCount, (igMemoryPoolView *)_mp.p);
                    if (elementField->isOfType(igCompoundMetaField::getClassMeta())) {
                        char *element = *(char **)((char *)list + dataField->_offset);
                        for (int i = 0; i < itemCount; i++) {
                            const char *itemName = StringList_CopyRetained(names, i).p;
                            int itemSection = _implementation->findSection(itemName, 0);
                            if (itemSection == -1) {
                                return false;
                            }
                            igMetaFieldList *subFields = ((igCompoundMetaField *)elementField)->getFieldList();
                            char *member = element;
                            int subFieldCount = subFields->_count;
                            igMetaField *subField;
                            for (int j = 0; j < subFieldCount; j++, member = (char *)subField->align((int)(member + subField->getSize()))) {
                                subField = ((igMetaField **)subFields->_data)[j];
                                const char *subName = subField->getFieldName();
                                igStringRef text;
                                if ((unsigned char)_implementation->getValue(itemSection, subName, text, "", 0) == 0) {
                                    continue;
                                }
                                subField->setMemoryByString(member, text.p, 0);
                            }
                            element += elementField->getSize();
                        }
                    } else if (elementField->isOfType(igObjectRefMetaField::getClassMeta())) {
                        igSmartPointer< ::igObject> *element = *(igSmartPointer< ::igObject> **)((char *)list + dataField->_offset);
                        for (int i = 0; i < itemCount; i++, element++) {
                            const char *itemName = StringList_CopyRetained(names, i).p;
                            igSmartPointer< ::igObject> created = generateObject(itemName, 0);
                            ::igObject *item = created;
                            if (item == 0) {
                                return false;
                            }
                            *element = item;
                        }
                    } else {
                        char *element = *(char **)((char *)list + dataField->_offset);
                        unsigned char isEnum = elementField->isOfType(igEnumMetaField::getClassMeta());
                        for (int i = 0; i < itemCount; i++) {
                            const char *itemName = StringList_CopyRetained(names, i).p;
                            bool handled = false;
                            if (isEnum) {
                                const igMetaEnum *metaEnum = ((igEnumMetaField *)elementField)->getMetaEnum();
                                if (metaEnum != 0) {
                                    int enumValue = -1;
                                    if (metaEnum->getEnumValue(itemName, enumValue) == g_resultSuccess) {
                                        *(int *)element = enumValue;
                                        handled = true;
                                    }
                                }
                            }
                            if (!handled) {
                                elementField->setMemoryByString(element, itemName, 0);
                            }
                            element += elementField->getSize();
                        }
                    }
                } else {
                    igSmartPointer< ::igObject> object = generateObject(value.p, 0);
                    if (object == 0) {
                        return false;
                    }
                    if (!((igObject *)(::igObject *)object)->isOfType((igMetaObject *)objectField->_metaObject)) {
                        return false;
                    }
                    objectField->set(instance, (igObject *)(::igObject *)object);
                }
            } else if (field->isOfType(igStringMetaField::getClassMeta())) {
                ((igStringMetaField *)field)->set(instance, value);
            } else {
                return false;
            }
        } else {
            bool handled = false;
            if (field->isOfType(igEnumMetaField::getClassMeta())) {
                const igMetaEnum *metaEnum = ((igEnumMetaField *)field)->getMetaEnum();
                if (metaEnum != 0) {
                    int enumValue = -1;
                    if (metaEnum->getEnumValue(value.p, enumValue) == g_resultSuccess) {
                        *(int *)((char *)instance + field->_offset) = enumValue;
                        handled = true;
                    }
                }
            }
            if (!handled) {
                field->setByString(instance, value.p, 0);
            }
        }
    }
    igStringObj_Set(name, fieldName);
    appendText(name, ".file");
    if (_implementation->getValue(objectSection, stringText(name), value, "", 0)) {
        if (!field->isOfType(igStringMetaField::getClassMeta())) {
            return false;
        }
        count++;
        igSmartPointer< ::igStringObj> text = loadTextFile(value.p);
        if (text == 0) {
            return false;
        }
        ((igStringMetaField *)field)->set(instance, stringText(text));
    }
    igStringObj_Set(name, fieldName);
    appendText(name, ".function");
    if (_implementation->getValue(objectSection, stringText(name), value, "", 0)) {
        count++;
        igSmartPointer< ::igObject> function = generateObject(value.p, 0);
        if (function == 0) {
            return false;
        }
        if (!((igObject *)(::igObject *)function)->isOfType(igShaderFunction::getClassMeta())) {
            return false;
        }
        igSmartPointer< ::igObject> result = ((igShaderFunction *)(::igObject *)function)->apply();
        if (!igIniShaderFactory_SetFieldValue(this, instance, field, (igObject *)(::igObject *)result, 0)) {
            return false;
        }
    }
    if (count == 0) {
        return false;
    }
    if (count > 1) {
        return false;
    }
    FUN_001c63e0((int)field, (int)instance);
    return true;
}

/* An object made from a section's entry `objectName`, by the same four forms as a field's value; `<name>` alone is
 * read before `<name>.value`, and a file cannot give an object. `valueNames` receives the names of the objects used.
 * Null unless the object is of the asked type. */
igSmartPointer< ::igObject> igIniShaderFactory::readObjectValue(int objectSection, const char *objectName, igMetaObject *objectType, igStringRefList *valueNames)
{
    igSmartPointer< ::igObject> result((::igObject *)0, kRetainReference);
    igSmartPointer<igStringObj> name = igSmartPointer<igStringObj>((igStringObj *)igStringObj_Create((int)getMemoryPool()));
    igStringRef value;
    removeAllStrings(valueNames);
    igStringObj_Set(name, objectName);
    appendText(name, ".userValue");
    if (_implementation->getValue(objectSection, stringText(name), value, "", 0)) {
        igSmartPointer< ::igObject> object((::igObject *)igObjectStringMap_GetObject(_data->_objectMappings, value.p), kRetainReference);
        if (object == 0) {
            return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
        }
        if (isNotOfType((igObject *)(::igObject *)object, objectType)) {
            return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
        }
        result = object;
        StringList_AppendRetained(valueNames, igStringRef(value).ref());
    }
    igStringObj_Set(name, objectName);
    bool foundName = _implementation->getValue(objectSection, stringText(name), value, "", 0);
    bool foundValue = false;
    if (!foundName) {
        appendText(name, ".value");
        foundValue = _implementation->getValue(objectSection, stringText(name), value, "", 0);
    }
    if (foundName || foundValue) {
        if (result != 0) {
            return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
        }
        if (igMetaObject_IsOfType(objectType, igDataList::getClassMeta())) {
            igSmartPointer<igStringRefList> names = igSmartPointer<igStringRefList>(igStringRefList_Create((int)getMemoryPool()));
            _implementation->getValue(objectSection, stringText(name), names, 0);
            int itemCount = names->_count;
            igSmartPointer< ::igObject> list = igMetaObject_CreateInstanceRef(objectType, (igMemoryPoolView *)_mp.p);
            igMetaField *dataField = (igMetaField *)igMetaObject_FindFieldByName(((igObject *)(::igObject *)list)->getMeta(), "_data");
            igMetaField *elementField = (igMetaField *)((igMemoryRefMetaField *)dataField)->_memType;
            igMetaField *countField = (igMetaField *)igMetaObject_FindFieldByName(((igObject *)(::igObject *)list)->getMeta(), "_count");
            igMetaField *capacityField = (igMetaField *)igMetaObject_FindFieldByName(((igObject *)(::igObject *)list)->getMeta(), "_capacity");
            *(int *)((char *)(::igObject *)list + countField->_offset) = itemCount;
            *(int *)((char *)(::igObject *)list + capacityField->_offset) = itemCount;
            igMetaField_AllocateArray((::igMemoryRefMetaField *)dataField, (::igObject *)list, itemCount, (igMemoryPoolView *)_mp.p);
            if (elementField->isOfType(igCompoundMetaField::getClassMeta())) {
                char *element = *(char **)((char *)(::igObject *)list + dataField->_offset);
                for (int i = 0; i < itemCount; i++) {
                    const char *itemName = StringList_CopyRetained(names, i).p;
                    int itemSection = _implementation->findSection(itemName, 0);
                    if (itemSection == -1) {
                        return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
                    }
                    StringList_AppendRetained(valueNames, igStringRef(itemName).ref());
                    igMetaFieldList *subFields = ((igCompoundMetaField *)elementField)->getFieldList();
                    char *member = element;
                    int subFieldCount = subFields->_count;
                    igMetaField *subField;
                    for (int j = 0; j < subFieldCount; j++, member = (char *)subField->align((int)(member + subField->getSize()))) {
                        subField = ((igMetaField **)subFields->_data)[j];
                        const char *subName = subField->getFieldName();
                        igStringRef text;
                        if ((unsigned char)_implementation->getValue(itemSection, subName, text, "", 0) == 0) {
                            continue;
                        }
                        subField->setMemoryByString(member, text.p, 0);
                    }
                    element += elementField->getSize();
                }
            } else if (elementField->isOfType(igObjectRefMetaField::getClassMeta())) {
                igSmartPointer< ::igObject> *element = *(igSmartPointer< ::igObject> **)((char *)(::igObject *)list + dataField->_offset);
                for (int i = 0; i < itemCount; i++, element++) {
                    const char *itemName = StringList_CopyRetained(names, i).p;
                    igSmartPointer< ::igObject> created = generateObject(itemName, 0);
                    ::igObject *item = created;
                    if (item == 0) {
                        return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
                    }
                    *element = item;
                    StringList_AppendRetained(valueNames, igStringRef(itemName).ref());
                }
            } else {
                char *element = *(char **)((char *)(::igObject *)list + dataField->_offset);
                unsigned char isEnum = elementField->isOfType(igEnumMetaField::getClassMeta());
                for (int i = 0; i < itemCount; i++) {
                    const char *itemName = StringList_CopyRetained(names, i).p;
                    bool handled = false;
                    if (isEnum) {
                        const igMetaEnum *metaEnum = ((igEnumMetaField *)elementField)->getMetaEnum();
                        if (metaEnum != 0) {
                            int enumValue = -1;
                            if (metaEnum->getEnumValue(itemName, enumValue) == g_resultSuccess) {
                                *(int *)element = enumValue;
                                handled = true;
                            }
                        }
                    }
                    if (!handled) {
                        elementField->setMemoryByString(element, itemName, 0);
                    }
                    element += elementField->getSize();
                }
            }
            result = list;
        } else {
            igSmartPointer< ::igObject> object = generateObject(value.p, 0);
            if (object == 0) {
                return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
            }
            if (isNotOfType((igObject *)(::igObject *)object, objectType)) {
                return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
            }
            result = object;
            StringList_AppendRetained(valueNames, igStringRef(value).ref());
        }
    }
    igStringObj_Set(name, objectName);
    appendText(name, ".file");
    if (_implementation->getValue(objectSection, stringText(name), value, "", 0)) {
        return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
    }
    igStringObj_Set(name, objectName);
    appendText(name, ".function");
    if (_implementation->getValue(objectSection, stringText(name), value, "", 0)) {
        if (result != 0) {
            return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
        }
        igSmartPointer< ::igObject> function = generateObject(value.p, 0);
        if (function == 0) {
            return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
        }
        if (!((igObject *)(::igObject *)function)->isOfType(igShaderFunction::getClassMeta())) {
            return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
        }
        igSmartPointer< ::igObject> computed = ((igShaderFunction *)(::igObject *)function)->apply();
        if (isNotOfType((igObject *)(::igObject *)computed, objectType)) {
            return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
        }
        result = computed;
        StringList_AppendRetained(valueNames, igStringRef(value).ref());
    }
    return result;
}
}
}

void StringList_AppendRetained(igStringRefList *arg0, char *const *value) {
    int *temp_a1_2;
    int temp_s0;
    int temp_v1;
    void **temp_s0_2;
    void *temp_a0;
    void *temp_a1;

    temp_s0 = arg0->_count;
    StringList_Resize((igTDataList<char *> *)arg0, temp_s0 + 1);
    temp_a1 = (void *)*value;
    temp_s0_2 = (void **)(arg0->_data + (temp_s0 * 4));
    if (temp_a1 != 0) {
        *(int *)((char *)(temp_a1) - 4) = (int)((int) (*(int *)((char *)(temp_a1) - 4) + 1));
    }
    temp_a0 = (void *)(*temp_s0_2);
    if (temp_a0 != 0) {
        temp_a1_2 = (int *)((char *)temp_a0 - 8);
        temp_v1 = *(int *)((char *)(temp_a0) - 4) - 1;
        *(int *)((char *)(temp_a0) - 4) = temp_v1;
        if (temp_v1 == 0) {
            StringChunk_ReleaseHeader((StringChunk *)*temp_a1_2, (StringTokenHeader *)temp_a1_2);
        }
    }
    *temp_s0_2 = *value;
}

namespace Gap {
namespace Sg {

igObjectStringMap *igIniShaderFactory::getCachedObjects(const char *implementationName)
{
    return _cachedObjects.p;
}

/* The object a section describes: an instance of its `type`, with the fields its `fields` entry lists read into it. An
 * object is shared through the implementation's cache unless a user value went into it or `const` says otherwise. */
igSmartPointer< ::igObject> igIniShaderFactory::generateObject(const char *objectName, unsigned char disableCaching)
{
    int section = _implementation->findSection(objectName, 0);
    if (section == -1) {
        return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
    }
    igStringRef text;
    if ((unsigned char)_implementation->getValue(section, "type", text, "", 0) == 0) {
        return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
    }
    igMetaObject *type = (igMetaObject *)igObjectSystem_FindMetaByNameDefault(text.p);
    if (type == 0) {
        return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
    }
    igSmartPointer< ::igObject> object = igMetaObject_CreateInstanceRef(type, (igMemoryPoolView *)_mp.p);
    if (object == 0) {
        return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
    }
    igSmartPointer<igStringRefList> fieldNames = igSmartPointer<igStringRefList>(igStringRefList_Create((int)getMemoryPool()));
    _implementation->getValue(section, "fields", fieldNames, 0);
    int count = fieldNames->_count;
    for (int i = 0; i < count; i++) {
        const char *fieldName = StringList_CopyRetained(fieldNames, i).p;
        igMetaField *field = (igMetaField *)igMetaObject_FindFieldByName(type, fieldName);
        if (field == 0) {
            return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
        }
        if (!readFieldValue(section, fieldName, (igObject *)(::igObject *)object, field, disableCaching)) {
            return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
        }
    }
    unsigned char cached;
    {
        bool cachedDefault = !(bool)disableCaching;
        cached = cachedDefault;
        _implementation->getValue(section, "const", cached, cachedDefault, 0);
    }
    if (cached != 0) {
        igObjectStringMap *cache = getCachedObjects(_implementationName.p);
        ::igObject *existing = (::igObject *)igObjectStringMap_GetObject(cache, objectName);
        if (existing != 0) {
            if (((igObject *)existing)->isAlikeShallow((igObject *)(::igObject *)object)) {
                return igSmartPointer< ::igObject>(existing, kRetainReference);
            }
            return object;
        }
        igObjectStringMap_Add(cache, objectName, (::igObject *)object);
    }
    return object;
}
/* Gives each processor field that names one of a pass's objects that object: the object's name is looked up among the
 * fields' values, and the field with the value takes it when it is of the field's type. */
void igIniShaderFactory::mapProcessorFields(igShaderProcessor *processor, igObjectList *objects, igStringRefList *objectNames, igStringRefList *processorFieldMap, igStringRefList *processorFieldReversedMap)
{
    for (int i = 0; i < objects->_count; i++) {
        igObject *object = objectAt(objects, i);
        igStringRef name = StringList_CopyRetained(objectNames, i);
        int index = igStringRefList_IndexOf(processorFieldMap, igStringRef(name).ref(), 0);
        if (index != -1) {
            igStringRef fieldName = StringList_CopyRetained(processorFieldReversedMap, index);
            igObjectRefMetaField *field = dw4_cast_or_null<igObjectRefMetaField>((igObject *)igMetaObject_FindFieldByName(processor->getMeta(), fieldName.p));
            if (field != 0 && object->isOfType((igMetaObject *)field->_metaObject)) {
                field->set(processor, object);
            }
        }
    }
}
}
}
