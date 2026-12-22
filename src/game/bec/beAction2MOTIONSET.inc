namespace Gap {
namespace Bec {

igMetaObject *beAction2MOTIONSET::_Meta;
igMetaField *beAction2MOTIONSET::k_hokanMode;
igMetaField *beAction2MOTIONSET::k_hokanTime;
igMetaField *beAction2MOTIONSET::k_loopMode;

igMetaObject *beAction2MOTIONSET::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beAction2MOTIONSET::retrieveVTablePointer()
{
    beAction2MOTIONSET temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beAction2MOTIONSET::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beAction2MOTIONSET::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beAction2MOTIONSET",
        sizeof(beAction2MOTIONSET),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beAction2MOTIONSET::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_hokanMode", "_hokanTime", "_loopMode" };
    static igMetaField **enumStorage[] = { &k_hokanMode, &k_hokanTime, &k_loopMode };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

