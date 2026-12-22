namespace Gap {
namespace Bec {

igMetaObject *beShadow01::_Meta;
igMetaField *beShadow01::k_svInfoList;
igMetaField *beShadow01::k_savePos;

beShadow01 *beShadow01::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beShadow01 *)_Meta->createInstance(pool);
}

igMetaObject *beShadow01::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beShadow01::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beShadow01::retrieveVTablePointer()
{
    beShadow01 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beShadow01::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beShadow01::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beShadow01InfoList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beShadow01",
        sizeof(beShadow01),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beShadow01::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_svInfoList", "_savePos" };
    static igMetaField **enumStorage[] = { &k_svInfoList, &k_savePos };
    static int offsets[] = { 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beShadow01InfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

