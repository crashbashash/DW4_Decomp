/* Calls the field's invariance function, when it has one, for an object the field was set in. */
void igMetaField_CallInvarianceFunction(Gap::Core::igMetaField *field, Gap::Core::igObject *object) {
    static Gap::Core::igMetaField *invarianceFunctionField = (Gap::Core::igMetaField *)igMetaObject_FindFieldByName(Gap::Core::igMetaField::getClassMeta(), "_invarianceFunction");
    void (*function)(Gap::Core::igObject *) = *(void (**)(Gap::Core::igObject *))((char *)field + invarianceFunctionField->_offset);
    if (function != 0) {
        function(object);
    }
}

igSmartPointer<igObject> *igSmartPointer_igStringRefList_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

/* Returns the string at `index` with a reference taken on it. The reference count is the word just
 * before the characters. */
igStringRef StringList_CopyRetained(igStringRefList *list, int index) {
    return ((igStringRef *)list->_data)[index];
}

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
                    igSmartPointer<igStringRefList> names = igSmartPointer<igStringRefList>(Gap::Core::igStringRefList::_instantiateFromPool((igMemoryPoolView *)getMemoryPool()));
                    igSmartPointer<igStringRefList> unused = igSmartPointer<igStringRefList>(Gap::Core::igStringRefList::_instantiateFromPool((igMemoryPoolView *)getMemoryPool()));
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
                            const char *itemName = StringList_CopyRetained((::igStringRefList *)names.p, i).p;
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
                            const char *itemName = StringList_CopyRetained((::igStringRefList *)names.p, i).p;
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
                            const char *itemName = StringList_CopyRetained((::igStringRefList *)names.p, i).p;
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
    igMetaField_CallInvarianceFunction(field, instance);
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
    valueNames->removeAll();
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
        StringList_AppendRetained((::igStringRefList *)valueNames, igStringRef(value).ref());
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
            igSmartPointer<igStringRefList> names = igSmartPointer<igStringRefList>(Gap::Core::igStringRefList::_instantiateFromPool((igMemoryPoolView *)getMemoryPool()));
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
                    const char *itemName = StringList_CopyRetained((::igStringRefList *)names.p, i).p;
                    int itemSection = _implementation->findSection(itemName, 0);
                    if (itemSection == -1) {
                        return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
                    }
                    StringList_AppendRetained((::igStringRefList *)valueNames, igStringRef(itemName).ref());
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
                    const char *itemName = StringList_CopyRetained((::igStringRefList *)names.p, i).p;
                    igSmartPointer< ::igObject> created = generateObject(itemName, 0);
                    ::igObject *item = created;
                    if (item == 0) {
                        return igSmartPointer< ::igObject>((::igObject *)0, kRetainReference);
                    }
                    *element = item;
                    StringList_AppendRetained((::igStringRefList *)valueNames, igStringRef(itemName).ref());
                }
            } else {
                char *element = *(char **)((char *)(::igObject *)list + dataField->_offset);
                unsigned char isEnum = elementField->isOfType(igEnumMetaField::getClassMeta());
                for (int i = 0; i < itemCount; i++) {
                    const char *itemName = StringList_CopyRetained((::igStringRefList *)names.p, i).p;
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
            StringList_AppendRetained((::igStringRefList *)valueNames, igStringRef(value).ref());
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
        StringList_AppendRetained((::igStringRefList *)valueNames, igStringRef(value).ref());
    }
    return result;
}
}
}

void StringList_AppendRetained(igStringRefList *list, char *const *value) {
    Gap::Core::igStringRefList *strings = (Gap::Core::igStringRefList *)list;
    const int count = strings->_count;
    strings->setCount(count + 1);
    ((igStringRef *)strings->_data)[count] = *(const igStringRef *)value;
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
    igSmartPointer<igStringRefList> fieldNames = igSmartPointer<igStringRefList>(Gap::Core::igStringRefList::_instantiateFromPool((igMemoryPoolView *)getMemoryPool()));
    _implementation->getValue(section, "fields", fieldNames, 0);
    int count = fieldNames->_count;
    for (int i = 0; i < count; i++) {
        const char *fieldName = StringList_CopyRetained((::igStringRefList *)fieldNames.p, i).p;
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
        igStringRef name = StringList_CopyRetained((::igStringRefList *)objectNames, i);
        int index = igStringRefList_IndexOf((::igStringRefList *)processorFieldMap, igStringRef(name).ref(), 0);
        if (index != -1) {
            igStringRef fieldName = StringList_CopyRetained((::igStringRefList *)processorFieldReversedMap, index);
            igObjectRefMetaField *field = dw4_cast_or_null<igObjectRefMetaField>((igObject *)igMetaObject_FindFieldByName(processor->getMeta(), fieldName.p));
            if (field != 0 && object->isOfType((igMetaObject *)field->_metaObject)) {
                field->set(processor, object);
            }
        }
    }
}
}
}

int igStringRefList_IndexOf(igStringRefList *list, char *const *key, int start) {
    int count = list->_count;
    int i = start;
    int index;
    while (i < count) {
        if (*key == ((char **)list->_data)[i]) {
            index = i;
            goto done;
        }
        i++;
    }
    index = -1;
done:
    return index;
}

namespace Gap {
namespace Sg {

/* Hands the shader's integer, float and boolean user parameters to a driver database, so that its settings can depend on
 * them. */
void igIniShaderFactory::addUserParameters(igDriverDatabase *driverDB, igObjectStringMap *userParameters)
{
    igSmartPointer< ::igStringObj> text((::igStringObj *)igStringObj_Create((int)getMemoryPool()));
    for (int i = 0; i < igObjectStringMap_GetCount(userParameters); i++) {
        igObject *value = (igObject *)igObjectStringMap_GetObjectAt(userParameters, i);
        if (value->isOfType(Gap::Utils::igIntObject::getClassTypeSafe())) {
            igStringObj_SetInt((int)text.p, ((igIntObject *)(void *)value)->_value, "%d");
            igDriverDatabase_SetSubProperty(driverDB, DRIVER_PROPERTY_USER_INT, (const char *)igObjectStringMap_GetNameAt(userParameters, i), stringText(text));
        } else if (value->isOfType(Gap::Utils::igFloatObject::getClassTypeSafe())) {
            igStringObj_SetFloat((int)text.p, "%f", ((igFloatObject *)(void *)value)->_value);
            igDriverDatabase_SetSubProperty(driverDB, DRIVER_PROPERTY_USER_FLOAT, (const char *)igObjectStringMap_GetNameAt(userParameters, i), stringText(text));
        } else if (value->isOfType(Gap::Utils::igBoolObject::getClassTypeSafe())) {
            igStringObj_SetBool((int)text.p, ((igBoolObject *)(void *)value)->_value, 0);
            igDriverDatabase_SetSubProperty(driverDB, DRIVER_PROPERTY_USER_BOOL, (const char *)igObjectStringMap_GetNameAt(userParameters, i), stringText(text));
        }
    }
}

/* Applies the settings of a driver database file that hold for this platform and the shader's user parameters to a
 * section of a registry. */
void igIniShaderFactory::applyConfigurationSettings(const char *configurationFileName, igRegistry *target, int section, igCapabilityManager *platformCapabilities, igObjectStringMap *userParameters)
{
    igSmartPointer< ::igDriverDatabase> driverDB = loadDriverFile(configurationFileName);
    if (driverDB != 0) {
        platformCapabilities->detectDriverDatabaseProperties(driverDB);
        addUserParameters(driverDB, userParameters);
        igDriverDatabase_ApplyToRegistry(driverDB, (int)target, section, 1);
    }
}

/* Maps a parameter name to a group's child list, in place of an earlier entry. */
void igIniShaderFactory::addChildMappings(igObjectStringMap *userParameters, const char *parameterName, igGroup *group)
{
    int index = igObjectStringMap_GetIndexByName(userParameters, parameterName);
    if (index != -1) {
        igObjectStringMap_RemoveAt(userParameters, index);
    }
    igObjectStringMap_Add(userParameters, parameterName, group->_childList.p);
}
}
}

static inline igObject *asAttrList(igObject *object) {
    if (object != 0 && ((Gap::Core::igObject *)object)->isOfType(Gap::Attrs::igAttrList::getClassMeta()) != 0) {
        return object;
    }
    return 0;
}

static inline igObject *asNodeList(igObject *object) {
    if (object != 0 && ((Gap::Core::igObject *)object)->isOfType(Gap::Sg::igNodeList::getClassMeta()) != 0) {
        return object;
    }
    return 0;
}

/* Drops the first string of the list: one release balances the copy, the other drops the list's
 * own reference before the slot is removed. */
static inline void removeFirst(igStringRefList *list) {
    {
        igStringRef removed = StringList_CopyRetained((::igStringRefList *)list, 0);
        releaseString(removed.p);
    }
    List_RemoveWordAt((igDataList *)list, 0);
    ((char **)list->_data)[list->_count] = 0;
}

namespace Gap {
namespace Sg {

/* Builds the shader the implementation's `configuration` section names: its processor, and for each of its passes the
 * attributes to push and to pop and the child nodes. A processor field whose value names an object of a pass receives
 * that object. */
bool igIniShaderFactory::doConfigure(igSimpleShaderDispatchView *toConfigure, igCapabilityManager *platformCapabilities)
{
    unsigned char useRenderPackage;
    igShaderData *shaderData;
    int i;
    int processorSection;
    int passCount;
    const char *passName;
    int passSection;
    ::igObject *found;
    int section;
    shaderData = toConfigure->_shaderData;
    shaderData->removeAll();
    toConfigure->reset();
    section = _implementation->findSection("configuration", 0);
    if (section == -1) {
        return false;
    }
    igStringRef configurationFile = getConfigurationFileName();
    if (configurationFile.p != 0) {
        applyConfigurationSettings(configurationFile.p, _implementation, section, platformCapabilities, _data->_objectMappings);
    }
    addChildMappings(_data->_objectMappings, "shader_childList", (igGroup *)(void *)toConfigure);
    igStringRef implementationName;
    if ((unsigned char)_implementation->getValue(section, "implementation", implementationName, "", 0) == 0) {
        return false;
    }
    section = _implementation->findSection(implementationName.p, 0);
    if (section == -1) {
        return false;
    }
    igSmartPointer<igStringRefList> passNames(Gap::Core::igStringRefList::_instantiateFromPool((igMemoryPoolView *)getMemoryPool()));
    if (_implementation->getValue(section, "passes", passNames.p, 0) == 0) {
        return false;
    }
    igStringRef processorName;
    igSmartPointer<igShaderProcessor> processor;
    igSmartPointer<igStringRefList> valueNames(Gap::Core::igStringRefList::_instantiateFromPool((igMemoryPoolView *)getMemoryPool()));
    igSmartPointer<igStringRefList> valueFields(Gap::Core::igStringRefList::_instantiateFromPool((igMemoryPoolView *)getMemoryPool()));
    passCount = passNames.p->_count;
    if ((unsigned char)_implementation->getValue(section, "processor", processorName, "", 0) != 0) {
        processorSection = _implementation->findSection(processorName.p, 0);
        processor = igSmartPointer<igShaderProcessor>(generateObject(processorName.p, 1));
        igSmartPointer<igStringRefList> pending(Gap::Core::igStringRefList::_instantiateFromPool((igMemoryPoolView *)getMemoryPool()));
        _implementation->getValue(processorSection, "fields", pending.p, 0);
        igSmartPointer<igStringObj> value((igStringObj *)igStringObj_Create((int)getMemoryPool()));
        igSmartPointer<igStringObj> key((igStringObj *)igStringObj_Create((int)getMemoryPool()));
        while (pending.p->_count != 0) {
            igStringObj_Set(key, StringList_GetFirst((::igStringRefList *)pending.p).p);
            appendText(key, ".value");
            igStringObj_Set(value, "");
            bool named = _implementation->getValue(processorSection, stringText(key), value, "", 0);
            if (!named) {
                igStringObj_Set(key, StringList_GetFirst((::igStringRefList *)pending.p).p);
                appendText(key, ".function");
                igStringObj_Set(value, "");
                named = _implementation->getValue(processorSection, stringText(key), value, "", 0);
            }
            if (named) {
                StringList_AppendRetained((::igStringRefList *)valueNames.p, igStringRef(stringText(value)).ref());
                StringList_AppendRetained((::igStringRefList *)valueFields.p, StringList_GetFirst((::igStringRefList *)pending.p).ref());
            }
            removeFirst((::igStringRefList *)pending.p);
        }
    }
    if (processor.p == 0) {
        igMemoryPool *pool = _mp.p;
        processor.release();
        processor.p = igShaderProcessor::_instantiateFromPool((igMemoryPoolView *)pool);
    }
    useRenderPackage = 0;
    if (_implementation->getValue(section, "useRenderPackage", useRenderPackage, 0, 0)) {
        toConfigure->setRenderPackageState(useRenderPackage);
    }
    toConfigure->setShaderProcessor(processor.p);
    shaderData->setPassCount(passCount);
    igSmartPointer<igStringRefList> objectNames(Gap::Core::igStringRefList::_instantiateFromPool((igMemoryPoolView *)getMemoryPool()));
    for (i = 0; i < passCount; i++) {
        igSimpleShader_SetPassState(toConfigure, i, true);
        passName = StringList_CopyRetained((::igStringRefList *)passNames.p, i).p;
        passSection = _implementation->findSection(passName, 0);
        if (passSection == -1) {
            return false;
        }
        igSmartPointer< ::igObject> pushAttrs((::igObject *)0, kRetainReference);
        igSmartPointer< ::igObject> popAttrs((::igObject *)0, kRetainReference);
        igSmartPointer< ::igObject> childNodes((::igObject *)0, kRetainReference);
        igSmartPointer< ::igObject> object((::igObject *)0, kRetainReference);
        object = readObjectValue(passSection, "pushAttrs", Gap::Attrs::igAttrList::getClassMeta(), objectNames.p);
        found = object.p;
        if (found != 0) {
            pushAttrs = asAttrList(found);
            mapProcessorFields(processor, (igObjectList *)pushAttrs.p, objectNames.p, valueNames.p, valueFields.p);
            object = readObjectValue(passSection, "popAttrs", Gap::Attrs::igAttrList::getClassMeta(), objectNames.p);
            found = object.get();
            if (found == 0) {
                return false;
            }
            popAttrs = asAttrList(found);
            mapProcessorFields(processor, (igObjectList *)popAttrs.p, objectNames.p, valueNames.p, valueFields.p);
        } else {
            object = readObjectValue(passSection, "attrs", Gap::Attrs::igAttrList::getClassMeta(), objectNames.p);
            found = object.get();
            if (found == 0) {
                return false;
            }
            pushAttrs = asAttrList(found);
            popAttrs = pushAttrs.p;
            mapProcessorFields(processor, (igObjectList *)pushAttrs.p, objectNames.p, valueNames.p, valueFields.p);
        }
        object = readObjectValue(passSection, "childNodes", igNodeList::getClassMeta(), objectNames.p);
        found = object.p;
        if (found != 0) {
            childNodes = asNodeList(found);
            mapProcessorFields(processor, (igObjectList *)childNodes.p, objectNames.p, valueNames.p, valueFields.p);
        }
        shaderData->setPushList(i, (igAttrList *)pushAttrs.p);
        shaderData->setPopList(i, (igAttrList *)popAttrs.p);
        shaderData->setChildList(i, (igNodeList *)childNodes.p);
    }
    return true;
}
}
}

igStringRef StringList_GetFirst(igStringRefList *list) {
    return ((igStringRef *)list->_data)[0];
}

namespace Gap {
namespace Sg {

bool igIniShaderFactory::configureShader(igSimpleShaderDispatchView *toConfigure, igInterpretedShaderData *configuration, igCapabilityManager *platformCapabilities)
{
    unsigned char useDefault = 1;
    if (loadImplementationFile(1)) {
        _data = configuration;
        _mp = (igMemoryPool *)((Gap::Core::igObject *)toConfigure)->getMemoryPool();
        useDefault = !doConfigure(toConfigure, platformCapabilities);
    }
    if (useDefault)
        igShaderFactory::configureShader(toConfigure, configuration, platformCapabilities);
    _data = 0;
    _mp = 0;
    return !useDefault;
}

void igIniShaderFactory::resetFileCache()
{
    igObjectStringMap_Clear(_fileCache);
}

/* Loads every file the settings of a driver database's tokens name, section by section, into the file cache. */
void igIniShaderFactory::cacheConfigFiles(igTDataList<ConfigNode *> *tokenStream)
{
    int i;
    int j;
    if (tokenStream != 0) {
        for (i = 0; i < tokenStream->_count; i++) {
            IniConfigNode *node = (IniConfigNode *)tokenStream->_data[i];
            switch (node->type) {
            case 0:
                cacheConfigFiles(node->children);
                break;
            case 1: {
                igTDataList<IniConfigSetting *> *settings = node->settings;
                for (j = 0; j < settings->_count; j++) {
                    IniConfigSetting *setting = settings->_data[j];
                    if (igStringObj_HasFileExtension(setting->name, ".file") != 0) {
                        loadTextFile(stringText(setting->value));
                    }
                }
                break;
            }
            }
        }
    }
}

void igIniShaderFactory::preloadFileCache() {
    if (_fileCachingMode != NO_CACHING) {
        loadImplementationFile(0);
        loadInterfaceFile(0);
        igStringRef name = getConfigurationFileName();
        if (name.p != 0) {
            igSmartPointer< ::igDriverDatabase> driverDB((::igDriverDatabase *)0, kRetainReference);
            driverDB = loadDriverFile(name.p);
            if (driverDB != 0) {
                igTDataList<ConfigNode *> *tokens = igDriverDatabase_ParseDatabase(driverDB);
                cacheConfigFiles(tokens);
                igDriverDatabase_DeleteConfigNodeList((::igDriverDatabase *)driverDB, tokens);
            }
        }
        for (int i = 0; i < _implementation->getRawValueCount(); i++) {
            igRegistryValue *entry = _implementation->getRawValue(i);
            if (entry != 0 && entry->_valueName != 0 && entry->_value != 0 && igStringObj_HasFileExtension(entry->_valueName, ".file") != 0) {
                loadTextFile(stringText(entry->_value));
            }
        }
    }
}

void igIniShaderFactory::userPostLoad()
{
    igObject::userPostLoad();
    if (_fileCachingMode != PERSISTENT_CACHE)
        resetFileCache();
}

void igIniShaderFactory::trimCapacity()
{
    if (_fileCachingMode != PERSISTENT_CACHE)
        resetFileCache();
}

/* A registry read from an ini shader file, through the file cache unless caching is off. A cached registry is handed
 * out as a copy, since the factory writes the configuration's settings into the one it holds. */
igSmartPointer<igRegistry> igIniShaderFactory::loadRegistryFile(const char *fileName)
{
    igSmartPointer<igRegistry> result((igRegistry *)0, kRetainReference);
    igSmartPointer<igRegistry> source((igRegistry *)0, kRetainReference);
    igSmartPointer<igObjectStringMap> cache((igObjectStringMap *)0, kRetainReference);
    if (fileName == 0) {
        return igSmartPointer<igRegistry>((igRegistry *)0, kRetainReference);
    }
    if (_fileCachingMode != NO_CACHING) {
        if (_fileCachingMode == GLOBAL_CACHE) {
            igShaderInfo *info = (igShaderInfo *)g_globalContext->getInfoByType((const char *)text_system, "igShaderInfo", 0);
            if (info == 0 || !info->isOfType(igShaderInfo::getClassMeta())) {
                return result;
            }
            igIniShaderFactory *factory = (igIniShaderFactory *)((Gap::Core::igObjectList *)info->_factoryList.p)->search((igStringMetaField *)k_implementationName, fileName);
            if (factory != 0) {
                cache = factory->_fileCache;
            } else {
                cache = _fileCache;
            }
        } else {
            cache = _fileCache;
        }
        igSmartPointer< ::igObject> cached((::igObject *)igObjectStringMap_GetObject(cache, fileName), kRetainReference);
        if (cached != 0 && ((igObject *)(::igObject *)cached)->isOfType(igRegistry::getClassMeta())) {
            source = (igRegistry *)(igObject *)(::igObject *)cached;
        }
    }
    if (source == 0) {
        igSmartPointer< ::igStringObj> path = igIniShaderManager::getShaderFilePath(fileName);
        if (path == 0) {
            return igSmartPointer<igRegistry>((igRegistry *)0, kRetainReference);
        }
        {
            igMemoryPoolView *pool = getMemoryPool();
            source.release();
            source.p = igRegistry::_instantiateFromPool(pool);
        }
        if (!source->load(stringText(path), "")) {
            return igSmartPointer<igRegistry>((igRegistry *)0, kRetainReference);
        }
        if (_fileCachingMode != NO_CACHING) {
            igObjectStringMap_Add(cache, fileName, (igRegistry *)source);
        }
    }
    if (_fileCachingMode == NO_CACHING) {
        result = source;
    } else {
        {
            igMemoryPoolView *pool = getMemoryPool();
            result.release();
            result.p = igRegistry::_instantiateFromPool(pool);
        }
        result->merge(source, 1);
    }
    return result;
}

/* A driver database read from a file, starting from the object system's own properties. */
igSmartPointer<igDriverDatabase> igIniShaderFactory::loadDriverFile(const char *fileName)
{
    igSmartPointer< ::igDriverDatabase> result((::igDriverDatabase *)0, kRetainReference);
    igSmartPointer< ::igStringObj> text = loadTextFile(fileName);
    if (text != 0) {
        igMemoryPoolView *pool = getMemoryPool();
        result.release();
        result.p = (::igDriverDatabase *)igDriverDatabase_Create((int)pool);
        ((igObject *)(::igDriverDatabase *)result)->copyDeep((igObject *)g_objectSystem->driverDatabase);
        if (igDriverDatabase_LoadFromFile((::igDriverDatabase *)result, (int)stringText(text), (int)fileName) == 0) {
            result.release();
            result.p = 0;
        }
    }
    return result;
}

/* The text of a shader file, through the file cache unless caching is off. */
igSmartPointer<igStringObj> igIniShaderFactory::loadTextFile(const char *fileName)
{
    igSmartPointer< ::igStringObj> result((::igStringObj *)0, kRetainReference);
    igSmartPointer<igObjectStringMap> cache((igObjectStringMap *)0, kRetainReference);
    if (fileName == 0) {
        return igSmartPointer< ::igStringObj>((::igStringObj *)0, kRetainReference);
    }
    if (_fileCachingMode != NO_CACHING) {
        if (_fileCachingMode == GLOBAL_CACHE) {
            igShaderInfo *info = (igShaderInfo *)g_globalContext->getInfoByType((const char *)text_system, "igShaderInfo", 0);
            if (info == 0 || !info->isOfType(igShaderInfo::getClassMeta())) {
                return igSmartPointer< ::igStringObj>((::igStringObj *)0, kRetainReference);
            }
            igIniShaderFactory *factory = (igIniShaderFactory *)((Gap::Core::igObjectList *)info->_factoryList.p)->search((igStringMetaField *)k_implementationName, fileName);
            if (factory != 0) {
                cache = factory->_fileCache;
            } else {
                cache = _fileCache;
            }
        } else {
            cache = _fileCache;
        }
        igObject *cached = (igObject *)igObjectStringMap_GetObject(cache, fileName);
        if (cached != 0 && cached->isOfType(g_igStringObj_metaObject)) {
            result = (::igStringObj *)(void *)cached;
        }
    }
    if (result == 0) {
        igSmartPointer< ::igStringObj> path = igIniShaderManager::getShaderFilePath(fileName);
        if (path == 0) {
            return igSmartPointer< ::igStringObj>((::igStringObj *)0, kRetainReference);
        }
        {
            igMemoryPoolView *pool = getMemoryPool();
            result.release();
            result.p = (::igStringObj *)igStringObj_Create((int)pool);
        }
        igSmartPointer<igFile> file = igSmartPointer<igFile>(igFile::_instantiateFromPool(getMemoryPool()));
        if (file->fopen(stringText(path), "rb") == 0) {
            return igSmartPointer< ::igStringObj>((::igStringObj *)0, kRetainReference);
        }
        file->fseek(0, 2);
        int size = file->ftell();
        file->fseek(0, 0);
        char *buffer = (char *)malloc(size + 1);
        file->fread(buffer, size, 1);
        file->fclose();
        buffer[size] = 0;
        igStringObj_Set(result, buffer);
        free(buffer);
        if (_fileCachingMode != NO_CACHING) {
            igObjectStringMap_Add(cache, fileName, (::igStringObj *)result);
        }
    }
    return result;
}
}
}

/* igFolder::getSubFolders as the C copy retail holds: the base class has no folders to list. */
igSmartPointer<igStringRefList> igFolder_ListDirectories(const Gap::Core::igFolder *folder) {
    return igSmartPointer<igStringRefList>((igStringRefList *)0, kRetainReference);
}
