namespace Gap {
namespace Bec {

igMetaObject *beFontGeomAttrPair::_Meta;
igMetaField *beFontGeomAttrPair::k_category;
igMetaField *beFontGeomAttrPair::k_panel;
igMetaField *beFontGeomAttrPair::k_geomAttrs;

beFontGeomAttrPair *beFontGeomAttrPair::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beFontGeomAttrPair *)_Meta->createInstance(pool);
}

igMetaObject *beFontGeomAttrPair::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beFontGeomAttrPair::retrieveVTablePointer()
{
    beFontGeomAttrPair temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beFontGeomAttrPair::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beFontGeomAttrPair::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGeometryAttrList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beFontGeomAttrPair",
        sizeof(beFontGeomAttrPair),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beFontGeomAttrPair::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_category", "_panel", "_geomAttrs" };
    static igMetaField **enumStorage[] = { &k_category, &k_panel, &k_geomAttrs };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igGeometryAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

