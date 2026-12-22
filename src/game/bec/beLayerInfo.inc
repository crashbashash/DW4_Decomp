namespace Gap {
namespace Bec {

igMetaObject *beLayerInfo::_Meta;
igMetaField *beLayerInfo::k_groups;

igMetaObject *beLayerInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLayerInfo::retrieveVTablePointer()
{
    beLayerInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beLayerInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLayerInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beLayerGroupList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beLayerInfo",
        sizeof(beLayerInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beLayerInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_groups" };
    static igMetaField **enumStorage[] = { &k_groups };
    static int offsets[] = { 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beLayerGroupList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

