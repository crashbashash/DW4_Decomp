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
}
}

/* Returns the string at `index` with a reference taken on it. The reference count is the word just
 * before the characters. */

namespace Gap {
namespace Sg {

/* Reads the registry the implementation's name gives, once unless forced; a new one drops the interface read from the old. */
bool igIniShaderFactory::loadImplementationFile(bool forceReload)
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
bool igIniShaderFactory::loadInterfaceFile(bool forceReload)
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
    igSmartPointer<igStringObj> interfacePath((igStringObj *)0, kRetainReference);
    igSmartPointer<igStringObj> implementationPath((igStringObj *)0, kRetainReference);
    if (!named) {
        fileName = _implementationName;
    }
    if (_implementation->getValue(section, "section", sectionName, "", 0) == false) {
        return false;
    }
    implementationPath = igIniShaderManager::getShaderFilePath(_implementationName.p);
    interfacePath = igIniShaderManager::getShaderFilePath(fileName.p);
    if (interfacePath == 0) {
        return false;
    }
    if (igStrcasecmp(interfacePath->getBuffer(), implementationPath->getBuffer()) == 0) {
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
    if (_implementation->getValue(section, "fileName", fileName, "", 0) == false) {
        return igStringRef();
    }
    return fileName;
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
        /* the answer is made a truth holder and then negated, not tested directly */
        if (((valueField->isOfType(field->getMeta()) != 0) ^ 1) != 0) {
            return false;
        }
        field->setFromField(target, valueField, holder);
    }
    if (dataPumpInterface != 0) {
        igMetaField *output = dataPumpInterface->getOutputField();
        igSmartPointer<igDataPump> pump = igDataPump::_instantiateRefFromPool(getMemoryPool());
        igMetaObject *fieldType = field->getMeta();
        /* as above, the answer is made a truth holder before it is negated */
        if (((output->getMeta()->isOfType(fieldType) != 0) ^ 1) != 0) {
            return false;
        }
        pump->setDataPumpInterface(igSmartPointer<igDataPumpInterface>(dataPumpInterface, kRetainReference));
        pump->setDestByFieldName(igSmartPointer<igObject>(target, kRetainReference), field->getFieldName());
        if (_data->getDataPumps() == 0) {
            igSmartPointer<igDataPumpInfo> pumps = igDataPumpInfo::_instantiateRefFromPool(getMemoryPool());
            _data->setDataPumps(pumps);
        }
        _data->getDataPumps()->append(pump);
    }
    return true;
}

igStringObjRef igIniShaderFactory::getInterfaceParameterString(const char *name) {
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

namespace Gap {
namespace Sg {

/* Sets a field of `instance` from the one entry the implementation gives it in a section: `<name>.userValue` names one of
 * the shader data's mapped objects, `<name>.value` the value itself, `<name>.file` a text file holding it and
 * `<name>.function` a shader function that computes it. A list field takes an element per name of its value. Fails
 * unless there is exactly one entry and it can be read; a user value turns the instance's caching off. */
bool igIniShaderFactory::readFieldValue(int objectSection, const char *fieldName, igObject *instance, igMetaField *field, bool &disableCaching)
{
    igSmartPointer<igStringObj> name = igSmartPointer<igStringObj>(igStringObj::_instantiateRefFromPool(getMemoryPool()));
    int count = 0;
    igStringRef value;
    name->set(fieldName);
    name->append(".userValue");
    if (_implementation->getValue(objectSection, name->getBuffer(), value, "", 0)) {
        disableCaching = 1;
        count++;
        igObject *object = _data->_objectMappings->findObject(value.p);
        if (object == 0) {
            return false;
        }
        igSmartPointer<igStringObj> pumpName = igSmartPointer<igStringObj>(igStringObj::_instantiateRefFromPool(getMemoryPool()));
        pumpName->set(value.p);
        pumpName->append("_dataPump");
        igDataPumpInterface *pump = (igDataPumpInterface *)_data->_objectMappings->findObject(pumpName->getBuffer());
        if (pump != 0 && isNotOfType(pump, igDataPumpInterface::getClassMeta())) {
            pump = 0;
        }
        if (!setValueCheck(instance, field, object, pump)) {
            return false;
        }
    }
    name->set(fieldName);
    name->append(".value");
    if (_implementation->getValue(objectSection, name->getBuffer(), value, "", 0)) {
        count++;
        if (field->isOfType(igRefMetaField::getClassMeta())) {
            if (field->isOfType(igObjectRefMetaField::getClassMeta())) {
                igObjectRefMetaField *objectField = (igObjectRefMetaField *)field;
                igMetaObject *objectType = objectField->_metaObject;
                if (objectType->isOfType(igDataList::getClassMeta())) {
                    igSmartPointer<igStringRefList> names = igSmartPointer<igStringRefList>(igStringRefList::_instantiateRefFromPool(getMemoryPool()));
                    igSmartPointer<igStringRefList> unused = igSmartPointer<igStringRefList>(igStringRefList::_instantiateRefFromPool(getMemoryPool()));
                    _implementation->getValue(objectSection, name->getBuffer(), names, 0);
                    int itemCount = names->_count;
                    igObject *list = *(igObject **)((char *)instance + field->_offset);
                    if (list == 0) {
                        igSmartPointer<igObject> created = objectType->createInstanceRef(_mp.p);
                        objectField->set(instance, created);
                        list = created;
                    }
                    igMetaField *dataField = list->getMeta()->getMetaField("_data");
                    igMetaField *elementField = ((igMemoryRefMetaField *)dataField)->_memType;
                    igMetaField *countField = list->getMeta()->getMetaField("_count");
                    igMetaField *capacityField = list->getMeta()->getMetaField("_capacity");
                    *(int *)((char *)list + countField->_offset) = itemCount;
                    *(int *)((char *)list + capacityField->_offset) = itemCount;
                    ((igMemoryRefMetaField *)dataField)->allocateFieldMemory(list, itemCount, _mp.p);
                    if (elementField->isOfType(igCompoundMetaField::getClassMeta())) {
                        char *element = *(char **)((char *)list + dataField->_offset);
                        for (int i = 0; i < itemCount; i++) {
                            const char *itemName = names->get(i).p;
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
                                if (_implementation->getValue(itemSection, subName, text, "", 0) == false) {
                                    continue;
                                }
                                subField->setMemoryByString(member, text.p, 0);
                            }
                            element += elementField->getSize();
                        }
                    } else if (elementField->isOfType(igObjectRefMetaField::getClassMeta())) {
                        igSmartPointer<igObject> *element = *(igSmartPointer<igObject> **)((char *)list + dataField->_offset);
                        for (int i = 0; i < itemCount; i++, element++) {
                            const char *itemName = names->get(i).p;
                            igSmartPointer<igObject> created = generateObject(itemName, 0);
                            igObject *item = created;
                            if (item == 0) {
                                return false;
                            }
                            *element = item;
                        }
                    } else {
                        char *element = *(char **)((char *)list + dataField->_offset);
                        unsigned char isEnum = elementField->isOfType(igEnumMetaField::getClassMeta());
                        for (int i = 0; i < itemCount; i++) {
                            const char *itemName = names->get(i).p;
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
                    igSmartPointer<igObject> object = generateObject(value.p, 0);
                    if (object == 0) {
                        return false;
                    }
                    if (!(object)->isOfType(objectField->_metaObject)) {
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
    name->set(fieldName);
    name->append(".file");
    if (_implementation->getValue(objectSection, name->getBuffer(), value, "", 0)) {
        if (!field->isOfType(igStringMetaField::getClassMeta())) {
            return false;
        }
        count++;
        igSmartPointer<igStringObj> text = loadTextFile(value.p);
        if (text == 0) {
            return false;
        }
        ((igStringMetaField *)field)->set(instance, text->getBuffer());
    }
    name->set(fieldName);
    name->append(".function");
    if (_implementation->getValue(objectSection, name->getBuffer(), value, "", 0)) {
        count++;
        igSmartPointer<igObject> function = generateObject(value.p, 0);
        if (function == 0) {
            return false;
        }
        if (!(function)->isOfType(igShaderFunction::getClassMeta())) {
            return false;
        }
        igSmartPointer<igObject> result = ((igShaderFunction *)(igObject *)function)->apply();
        if (!setValueCheck(instance, field, (igObject *)(igObject *)result, 0)) {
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
    igSmartPointer<igObject> result((igObject *)0, kRetainReference);
    igSmartPointer<igStringObj> name = igSmartPointer<igStringObj>(igStringObj::_instantiateRefFromPool(getMemoryPool()));
    igStringRef value;
    valueNames->removeAll();
    name->set(objectName);
    name->append(".userValue");
    if (_implementation->getValue(objectSection, name->getBuffer(), value, "", 0)) {
        igSmartPointer<igObject> object(_data->_objectMappings->findObject(value.p), kRetainReference);
        if (object == 0) {
            return igSmartPointer<igObject>((igObject *)0, kRetainReference);
        }
        if (isNotOfType(object, objectType)) {
            return igSmartPointer<igObject>((igObject *)0, kRetainReference);
        }
        result = object;
        valueNames->append(value);
    }
    name->set(objectName);
    bool foundName = _implementation->getValue(objectSection, name->getBuffer(), value, "", 0);
    bool foundValue = false;
    if (!foundName) {
        name->append(".value");
        foundValue = _implementation->getValue(objectSection, name->getBuffer(), value, "", 0);
    }
    if (foundName || foundValue) {
        if (result != 0) {
            return igSmartPointer<igObject>((igObject *)0, kRetainReference);
        }
        if (objectType->isOfType(igDataList::getClassMeta())) {
            igSmartPointer<igStringRefList> names = igSmartPointer<igStringRefList>(igStringRefList::_instantiateRefFromPool(getMemoryPool()));
            _implementation->getValue(objectSection, name->getBuffer(), names, 0);
            int itemCount = names->_count;
            igSmartPointer<igObject> list = objectType->createInstanceRef(_mp.p);
            igMetaField *dataField = ((list)->getMeta())->getMetaField("_data");
            igMetaField *elementField = ((igMemoryRefMetaField *)dataField)->_memType;
            igMetaField *countField = ((list)->getMeta())->getMetaField("_count");
            igMetaField *capacityField = (((igObject *)(igObject *)list)->getMeta())->getMetaField("_capacity");
            *(int *)((char *)(igObject *)list + countField->_offset) = itemCount;
            *(int *)((char *)(igObject *)list + capacityField->_offset) = itemCount;
            ((igMemoryRefMetaField *)dataField)->allocateFieldMemory((igObject *)list.p, itemCount, (igMemoryPool *)_mp.p);
            if (elementField->isOfType(igCompoundMetaField::getClassMeta())) {
                char *element = *(char **)((char *)(igObject *)list + dataField->_offset);
                for (int i = 0; i < itemCount; i++) {
                    const char *itemName = names->get(i).p;
                    int itemSection = _implementation->findSection(itemName, 0);
                    if (itemSection == -1) {
                        return igSmartPointer<igObject>((igObject *)0, kRetainReference);
                    }
                    valueNames->append(itemName);
                    igMetaFieldList *subFields = ((igCompoundMetaField *)elementField)->getFieldList();
                    char *member = element;
                    int subFieldCount = subFields->_count;
                    igMetaField *subField;
                    for (int j = 0; j < subFieldCount; j++, member = (char *)subField->align((int)(member + subField->getSize()))) {
                        subField = ((igMetaField **)subFields->_data)[j];
                        const char *subName = subField->getFieldName();
                        igStringRef text;
                        if (_implementation->getValue(itemSection, subName, text, "", 0) == false) {
                            continue;
                        }
                        subField->setMemoryByString(member, text.p, 0);
                    }
                    element += elementField->getSize();
                }
            } else if (elementField->isOfType(igObjectRefMetaField::getClassMeta())) {
                igSmartPointer<igObject> *element = *(igSmartPointer<igObject> **)((char *)(igObject *)list + dataField->_offset);
                for (int i = 0; i < itemCount; i++, element++) {
                    const char *itemName = names->get(i).p;
                    igSmartPointer<igObject> created = generateObject(itemName, 0);
                    igObject *item = created;
                    if (item == 0) {
                        return igSmartPointer<igObject>((igObject *)0, kRetainReference);
                    }
                    *element = item;
                    valueNames->append(itemName);
                }
            } else {
                char *element = *(char **)((char *)(igObject *)list + dataField->_offset);
                unsigned char isEnum = elementField->isOfType(igEnumMetaField::getClassMeta());
                for (int i = 0; i < itemCount; i++) {
                    const char *itemName = names->get(i).p;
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
            igSmartPointer<igObject> object = generateObject(value.p, 0);
            if (object == 0) {
                return igSmartPointer<igObject>((igObject *)0, kRetainReference);
            }
            if (isNotOfType(object, objectType)) {
                return igSmartPointer<igObject>((igObject *)0, kRetainReference);
            }
            result = object;
            valueNames->append(value);
        }
    }
    name->set(objectName);
    name->append(".file");
    if (_implementation->getValue(objectSection, name->getBuffer(), value, "", 0)) {
        return igSmartPointer<igObject>((igObject *)0, kRetainReference);
    }
    name->set(objectName);
    name->append(".function");
    if (_implementation->getValue(objectSection, name->getBuffer(), value, "", 0)) {
        if (result != 0) {
            return igSmartPointer<igObject>((igObject *)0, kRetainReference);
        }
        igSmartPointer<igObject> function = generateObject(value.p, 0);
        if (function == 0) {
            return igSmartPointer<igObject>((igObject *)0, kRetainReference);
        }
        if (!(function)->isOfType(igShaderFunction::getClassMeta())) {
            return igSmartPointer<igObject>((igObject *)0, kRetainReference);
        }
        igSmartPointer<igObject> computed = ((igShaderFunction *)(igObject *)function)->apply();
        if (isNotOfType((igObject *)(igObject *)computed, objectType)) {
            return igSmartPointer<igObject>((igObject *)0, kRetainReference);
        }
        result = computed;
        valueNames->append(value);
    }
    return result;
}

igObjectStringMap *igIniShaderFactory::getCachedObjects(const char *implementationName)
{
    return _cachedObjects.p;
}

/* The object a section describes: an instance of its `type`, with the fields its `fields` entry lists read into it. An
 * object is shared through the implementation's cache unless a user value went into it or `const` says otherwise. */
igSmartPointer<igObject> igIniShaderFactory::generateObject(const char *objectName, bool disableCaching)
{
    int section = _implementation->findSection(objectName, 0);
    if (section == -1) {
        return igSmartPointer<igObject>((igObject *)0, kRetainReference);
    }
    igStringRef text;
    if (_implementation->getValue(section, "type", text, "", 0) == false) {
        return igSmartPointer<igObject>((igObject *)0, kRetainReference);
    }
    igMetaObject *type = igMetaObject::findType(text.p);
    if (type == 0) {
        return igSmartPointer<igObject>((igObject *)0, kRetainReference);
    }
    igSmartPointer<igObject> object = type->createInstanceRef(_mp.p);
    if (object == 0) {
        return igSmartPointer<igObject>((igObject *)0, kRetainReference);
    }
    igSmartPointer<igStringRefList> fieldNames = igSmartPointer<igStringRefList>(igStringRefList::_instantiateRefFromPool(getMemoryPool()));
    _implementation->getValue(section, "fields", fieldNames, 0);
    int count = fieldNames->_count;
    for (int i = 0; i < count; i++) {
        const char *fieldName = fieldNames->get(i).p;
        igMetaField *field = type->getMetaField(fieldName);
        if (field == 0) {
            return igSmartPointer<igObject>((igObject *)0, kRetainReference);
        }
        if (!readFieldValue(section, fieldName, object, field, disableCaching)) {
            return igSmartPointer<igObject>((igObject *)0, kRetainReference);
        }
    }
    bool cached;
    {
        bool cachedDefault = !(bool)disableCaching;
        cached = cachedDefault;
        _implementation->getValue(section, "const", cached, cachedDefault, 0);
    }
    if (cached != 0) {
        igObjectStringMap *cache = getCachedObjects(_implementationName.p);
        igObject *existing = cache->findObject(objectName);
        if (existing != 0) {
            if (existing->isAlikeShallow(object)) {
                return igSmartPointer<igObject>(existing, kRetainReference);
            }
            return object;
        }
        cache->addObject(objectName, object.p);
    }
    return object;
}

/* Gives each processor field that names one of a pass's objects that object: the object's name is looked up among the
 * fields' values, and the field with the value takes it when it is of the field's type. */
void igIniShaderFactory::mapProcessorFields(igShaderProcessor *processor, igObjectList *objects, igStringRefList *objectNames, igStringRefList *processorFieldMap, igStringRefList *processorFieldReversedMap)
{
    for (int i = 0; i < objects->_count; i++) {
        igObject *object = objectAt(objects, i);
        igStringRef name = objectNames->get(i);
        int index = processorFieldMap->find(name);
        if (index != -1) {
            igStringRef fieldName = processorFieldReversedMap->get(index);
            igObjectRefMetaField *field = dw4_cast_or_null<igObjectRefMetaField>(processor->getMeta()->getMetaField(fieldName.p));
            if (field != 0 && object->isOfType(field->_metaObject)) {
                field->set(processor, object);
            }
        }
    }
}

/* Hands the shader's integer, float and boolean user parameters to a driver database, so that its settings can depend on
 * them. */
void igIniShaderFactory::addUserParameters(igDriverDatabase *driverDB, igObjectStringMap *userParameters)
{
    igSmartPointer<igStringObj> text = igStringObj::_instantiateRefFromPool(getMemoryPool());
    for (int i = 0; i < userParameters->getCount(); i++) {
        igObject *value = userParameters->getObject(i);
        if (value->isOfType(igIntObject::getClassTypeSafe())) {
            ((igStringObj *)((int)text.p))->formatInt(((igIntObject *)(void *)value)->_value, "%d");
            driverDB->setSubProperty(igDriverDatabase::USER_INT, userParameters->getObjectName(i), text->getBuffer());
        } else if (value->isOfType(igFloatObject::getClassTypeSafe())) {
            ((igStringObj *)((int)text.p))->formatFloat(((igFloatObject *)(void *)value)->_value, "%f");
            driverDB->setSubProperty(igDriverDatabase::USER_FLOAT, userParameters->getObjectName(i), text->getBuffer());
        } else if (value->isOfType(igBoolObject::getClassTypeSafe())) {
            ((igStringObj *)((int)text.p))->formatBool(((igBoolObject *)(void *)value)->_value, 0);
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
    userParameters->addObject(parameterName, (igObject *)group->_childList.p);
}
}
}

static inline igObject *asAttrList(igObject *object) {
    if (object != 0 && object->isOfType(igAttrList::getClassMeta()) != 0) {
        return object;
    }
    return 0;
}

static inline igObject *asNodeList(igObject *object) {
    if (object != 0 && object->isOfType(igNodeList::getClassMeta()) != 0) {
        return object;
    }
    return 0;
}

/* Drops the first string of the list: one release balances the copy, the other drops the list's
 * own reference before the slot is removed. */
static inline void removeFirst(igStringRefList *list) {
    {
        igStringRef removed = list->get(0);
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
bool igIniShaderFactory::doConfigure(igSimpleShader *toConfigure, igCapabilityManager *platformCapabilities)
{
    bool useRenderPackage;
    igShaderData *shaderData;
    int i;
    int processorSection;
    int passCount;
    const char *passName;
    int passSection;
    igObject *found;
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
    addChildMappings(_data->_objectMappings, "shader_childList", toConfigure);
    igStringRef implementationName;
    if (_implementation->getValue(section, "implementation", implementationName, "", 0) == false) {
        return false;
    }
    section = _implementation->findSection(implementationName.p, 0);
    if (section == -1) {
        return false;
    }
    igSmartPointer<igStringRefList> passNames = igStringRefList::_instantiateRefFromPool(getMemoryPool());
    if (_implementation->getValue(section, "passes", passNames.p, 0) == 0) {
        return false;
    }
    igStringRef processorName;
    igSmartPointer<igShaderProcessor> processor;
    igSmartPointer<igStringRefList> valueNames = igStringRefList::_instantiateRefFromPool(getMemoryPool());
    igSmartPointer<igStringRefList> valueFields = igStringRefList::_instantiateRefFromPool(getMemoryPool());
    passCount = passNames.p->_count;
    if (_implementation->getValue(section, "processor", processorName, "", 0) != false) {
        processorSection = _implementation->findSection(processorName.p, 0);
        processor = igSmartPointer<igShaderProcessor>(generateObject(processorName.p, 1));
        igSmartPointer<igStringRefList> pending = igStringRefList::_instantiateRefFromPool(getMemoryPool());
        _implementation->getValue(processorSection, "fields", pending.p, 0);
        igSmartPointer<igStringObj> value(igStringObj::_instantiateRefFromPool(getMemoryPool()));
        igSmartPointer<igStringObj> key(igStringObj::_instantiateRefFromPool(getMemoryPool()));
        while (pending.p->_count != 0) {
            key->set(pending->getFirst().p);
            key->append(".value");
            value->set("");
            bool named = _implementation->getValue(processorSection, key->getBuffer(), value, "", 0);
            if (!named) {
                key->set(pending->getFirst().p);
                key->append(".function");
                value->set("");
                named = _implementation->getValue(processorSection, key->getBuffer(), value, "", 0);
            }
            if (named) {
                valueNames->append(value->getBuffer());
                valueFields->append(pending->getFirst());
            }
            removeFirst(pending.p);
        }
    }
    if (processor.p == 0) {
        igMemoryPool *pool = _mp.p;
        processor = igShaderProcessor::_instantiateRefFromPool(pool);
    }
    useRenderPackage = false;
    if (_implementation->getValue(section, "useRenderPackage", useRenderPackage, 0, 0)) {
        toConfigure->setRenderPackageState(useRenderPackage);
    }
    toConfigure->setShaderProcessor(processor.p);
    shaderData->setPassCount(passCount);
    igSmartPointer<igStringRefList> objectNames(igStringRefList::_instantiateRefFromPool(getMemoryPool()));
    for (i = 0; i < passCount; i++) {
        toConfigure->setPassState(i, true);
        passName = passNames->get(i).p;
        passSection = _implementation->findSection(passName, 0);
        if (passSection == -1) {
            return false;
        }
        igSmartPointer<igObject> pushAttrs((igObject *)0, kRetainReference);
        igSmartPointer<igObject> popAttrs((igObject *)0, kRetainReference);
        igSmartPointer<igObject> childNodes((igObject *)0, kRetainReference);
        igSmartPointer<igObject> object((igObject *)0, kRetainReference);
        object = readObjectValue(passSection, "pushAttrs", igAttrList::getClassMeta(), objectNames.p);
        found = object.p;
        if (found != 0) {
            pushAttrs = asAttrList(found);
            mapProcessorFields(processor, (igObjectList *)pushAttrs.p, objectNames.p, valueNames.p, valueFields.p);
            object = readObjectValue(passSection, "popAttrs", igAttrList::getClassMeta(), objectNames.p);
            found = object.get();
            if (found == 0) {
                return false;
            }
            popAttrs = asAttrList(found);
            mapProcessorFields(processor, (igObjectList *)popAttrs.p, objectNames.p, valueNames.p, valueFields.p);
        } else {
            object = readObjectValue(passSection, "attrs", igAttrList::getClassMeta(), objectNames.p);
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

bool igIniShaderFactory::configureShader(igSimpleShader *toConfigure, igInterpretedShaderData *configuration, igCapabilityManager *platformCapabilities)
{
    bool useDefault = 1;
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
        for (i = 0; i < tokenStream->_count; i++) {
            igDriverDatabase::Token *token = tokenStream->get(i);
            switch (token->_tokenType) {
            case igDriverDatabase::Token::PROPERTY:
                cacheConfigFiles(((igDriverDatabase::PropertyToken *)token)->_children);
                break;
            case igDriverDatabase::Token::SETTINGS: {
                igDriverDatabase::AssignmentList *assignments = ((igDriverDatabase::SettingsToken *)token)->_assignments;
                for (j = 0; j < assignments->_count; j++) {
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
        if (name.p != 0) {
            igSmartPointer<igDriverDatabase> driverDB((igDriverDatabase *)0, kRetainReference);
            driverDB = loadDriverFile(name.p);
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
            igShaderInfo *info = (igShaderInfo *)igIGBResource->getInfoByType((const char *)text_system, "igShaderInfo", 0);
            if (info == 0 || !info->isOfType(igShaderInfo::getClassMeta())) {
                return result;
            }
            igIniShaderFactory *factory = (igIniShaderFactory *)((igObjectList *)info->_factoryList.p)->search((igStringMetaField *)k_implementationName, fileName);
            if (factory != 0) {
                cache = factory->_fileCache;
            } else {
                cache = _fileCache;
            }
        } else {
            cache = _fileCache;
        }
        igSmartPointer<igObject> cached(cache->findObject(fileName), kRetainReference);
        if (cached != 0 && ((igObject *)(igObject *)cached)->isOfType(igRegistry::getClassMeta())) {
            source = (igRegistry *)(igObject *)(igObject *)cached;
        }
    }
    if (source == 0) {
        igSmartPointer<igStringObj> path = igIniShaderManager::getShaderFilePath(fileName);
        if (path == 0) {
            return igSmartPointer<igRegistry>((igRegistry *)0, kRetainReference);
        }
        {
            igMemoryPool *pool = getMemoryPool();
            source = igRegistry::_instantiateRefFromPool(pool);
        }
        if (!source->load(path->getBuffer(), "")) {
            return igSmartPointer<igRegistry>((igRegistry *)0, kRetainReference);
        }
        if (_fileCachingMode != NO_CACHING) {
            cache->addObject(fileName, source.p);
        }
    }
    if (_fileCachingMode == NO_CACHING) {
        result = source;
    } else {
        {
            igMemoryPool *pool = getMemoryPool();
            result = igRegistry::_instantiateRefFromPool(pool);
        }
        result->merge(source, 1);
    }
    return result;
}

/* A driver database read from a file, starting from the object system's own properties. */
igSmartPointer<igDriverDatabase> igIniShaderFactory::loadDriverFile(const char *fileName)
{
    igSmartPointer<igDriverDatabase> result((igDriverDatabase *)0, kRetainReference);
    igSmartPointer<igStringObj> text = loadTextFile(fileName);
    if (text != 0) {
        igMemoryPool *pool = getMemoryPool();
        result = igDriverDatabase::_instantiateRefFromPool(pool);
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
    igSmartPointer<igStringObj> result((igStringObj *)0, kRetainReference);
    igSmartPointer<igObjectStringMap> cache((igObjectStringMap *)0, kRetainReference);
    if (fileName == 0) {
        return igSmartPointer<igStringObj>((igStringObj *)0, kRetainReference);
    }
    if (_fileCachingMode != NO_CACHING) {
        if (_fileCachingMode == GLOBAL_CACHE) {
            igShaderInfo *info = (igShaderInfo *)igIGBResource->getInfoByType((const char *)text_system, "igShaderInfo", 0);
            if (info == 0 || !info->isOfType(igShaderInfo::getClassMeta())) {
                return igSmartPointer<igStringObj>((igStringObj *)0, kRetainReference);
            }
            igIniShaderFactory *factory = (igIniShaderFactory *)((igObjectList *)info->_factoryList.p)->search((igStringMetaField *)k_implementationName, fileName);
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
            result = (igStringObj *)(void *)cached;
        }
    }
    if (result == 0) {
        igSmartPointer<igStringObj> path = igIniShaderManager::getShaderFilePath(fileName);
        if (path == 0) {
            return igSmartPointer<igStringObj>((igStringObj *)0, kRetainReference);
        }
        result = igStringObj::_instantiateRefFromPool(getMemoryPool());
        igSmartPointer<igFile> file = igSmartPointer<igFile>(igFile::_instantiateRefFromPool(getMemoryPool()));
        if (file->fopen(path->getBuffer(), "rb") == 0) {
            return igSmartPointer<igStringObj>((igStringObj *)0, kRetainReference);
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
            cache->addObject(fileName, result.p);
        }
    }
    return result;
}
}
}

