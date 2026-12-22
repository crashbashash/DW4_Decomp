namespace Gap {
namespace Gfx {

igMetaObject *igPsx2UserUCodeExt::_Meta;
igMetaField *igPsx2UserUCodeExt::k_context;
igMetaField *igPsx2UserUCodeExt::k_currentDListHandle;
igMetaField *igPsx2UserUCodeExt::k_pDLists;
igMetaField *igPsx2UserUCodeExt::k_bCompiling;

igMetaObject *igPsx2UserUCodeExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2UserUCodeExt::retrieveVTablePointer()
{
    igPsx2UserUCodeExt temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2UserUCodeExt::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2UserUCodeExt::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igPsx2VisualContext::arkRegister, igIntMetaField::arkRegister, igRawRefMetaField::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igUserUCodeExt::arkRegisterInternal,
        igUserUCodeExt::getClassMeta,
        getClassMetaSafe,
        "igPsx2UserUCodeExt",
        sizeof(igPsx2UserUCodeExt),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2UserUCodeExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_context", "_currentDListHandle", "_pDLists", "_bCompiling" };
    static igMetaField **enumStorage[] = { &k_context, &k_currentDListHandle, &k_pDLists, &k_bCompiling };
    static int offsets[] = { 20, 24, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igPsx2VisualContext::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igIntMetaField::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igRawRefMetaField::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
