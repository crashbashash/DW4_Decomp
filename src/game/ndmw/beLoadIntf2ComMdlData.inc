namespace Gap {
namespace Bec {

igMetaObject *beLoadIntf2ComMdlData::_Meta;
igMetaField *beLoadIntf2ComMdlData::k_ramNo;
igMetaField *beLoadIntf2ComMdlData::k_openSQ;
igMetaField *beLoadIntf2ComMdlData::k_infoName;

beLoadIntf2ComMdlData *beLoadIntf2ComMdlData::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beLoadIntf2ComMdlData *)_Meta->createInstance(pool);
}

igMetaObject *beLoadIntf2ComMdlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLoadIntf2ComMdlData::retrieveVTablePointer()
{
    beLoadIntf2ComMdlData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beLoadIntf2ComMdlData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLoadIntf2ComMdlData::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beLoadIntf2ComMdlData",
        sizeof(beLoadIntf2ComMdlData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beLoadIntf2ComMdlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_ramNo", "_openSQ", "_infoName" };
    static igMetaField **enumStorage[] = { &k_ramNo, &k_openSQ, &k_infoName };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

