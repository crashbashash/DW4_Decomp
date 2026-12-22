namespace Gap {
namespace Attrs {

igMetaObject *igViewportAttr::_Meta;
igMetaField *igViewportAttr::k_x;
igMetaField *igViewportAttr::k_y;
igMetaField *igViewportAttr::k_w;
igMetaField *igViewportAttr::k_h;
igMetaField *igViewportAttr::k_scissorExt;
igMetaField *igViewportAttr::k_nearZ;
igMetaField *igViewportAttr::k_farZ;

igMetaObject *igViewportAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igViewportAttr::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewportAttr::retrieveVTablePointer()
{
    igViewportAttr temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igViewportAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igViewportAttr::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igScissorExt::arkRegister, 0 };

    _libIGAttrs_Init();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igViewportAttr",
        sizeof(igViewportAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igViewportAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_x", "_y", "_w", "_h", "_scissorExt", "_nearZ", "_farZ" };
    static igMetaField **enumStorage[] = { &k_x, &k_y, &k_w, &k_h, &k_scissorExt, &k_nearZ, &k_farZ };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(639);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(447);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igScissorExt::getClassTypeLazy();
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReference;
        metaField->_shallowCopyMethod = igMetaField::kCopyByReference;
        metaField->_isAlikeShallowMethod = 3;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(1.0f);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

