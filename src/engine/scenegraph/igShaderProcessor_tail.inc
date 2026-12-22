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
        FUN_001d9090((SkeletonBitOwnerView *)toConfigure, i, 1);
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
