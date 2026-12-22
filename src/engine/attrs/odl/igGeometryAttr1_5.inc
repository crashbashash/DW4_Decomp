namespace Gap {
namespace Attrs {

igMetaObject *igGeometryAttr1_5::_Meta;
igMetaField *igGeometryAttr1_5::k_stripLengths;
}
}

namespace Gap {
namespace Attrs {

igMetaObject *igGeometryAttr1_5::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGeometryAttr1_5::retrieveVTablePointer()
{
    igGeometryAttr1_5 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Attrs {

void igGeometryAttr1_5::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGeometryAttr1_5::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igPrimLengthArray::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGeometryAttr::arkRegisterInternal,
        igGeometryAttr::getClassMeta,
        getClassMetaSafe,
        "igGeometryAttr1_5",
        sizeof(igGeometryAttr1_5),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igGeometryAttr1_5::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_stripLengths" };
    static igMetaField **enumStorage[] = { &k_stripLengths };
    static int offsets[] = { 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igPrimLengthArray::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
