namespace Gap {
namespace Bec {

igMetaObject *beSeData::_Meta;
igMetaField *beSeData::k_sound;
igMetaField *beSeData::k_delay;

igMetaObject *beSeData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSeData::retrieveVTablePointer()
{
    beSeData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSeData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSeData::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beSeData",
        sizeof(beSeData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beSeData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool };
    static const char *names[] = { "_sound", "_delay" };
    static igMetaField **enumStorage[] = { &k_sound, &k_delay };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

