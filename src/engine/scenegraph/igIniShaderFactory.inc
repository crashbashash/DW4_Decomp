namespace Gap {
namespace Sg {

/* Calls the field's invariance function, when it has one, for an object the field was set in. */
static void callInvarianceFunction(igMetaField *field, igObject *object) {
    static igMetaField *invarianceFunctionField = igMetaField::getClassMeta()->getMetaField("_invarianceFunction");
    void (*function)(igObject *) = *(void (**)(igObject *))((char *)field + invarianceFunctionField->_offset);
    if (function != 0) {
        function(object);
    }
}

/* Reads the registry the implementation's name gives, once unless forced; a new one drops the interface read from
 * the old. */
bool igIniShaderFactory::loadImplementationFile(bool forceReload)
{
    if (!forceReload && _implementation != 0) {
        return true;
    }
    igSmartPointer<igRegistry> loaded = loadRegistryFile(_implementationName);
    if (loaded != _implementation) {
        _interface = 0;
        _interfaceFileName = 0;
        _interfaceSection = -1;
        _implementation = loaded;
    }
    return _implementation != 0;
}

/* Reads the interface the implementation's `Interface` section names: a file, the implementation's own when none is
 * given, and the section in it. */
bool igIniShaderFactory::loadInterfaceFile(bool forceReload)
{
    if (!forceReload && _interface != 0) {
        return true;
    }
    if (!loadImplementationFile(forceReload)) {
        return false;
    }
    _interface = 0;
    _interfaceFileName = 0;
    _interfaceSection = -1;
    int section = _implementation->findSection("Interface", 0);
    if (section < 0) {
        return false;
    }
    igStringRef fileName;
    igStringRef sectionName;
    bool named = _implementation->getValue(section, "fileName", fileName, "", false);
    igSmartPointer<igStringObj> interfacePath(0);
    igSmartPointer<igStringObj> implementationPath(0);
    if (!named) {
        fileName = _implementationName;
    }
    if (_implementation->getValue(section, "section", sectionName, "", false) == false) {
        return false;
    }
    implementationPath = igIniShaderManager::getShaderFilePath(_implementationName);
    interfacePath = igIniShaderManager::getShaderFilePath(fileName);
    if (interfacePath == 0) {
        return false;
    }
    if (igStrcasecmp(interfacePath->getBuffer(), implementationPath->getBuffer()) == 0) {
        _interface = _implementation;
    } else {
        _interface = loadRegistryFile(fileName);
        if (_interface == 0) {
            return false;
        }
    }
    _interfaceSection = _interface->findSection(sectionName, 0);
    if (_interfaceSection == -1) {
        _interface = 0;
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
    if (_implementation->getValue(section, "fileName", fileName, "", false) == false) {
        return igStringRef();
    }
    return fileName;
}

igStringObjRef igIniShaderFactory::getInterfaceParameterString(const char *name) {
    igStringObjRef shader(0);
    if (!loadInterfaceFile(0)) {
        return 0;
    }
    if (!_interface->getValue(_interfaceSection, name, shader, "", false)) {
        return 0;
    }
    return shader;
}

/* Sets `field` of the shader object `target` from `holder`: an object field takes the object, any other
 * field copies the object's `_value` field. With a data-pump interface, a pump from the interface's
 * output into the same field joins the shader data's pumps, so the field keeps following it. */
bool igIniShaderFactory::setValueCheck(igObject *target, igMetaField *field, igObject *holder, igDataPumpInterface *dataPumpInterface) {
    if (field->isOfType(igObjectRefMetaField::getClassMeta())) {
        if (holder != 0 && !holder->isOfType(((igObjectRefMetaField *)field)->_metaObject)) {
            return false;
        }
        ((igObjectRefMetaField *)field)->set(target, holder);
    } else {
        igMetaField *valueField = holder->getMeta()->getMetaField("_value");
        if (valueField == 0) {
            return false;
        }
        if (valueField->isNotOfType(field->getMeta())) {
            return false;
        }
        field->setFromField(target, valueField, holder);
    }
    if (dataPumpInterface != 0) {
        igMetaField *output = dataPumpInterface->getMetaField();
        igSmartPointer<igDataPump> pump = igDataPump::_instantiateRefFromPool(getMemoryPool());
        igMetaObject *fieldType = field->getMeta();
        if (output->getMeta()->isNotOfType(fieldType)) {
            return false;
        }
        pump->setDataPumpInterface(igSmartPointer<igDataPumpInterface>(dataPumpInterface));
        pump->setDestByFieldName(igSmartPointer<igObject>(target), field->getFieldName());
        if (_data->getDataPumps() == 0) {
            igSmartPointer<igDataPumpInfo> pumps = igDataPumpInfo::_instantiateRefFromPool(getMemoryPool());
            _data->setDataPumps(pumps);
        }
        _data->getDataPumps()->append(pump);
    }
    return true;
}

/* Sets a field of `instance` from the one entry the implementation gives it in a section: `<name>.userValue` names
 * one of the shader data's mapped objects, `<name>.value` the value itself, `<name>.file` a text file holding it and
 * `<name>.function` a shader function that computes it. A list field takes an element per name of its value. Fails
 * unless there is exactly one entry and it can be read; a user value turns the instance's caching off. */
bool igIniShaderFactory::readFieldValue(int objectSection, const char *fieldName, igObject *instance, igMetaField *field, bool &disableCaching)
{
    igSmartPointer<igStringObj> name = igStringObj::_instantiateRefFromPool(getMemoryPool());
    int count = 0;
    igStringRef value;
    name->set(fieldName);
    name->append(".userValue");
    if (_implementation->getValue(objectSection, name->getBuffer(), value, "", false)) {
        disableCaching = true;
        count++;
        igObject *object = _data->_objectMappings->findObject(value);
        if (object == 0) {
            return false;
        }
        igSmartPointer<igStringObj> pumpName = igStringObj::_instantiateRefFromPool(getMemoryPool());
        pumpName->set(value);
        pumpName->append("_dataPump");
        igDataPumpInterface *pump = (igDataPumpInterface *)_data->_objectMappings->findObject(pumpName->getBuffer());
        if (pump != 0 && pump->isNotOfType(igDataPumpInterface::getClassMeta())) {
            pump = 0;
        }
        if (!setValueCheck(instance, field, object, pump)) {
            return false;
        }
    }
    name->set(fieldName);
    name->append(".value");
    if (_implementation->getValue(objectSection, name->getBuffer(), value, "", false)) {
        count++;
        if (field->isOfType(igRefMetaField::getClassMeta())) {
            if (field->isOfType(igObjectRefMetaField::getClassMeta())) {
                igObjectRefMetaField *objectField = (igObjectRefMetaField *)field;
                igMetaObject *objectType = objectField->_metaObject;
                if (objectType->isOfType(igDataList::getClassMeta())) {
                    igSmartPointer<igStringRefList> names = igStringRefList::_instantiateRefFromPool(getMemoryPool());
                    igSmartPointer<igStringRefList> unused = igStringRefList::_instantiateRefFromPool(getMemoryPool());
                    _implementation->getValue(objectSection, name->getBuffer(), names, 0);
                    int itemCount = names->getCount();
                    igObject *list = objectField->get(instance);
                    if (list == 0) {
                        igSmartPointer<igObject> created = objectType->createInstanceRef(_mp);
                        objectField->set(instance, created);
                        list = created;
                    }
                    igMetaField *dataField = list->getMeta()->getMetaField("_data");
                    igMetaField *elementField = ((igMemoryRefMetaField *)dataField)->_memType;
                    igMetaField *countField = list->getMeta()->getMetaField("_count");
                    igMetaField *capacityField = list->getMeta()->getMetaField("_capacity");
                    ((igIntMetaField *)countField)->set(list, itemCount);
                    ((igIntMetaField *)capacityField)->set(list, itemCount);
                    ((igMemoryRefMetaField *)dataField)->allocateFieldMemory(list, itemCount, _mp);
                    if (elementField->isOfType(igCompoundMetaField::getClassMeta())) {
                        char *element = (char *)((igMemoryRefMetaField *)dataField)->get(list);
                        for (int i = 0; i < itemCount; i++) {
                            const char *itemName = names->get(i);
                            int itemSection = _implementation->findSection(itemName, false);
                            if (itemSection == -1) {
                                return false;
                            }
                            igMetaFieldList *subFields = ((igCompoundMetaField *)elementField)->getFieldList();
                            char *member = element;
                            int subFieldCount = subFields->getCount();
                            igMetaField *subField;
                            for (int j = 0; j < subFieldCount; j++, member = (char *)subField->align(member + subField->getSize())) {
                                subField = subFields->get(j);
                                const char *subName = subField->getFieldName();
                                igStringRef text;
                                if (_implementation->getValue(itemSection, subName, text, "", false) == false) {
                                    continue;
                                }
                                subField->setMemoryByString(member, text, 0);
                            }
                            element += elementField->getSize();
                        }
                    } else if (elementField->isOfType(igObjectRefMetaField::getClassMeta())) {
                        igSmartPointer<igObject> *element = (igSmartPointer<igObject> *)((igMemoryRefMetaField *)dataField)->get(list);
                        for (int i = 0; i < itemCount; i++, element++) {
                            const char *itemName = names->get(i);
                            igSmartPointer<igObject> created = generateObject(itemName, false);
                            igObject *item = created;
                            if (item == 0) {
                                return false;
                            }
                            *element = item;
                        }
                    } else {
                        char *element = (char *)((igMemoryRefMetaField *)dataField)->get(list);
                        unsigned char isEnum = elementField->isOfType(igEnumMetaField::getClassMeta());
                        for (int i = 0; i < itemCount; i++) {
                            const char *itemName = names->get(i);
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
                    igSmartPointer<igObject> object = generateObject(value, false);
                    if (object == 0) {
                        return false;
                    }
                    if (!object->isOfType(objectField->_metaObject)) {
                        return false;
                    }
                    objectField->set(instance, object);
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
                    if (metaEnum->getEnumValue(value, enumValue) == g_resultSuccess) {
                        ((igEnumMetaField *)field)->set(instance, enumValue);
                        handled = true;
                    }
                }
            }
            if (!handled) {
                field->setByString(instance, value, 0);
            }
        }
    }
    name->set(fieldName);
    name->append(".file");
    if (_implementation->getValue(objectSection, name->getBuffer(), value, "", false)) {
        if (!field->isOfType(igStringMetaField::getClassMeta())) {
            return false;
        }
        count++;
        igSmartPointer<igStringObj> text = loadTextFile(value);
        if (text == 0) {
            return false;
        }
        ((igStringMetaField *)field)->set(instance, text->getBuffer());
    }
    name->set(fieldName);
    name->append(".function");
    if (_implementation->getValue(objectSection, name->getBuffer(), value, "", false)) {
        count++;
        igSmartPointer<igObject> function = generateObject(value, false);
        if (function == 0) {
            return false;
        }
        if (!function->isOfType(igShaderFunction::getClassMeta())) {
            return false;
        }
        igSmartPointer<igObject> result = ((igShaderFunction *)function.get())->apply();
        if (!setValueCheck(instance, field, result, 0)) {
            return false;
        }
    }
    if (count == 0) {
        return false;
    }
    if (count > 1) {
        return false;
    }
    callInvarianceFunction(field, instance);
    return true;
}

/* An object made from a section's entry `objectName`, by the same four forms as a field's value; `<name>` alone is
 * read before `<name>.value`, and a file cannot give an object. `valueNames` receives the names of the objects used.
 * Null unless the object is of the asked type. */
igSmartPointer<igObject> igIniShaderFactory::readObjectValue(int objectSection, const char *objectName, igMetaObject *objectType, igStringRefList *valueNames)
{
    igSmartPointer<igObject> result(0);
    igSmartPointer<igStringObj> name = igStringObj::_instantiateRefFromPool(getMemoryPool());
    igStringRef value;
    valueNames->removeAll();
    /* .userValue: an object the program has mapped to a name */
    name->set(objectName);
    name->append(".userValue");
    if (_implementation->getValue(objectSection, name->getBuffer(), value, "", false)) {
        igSmartPointer<igObject> object(_data->_objectMappings->findObject(value));
        if (object == 0) {
            return 0;
        }
        if (object->isNotOfType(objectType)) {
            return 0;
        }
        result = object;
        valueNames->append(value);
    }
    /* the plain name or .value: an object described in the file, or for a list one entry for each element */
    name->set(objectName);
    bool foundName = _implementation->getValue(objectSection, name->getBuffer(), value, "", false);
    bool foundValue = false;
    if (!foundName) {
        name->append(".value");
        foundValue = _implementation->getValue(objectSection, name->getBuffer(), value, "", false);
    }
    if (foundName || foundValue) {
        if (result != 0) {
            return 0;
        }
        if (objectType->isOfType(igDataList::getClassMeta())) {
            igSmartPointer<igStringRefList> names = igStringRefList::_instantiateRefFromPool(getMemoryPool());
            _implementation->getValue(objectSection, name->getBuffer(), names, 0);
            int itemCount = names->getCount();
            /* a list of any type, filled through its field descriptions */
            igSmartPointer<igObject> list = objectType->createInstanceRef(_mp);
            igMetaField *dataField = list->getMeta()->getMetaField("_data");
            igMetaField *elementField = ((igMemoryRefMetaField *)dataField)->_memType;
            igMetaField *countField = list->getMeta()->getMetaField("_count");
            igMetaField *capacityField = list->getMeta()->getMetaField("_capacity");
            ((igIntMetaField *)countField)->set(list, itemCount);
            ((igIntMetaField *)capacityField)->set(list, itemCount);
            ((igMemoryRefMetaField *)dataField)->allocateFieldMemory(list, itemCount, _mp);
            if (elementField->isOfType(igCompoundMetaField::getClassMeta())) {
                /* structures: each name is a section with the members it sets */
                char *element = (char *)((igMemoryRefMetaField *)dataField)->get(list);
                for (int i = 0; i < itemCount; i++) {
                    const char *itemName = names->get(i);
                    int itemSection = _implementation->findSection(itemName, false);
                    if (itemSection == -1) {
                        return 0;
                    }
                    valueNames->append(itemName);
                    igMetaFieldList *subFields = ((igCompoundMetaField *)elementField)->getFieldList();
                    char *member = element;
                    int subFieldCount = subFields->getCount();
                    igMetaField *subField;
                    for (int j = 0; j < subFieldCount; j++, member = (char *)subField->align(member + subField->getSize())) {
                        subField = subFields->get(j);
                        const char *subName = subField->getFieldName();
                        igStringRef text;
                        if (_implementation->getValue(itemSection, subName, text, "", false) == false) {
                            continue;
                        }
                        subField->setMemoryByString(member, text, 0);
                    }
                    element += elementField->getSize();
                }
            } else if (elementField->isOfType(igObjectRefMetaField::getClassMeta())) {
                /* objects, made from the sections of their names */
                igSmartPointer<igObject> *element = (igSmartPointer<igObject> *)((igMemoryRefMetaField *)dataField)->get(list);
                for (int i = 0; i < itemCount; i++, element++) {
                    const char *itemName = names->get(i);
                    igSmartPointer<igObject> created = generateObject(itemName, false);
                    igObject *item = created;
                    if (item == 0) {
                        return 0;
                    }
                    *element = item;
                    valueNames->append(itemName);
                }
            } else {
                /* plain values, read from their text, or an enumeration's names */
                char *element = (char *)((igMemoryRefMetaField *)dataField)->get(list);
                unsigned char isEnum = elementField->isOfType(igEnumMetaField::getClassMeta());
                for (int i = 0; i < itemCount; i++) {
                    const char *itemName = names->get(i);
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
            igSmartPointer<igObject> object = generateObject(value, false);
            if (object == 0) {
                return 0;
            }
            if (object->isNotOfType(objectType)) {
                return 0;
            }
            result = object;
            valueNames->append(value);
        }
    }
    /* .file: not for an object */
    name->set(objectName);
    name->append(".file");
    if (_implementation->getValue(objectSection, name->getBuffer(), value, "", false)) {
        return 0;
    }
    name->set(objectName);
    name->append(".function");
    if (_implementation->getValue(objectSection, name->getBuffer(), value, "", false)) {
        if (result != 0) {
            return 0;
        }
        igSmartPointer<igObject> function = generateObject(value, false);
        if (function == 0) {
            return 0;
        }
        if (!function->isOfType(igShaderFunction::getClassMeta())) {
            return 0;
        }
        /* .function: what a shader function described in the file gives */
        igSmartPointer<igObject> computed = ((igShaderFunction *)function.get())->apply();
        if (computed->isNotOfType(objectType)) {
            return 0;
        }
        result = computed;
        valueNames->append(value);
    }
    return result;
}

igObjectStringMap *igIniShaderFactory::getCachedObjects(const char *implementationName)
{
    return _cachedObjects;
}

/* The object a section describes: an instance of its `type`, with the fields its `fields` entry lists read into it. An
 * object is shared through the implementation's cache unless a user value went into it or `const` says otherwise. */
igSmartPointer<igObject> igIniShaderFactory::generateObject(const char *objectName, bool disableCaching)
{
    int section = _implementation->findSection(objectName, 0);
    if (section == -1) {
        return 0;
    }
    igStringRef text;
    if (_implementation->getValue(section, "type", text, "", false) == false) {
        return 0;
    }
    igMetaObject *type = igMetaObject::findType(text);
    if (type == 0) {
        return 0;
    }
    igSmartPointer<igObject> object = type->createInstanceRef(_mp);
    if (object == 0) {
        return 0;
    }
    igSmartPointer<igStringRefList> fieldNames = igStringRefList::_instantiateRefFromPool(getMemoryPool());
    _implementation->getValue(section, "fields", fieldNames, 0);
    int count = fieldNames->getCount();
    for (int i = 0; i < count; i++) {
        const char *fieldName = fieldNames->get(i);
        igMetaField *field = type->getMetaField(fieldName);
        if (field == 0) {
            return 0;
        }
        if (!readFieldValue(section, fieldName, object, field, disableCaching)) {
            return 0;
        }
    }
    bool cached;
    {
        bool cachedDefault = !disableCaching;
        cached = cachedDefault;
        _implementation->getValue(section, "const", cached, cachedDefault, 0);
    }
    if (cached) {
        igObjectStringMap *cache = getCachedObjects(_implementationName);
        igObject *existing = cache->findObject(objectName);
        if (existing != 0) {
            if (existing->isAlikeShallow(object)) {
                return igSmartPointer<igObject>(existing);
            }
            return object;
        }
        cache->addObject(objectName, object);
    }
    return object;
}

/* Gives each processor field that names one of a pass's objects that object: the object's name is looked up among the
 * fields' values, and the field with the value takes it when it is of the field's type. */
void igIniShaderFactory::mapProcessorFields(igShaderProcessor *processor, igObjectList *objects, igStringRefList *objectNames, igStringRefList *processorFieldMap, igStringRefList *processorFieldReversedMap)
{
    for (int i = 0; i < objects->getCount(); i++) {
        igObject *object = objects->get(i);
        igStringRef name = objectNames->get(i);
        int index = processorFieldMap->find(name);
        if (index != -1) {
            igStringRef fieldName = processorFieldReversedMap->get(index);
            igObjectRefMetaField *field = dw4_cast_or_null<igObjectRefMetaField>(processor->getMeta()->getMetaField(fieldName));
            if (field != 0 && object->isOfType(field->_metaObject)) {
                field->set(processor, object);
            }
        }
    }
}

/* Hands the shader's integer, float and boolean user parameters to a driver database, so that its settings can
 * depend on them. */
void igIniShaderFactory::addUserParameters(igDriverDatabase *driverDB, igObjectStringMap *userParameters)
{
    igSmartPointer<igStringObj> text = igStringObj::_instantiateRefFromPool(getMemoryPool());
    for (int i = 0; i < userParameters->getCount(); i++) {
        igObject *value = userParameters->getObject(i);
        if (value->isOfType(igIntObject::getClassTypeSafe())) {
            text->formatInt(((igIntObject *)value)->_value, "%d");
            driverDB->setSubProperty(igDriverDatabase::USER_INT, userParameters->getObjectName(i), text->getBuffer());
        } else if (value->isOfType(igFloatObject::getClassTypeSafe())) {
            text->formatFloat(((igFloatObject *)value)->_value, "%f");
            driverDB->setSubProperty(igDriverDatabase::USER_FLOAT, userParameters->getObjectName(i), text->getBuffer());
        } else if (value->isOfType(igBoolObject::getClassTypeSafe())) {
            text->formatBool(((igBoolObject *)value)->_value, 0);
            driverDB->setSubProperty(igDriverDatabase::USER_BOOL, userParameters->getObjectName(i), text->getBuffer());
        }
    }
}

/* Applies the settings of a driver database file that hold for this platform and the shader's user parameters to a
 * section of a registry. */
void igIniShaderFactory::applyConfigurationSettings(const char *configurationFileName, igRegistry *target, int section, igCapabilityManager *platformCapabilities, igObjectStringMap *userParameters)
{
    igSmartPointer<igDriverDatabase> driverDB = loadDriverFile(configurationFileName);
    if (driverDB != 0) {
        platformCapabilities->detectDriverDatabaseProperties(driverDB);
        addUserParameters(driverDB, userParameters);
        driverDB->applySettings(target, section, true);
    }
}

/* Maps a parameter name to a group's child list, in place of an earlier entry. */
void igIniShaderFactory::addChildMappings(igObjectStringMap *userParameters, const char *parameterName, igGroup *group)
{
    int index = userParameters->find(parameterName);
    if (index != -1) {
        userParameters->removeByIndex(index);
    }
    userParameters->addObject(parameterName, group->_childList);
}
/* Builds the shader the implementation's `configuration` section names: its processor, and for each of its passes the
 * attributes to push and to pop and the child nodes. A processor field whose value names an object of a pass receives
 * that object. */
bool igIniShaderFactory::doConfigure(igSimpleShader *toConfigure, igCapabilityManager *platformCapabilities)
{
    igShaderData *shaderData = toConfigure->_shaderData;
    shaderData->removeAll();
    toConfigure->reset();
    int section = _implementation->findSection("configuration", 0);
    if (section == -1) {
        return false;
    }
    /* A driver database can change the settings for this platform; then the settings say which implementation to
     * use. */
    igStringRef configurationFile = getConfigurationFileName();
    if (configurationFile != 0) {
        applyConfigurationSettings(configurationFile, _implementation, section, platformCapabilities, _data->_objectMappings);
    }
    addChildMappings(_data->_objectMappings, "shader_childList", toConfigure);
    igStringRef implementationName;
    if (_implementation->getValue(section, "implementation", implementationName, "", false) == false) {
        return false;
    }
    section = _implementation->findSection(implementationName, 0);
    if (section == -1) {
        return false;
    }
    igSmartPointer<igStringRefList> passNames = igStringRefList::_instantiateRefFromPool(getMemoryPool());
    if (_implementation->getValue(section, "passes", passNames, 0) == false) {
        return false;
    }
    igStringRef processorName;
    igSmartPointer<igShaderProcessor> processor;
    igSmartPointer<igStringRefList> valueNames = igStringRefList::_instantiateRefFromPool(getMemoryPool());
    igSmartPointer<igStringRefList> valueFields = igStringRefList::_instantiateRefFromPool(getMemoryPool());
    int passCount = passNames->getCount();
    /* the processor, and which of its fields name an object (.value or .function): field and name in two lists */
    if (_implementation->getValue(section, "processor", processorName, "", false) != false) {
        int processorSection = _implementation->findSection(processorName, 0);
        processor = igSmartPointer<igShaderProcessor>(generateObject(processorName, 1));
        igSmartPointer<igStringRefList> pending = igStringRefList::_instantiateRefFromPool(getMemoryPool());
        _implementation->getValue(processorSection, "fields", pending, 0);
        igSmartPointer<igStringObj> value = igStringObj::_instantiateRefFromPool(getMemoryPool());
        igSmartPointer<igStringObj> key = igStringObj::_instantiateRefFromPool(getMemoryPool());
        while (pending->getCount() != 0) {
            key->set(pending->getFirst());
            key->append(".value");
            value->set("");
            bool named = _implementation->getValue(processorSection, key->getBuffer(), value, "", false);
            if (!named) {
                key->set(pending->getFirst());
                key->append(".function");
                value->set("");
                named = _implementation->getValue(processorSection, key->getBuffer(), value, "", false);
            }
            if (named) {
                valueNames->append(value->getBuffer());
                valueFields->append(pending->getFirst());
            }
            pending->removeFirst();
        }
    }
    if (processor == 0) {
        processor = igShaderProcessor::_instantiateRefFromPool(_mp);
    }
    bool useRenderPackage = false;
    if (_implementation->getValue(section, "useRenderPackage", useRenderPackage, 0, 0)) {
        toConfigure->setRenderPackageState(useRenderPackage);
    }
    toConfigure->setShaderProcessor(processor);
    shaderData->setPassCount(passCount);
    igSmartPointer<igStringRefList> objectNames = igStringRefList::_instantiateRefFromPool(getMemoryPool());
    /* the passes: either `pushAttrs` and `popAttrs`, or `attrs` for both */
    for (int i = 0; i < passCount; i++) {
        toConfigure->setPassState(i, true);
        const char *passName = passNames->get(i);
        int passSection = _implementation->findSection(passName, 0);
        if (passSection == -1) {
            return false;
        }
        igSmartPointer<igAttrList> pushAttrs(0);
        igSmartPointer<igAttrList> popAttrs(0);
        igSmartPointer<igNodeList> childNodes(0);
        igSmartPointer<igObject> object(0);
        object = readObjectValue(passSection, "pushAttrs", igAttrList::getClassMeta(), objectNames);
        igObject *found = object;
        if (found != 0) {
            pushAttrs = dw4_cast_or_null<igAttrList>(found);
            mapProcessorFields(processor, pushAttrs, objectNames, valueNames, valueFields);
            object = readObjectValue(passSection, "popAttrs", igAttrList::getClassMeta(), objectNames);
            found = object;
            if (found == 0) {
                return false;
            }
            popAttrs = dw4_cast_or_null<igAttrList>(found);
            mapProcessorFields(processor, popAttrs, objectNames, valueNames, valueFields);
        } else {
            object = readObjectValue(passSection, "attrs", igAttrList::getClassMeta(), objectNames);
            found = object;
            if (found == 0) {
                return false;
            }
            pushAttrs = dw4_cast_or_null<igAttrList>(found);
            popAttrs = pushAttrs;
            mapProcessorFields(processor, pushAttrs, objectNames, valueNames, valueFields);
        }
        object = readObjectValue(passSection, "childNodes", igNodeList::getClassMeta(), objectNames);
        found = object;
        if (found != 0) {
            childNodes = dw4_cast_or_null<igNodeList>(found);
            mapProcessorFields(processor, childNodes, objectNames, valueNames, valueFields);
        }
        shaderData->setPushList(i, pushAttrs);
        shaderData->setPopList(i, popAttrs);
        shaderData->setChildList(i, childNodes);
    }
    return true;
}

bool igIniShaderFactory::configureShader(igSimpleShader *toConfigure, igInterpretedShaderData *configuration, igCapabilityManager *platformCapabilities)
{
    bool useDefault = true;
    if (loadImplementationFile(1)) {
        _data = configuration;
        _mp = toConfigure->getMemoryPool();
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
    _fileCache->removeAll();
}

/* Loads every file the settings of a driver database's tokens name, section by section, into the file cache. */
void igIniShaderFactory::cacheConfigFiles(igDriverDatabase::TokenList *tokenStream)
{
    int i;
    int j;
    if (tokenStream != 0) {
        for (i = 0; i < tokenStream->getCount(); i++) {
            igDriverDatabase::Token *token = tokenStream->get(i);
            switch (token->_tokenType) {
            case igDriverDatabase::Token::PROPERTY:
                cacheConfigFiles(((igDriverDatabase::PropertyToken *)token)->_children);
                break;
            case igDriverDatabase::Token::SETTINGS: {
                igDriverDatabase::AssignmentList *assignments = ((igDriverDatabase::SettingsToken *)token)->_assignments;
                for (j = 0; j < assignments->getCount(); j++) {
                    igDriverDatabase::Assignment *assignment = assignments->get(j);
                    if (assignment->_id->checkFileExtension(".file")) {
                        loadTextFile(assignment->_value->getBuffer());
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
        if (name != 0) {
            igSmartPointer<igDriverDatabase> driverDB(0);
            driverDB = loadDriverFile(name);
            if (driverDB != 0) {
                igDriverDatabase::TokenList *tokens = driverDB->getTokenStream();
                cacheConfigFiles(tokens);
                driverDB->deleteTokenStream(tokens);
            }
        }
        for (int i = 0; i < _implementation->getRawValueCount(); i++) {
            igRegistryValue *entry = _implementation->getRawValue(i);
            if (entry != 0 && entry->_valueName != 0 && entry->_value != 0 && entry->_valueName->checkFileExtension(".file")) {
                loadTextFile(entry->_value->getBuffer());
            }
        }
    }
}

void igIniShaderFactory::postFileRead()
{
    igObject::postFileRead();
    if (_fileCachingMode != PERSISTENT_CACHE)
        resetFileCache();
}

void igIniShaderFactory::clean()
{
    if (_fileCachingMode != PERSISTENT_CACHE)
        resetFileCache();
}

/* A registry read from an ini shader file, through the file cache unless caching is off. A cached registry is handed
 * out as a copy, since the factory writes the configuration's settings into the one it holds. */
igSmartPointer<igRegistry> igIniShaderFactory::loadRegistryFile(const char *fileName)
{
    igSmartPointer<igRegistry> result(0);
    igSmartPointer<igRegistry> source(0);
    igSmartPointer<igObjectStringMap> cache(0);
    if (fileName == 0) {
        return 0;
    }
    if (_fileCachingMode != NO_CACHING) {
        if (_fileCachingMode == GLOBAL_CACHE) {
            igShaderInfo *info = (igShaderInfo *)igIGBResource->getInfoByType("system", "igShaderInfo", 0);
            if (info == 0 || !info->isOfType(igShaderInfo::getClassMeta())) {
                return result;
            }
            igIniShaderFactory *factory = (igIniShaderFactory *)info->_factoryList->search((igStringMetaField *)k_implementationName, fileName);
            if (factory != 0) {
                cache = factory->_fileCache;
            } else {
                cache = _fileCache;
            }
        } else {
            cache = _fileCache;
        }
        igSmartPointer<igObject> cached(cache->findObject(fileName));
        if (cached != 0 && cached->isOfType(igRegistry::getClassMeta())) {
            source = (igRegistry *)cached.get();
        }
    }
    if (source == 0) {
        igSmartPointer<igStringObj> path = igIniShaderManager::getShaderFilePath(fileName);
        if (path == 0) {
            return 0;
        }
        source = igRegistry::_instantiateRefFromPool(getMemoryPool());
        if (!source->load(path->getBuffer(), "")) {
            return 0;
        }
        if (_fileCachingMode != NO_CACHING) {
            cache->addObject(fileName, source);
        }
    }
    if (_fileCachingMode == NO_CACHING) {
        result = source;
    } else {
        result = igRegistry::_instantiateRefFromPool(getMemoryPool());
        result->merge(source, 1);
    }
    return result;
}

/* A driver database read from a file, starting from the object system's own properties. */
igSmartPointer<igDriverDatabase> igIniShaderFactory::loadDriverFile(const char *fileName)
{
    igSmartPointer<igDriverDatabase> result(0);
    igSmartPointer<igStringObj> text = loadTextFile(fileName);
    if (text != 0) {
        result = igDriverDatabase::_instantiateRefFromPool(getMemoryPool());
        result->copyDeep(ArkCore->getDriverDatabase());
        if (!result->loadFromMemory(text->getBuffer(), fileName)) {
            result.clear();
        }
    }
    return result;
}

/* The text of a shader file, through the file cache unless caching is off. */
igSmartPointer<igStringObj> igIniShaderFactory::loadTextFile(const char *fileName)
{
    igSmartPointer<igStringObj> result(0);
    igSmartPointer<igObjectStringMap> cache(0);
    if (fileName == 0) {
        return 0;
    }
    if (_fileCachingMode != NO_CACHING) {
        if (_fileCachingMode == GLOBAL_CACHE) {
            igShaderInfo *info = (igShaderInfo *)igIGBResource->getInfoByType("system", "igShaderInfo", 0);
            if (info == 0 || !info->isOfType(igShaderInfo::getClassMeta())) {
                return 0;
            }
            igIniShaderFactory *factory = (igIniShaderFactory *)info->_factoryList->search((igStringMetaField *)k_implementationName, fileName);
            if (factory != 0) {
                cache = factory->_fileCache;
            } else {
                cache = _fileCache;
            }
        } else {
            cache = _fileCache;
        }
        igObject *cached = cache->findObject(fileName);
        if (cached != 0 && cached->isOfType(igStringObj::getClassMeta())) {
            result = (igStringObj *)cached;
        }
    }
    if (result == 0) {
        igSmartPointer<igStringObj> path = igIniShaderManager::getShaderFilePath(fileName);
        if (path == 0) {
            return 0;
        }
        result = igStringObj::_instantiateRefFromPool(getMemoryPool());
        igSmartPointer<igFile> file = igFile::_instantiateRefFromPool(getMemoryPool());
        if (file->fopen(path->getBuffer(), "rb") == 0) {
            return 0;
        }
        file->fseek(0, 2);
        int size = file->ftell();
        file->fseek(0, 0);
        char *buffer = (char *)malloc(size + 1);
        file->fread(buffer, size, 1);
        file->fclose();
        buffer[size] = 0;
        result->set(buffer);
        free(buffer);
        if (_fileCachingMode != NO_CACHING) {
            cache->addObject(fileName, result);
        }
    }
    return result;
}
}
}
