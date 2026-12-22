namespace Gap {
namespace Bec {

igMetaObject *beAction2JOINTSET::_Meta;
igMetaField *beAction2JOINTSET::k_startTime;
igMetaField *beAction2JOINTSET::k_endTime;
igMetaField *beAction2JOINTSET::k_loopMode;

igMetaObject *beAction2JOINTSET::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beAction2JOINTSET::retrieveVTablePointer()
{
    beAction2JOINTSET temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beAction2JOINTSET::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beAction2JOINTSET::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beAction2JOINTSET",
        sizeof(beAction2JOINTSET),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beAction2JOINTSET::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_startTime", "_endTime", "_loopMode" };
    static igMetaField **enumStorage[] = { &k_startTime, &k_endTime, &k_loopMode };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

