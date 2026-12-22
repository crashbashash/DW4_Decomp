namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlItemInfoWork::_Meta;
igMetaField *beNDMWMdlItemInfoWork::k_dbId;
igMetaField *beNDMWMdlItemInfoWork::k_itemObject;
igMetaField *beNDMWMdlItemInfoWork::k_kind;
igMetaField *beNDMWMdlItemInfoWork::k_isNamed;
igMetaField *beNDMWMdlItemInfoWork::k_dispPlayerRamNo;
igMetaField *beNDMWMdlItemInfoWork::k_isDispName;
igMetaField *beNDMWMdlItemInfoWork::k_fontType;
igMetaField *beNDMWMdlItemInfoWork::k_isColorLight;

beNDMWMdlItemInfoWork *beNDMWMdlItemInfoWork::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMdlItemInfoWork *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMdlItemInfoWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlItemInfoWork::retrieveVTablePointer()
{
    beNDMWMdlItemInfoWork temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNDMWMdlItemInfoWork::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMdlItemInfoWork::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWItemBase::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrlInfoWork::arkRegisterInternal,
        beModelCtrlInfoWork::getClassMeta,
        getClassMetaSafe,
        "beNDMWMdlItemInfoWork",
        sizeof(beNDMWMdlItemInfoWork),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWMdlItemInfoWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_dbId", "_itemObject", "_kind", "_isNamed", "_dispPlayerRamNo", "_isDispName", "_fontType", "_isColorLight" };
    static igMetaField **enumStorage[] = { &k_dbId, &k_itemObject, &k_kind, &k_isNamed, &k_dispPlayerRamNo, &k_isDispName, &k_fontType, &k_isColorLight };
    static int offsets[] = { 236, 240, 244, 248, 252, 256, 260, 264 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beNDMWItemBase::getClassTypeLazy();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

