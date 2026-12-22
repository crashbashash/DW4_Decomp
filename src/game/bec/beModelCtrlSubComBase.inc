namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlSubComBase::_Meta;
igMetaField *beModelCtrlSubComBase::k_isOneSet;
igMetaField *beModelCtrlSubComBase::k_runFrame;
igMetaField *beModelCtrlSubComBase::k_startFrame;

igMetaObject *beModelCtrlSubComBase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beModelCtrlSubComBase::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlSubComBase::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlSubComBase",
        sizeof(beModelCtrlSubComBase),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlSubComBase::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_isOneSet", "_runFrame", "_startFrame" };
    static igMetaField **enumStorage[] = { &k_isOneSet, &k_runFrame, &k_startFrame };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(0.0f);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

