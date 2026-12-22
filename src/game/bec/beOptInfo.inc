namespace Gap {
namespace Bec {

igMetaObject *beOptInfo::_Meta;
igMetaField *beOptInfo::k_buildNo;
igMetaField *beOptInfo::k_isAsm;
igMetaField *beOptInfo::k_libOpt;
igMetaField *beOptInfo::k_libAsm;

igMetaObject *beOptInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beOptInfo::retrieveVTablePointer()
{
    beOptInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beOptInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beOptInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfo::arkRegisterInternal,
        igInfo::getClassMeta,
        getClassMetaSafe,
        "beOptInfo",
        sizeof(beOptInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beOptInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_buildNo", "_isAsm", "_libOpt", "_libAsm" };
    static igMetaField **enumStorage[] = { &k_buildNo, &k_isAsm, &k_libOpt, &k_libAsm };
    static int offsets[] = { 20, 24, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(0);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(0);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

