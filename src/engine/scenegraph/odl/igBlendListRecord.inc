namespace Gap {
namespace Sg {

igBlendListRecord *igBlendListRecord::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igBlendListRecord *)_Meta->createInstance(pool);
}

igMetaObject *igBlendListRecord::_Meta;
igMetaField *igBlendListRecord::k_attr;
igMetaField *igBlendListRecord::k_fwdPtr;

igMetaObject *igBlendListRecord::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBlendListRecord::retrieveVTablePointer()
{
    igBlendListRecord temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBlendListRecord::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBlendListRecord::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igBlendMatrixPaletteAttr::arkRegister, igAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igBlendListRecord",
        sizeof(igBlendListRecord),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igBlendListRecord::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_attr", "_fwdPtr" };
    static igMetaField **enumStorage[] = { &k_attr, &k_fwdPtr };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igBlendMatrixPaletteAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igAttr::getClassTypeLazy();
        metaField->_refCounted = 0;
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
