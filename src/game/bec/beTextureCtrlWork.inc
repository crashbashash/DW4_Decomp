namespace Gap {
namespace Bec {

igMetaObject *beTextureCtrlWork::_Meta;
igMetaField *beTextureCtrlWork::k_textureList;
igMetaField *beTextureCtrlWork::k_attributeList;

beTextureCtrlWork *beTextureCtrlWork::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beTextureCtrlWork *)_Meta->createInstance(pool);
}

igMetaObject *beTextureCtrlWork::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beTextureCtrlWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beTextureCtrlWork::retrieveVTablePointer()
{
    beTextureCtrlWork temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beTextureCtrlWork::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beTextureCtrlWork::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNamedObjectList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beTextureCtrlWork",
        sizeof(beTextureCtrlWork),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beTextureCtrlWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_textureList", "_attributeList" };
    static igMetaField **enumStorage[] = { &k_textureList, &k_attributeList };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

