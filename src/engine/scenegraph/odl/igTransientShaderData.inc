namespace Gap {
namespace Sg {

igMetaObject *igTransientShaderData::_Meta;
igMetaField *igTransientShaderData::k_attrPushLists;
igMetaField *igTransientShaderData::k_attrPopLists;
igMetaField *igTransientShaderData::k_dataPumps;
igMetaField *igTransientShaderData::k_childLists;

igMetaObject *igTransientShaderData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTransientShaderData::retrieveVTablePointer()
{
    igTransientShaderData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTransientShaderData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTransientShaderData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttrListList::arkRegister, igDataPumpInfo::arkRegister, igNodeListList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igShaderData::arkRegisterInternal,
        igShaderData::getClassMeta,
        getClassMetaSafe,
        "igTransientShaderData",
        sizeof(igTransientShaderData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igTransientShaderData::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getMetaField("_attrPushLists");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igObjectRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_metaObject = igAttrListList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
        metaField->_externalEnumStorage = &k_attrPushLists;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getMetaField("_attrPopLists");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igObjectRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_metaObject = igAttrListList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
        metaField->_externalEnumStorage = &k_attrPopLists;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getMetaField("_dataPumps");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igObjectRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_metaObject = igDataPumpInfo::getClassTypeLazy();
        metaField->setDefault(0);
        metaField->_persistent = 0;
        metaField->_externalEnumStorage = &k_dataPumps;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getMetaField("_childLists");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igObjectRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_metaObject = igNodeListList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
        metaField->_externalEnumStorage = &k_childLists;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}
