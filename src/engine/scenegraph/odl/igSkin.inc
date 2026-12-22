namespace Gap {
namespace Sg {

igMetaObject *igSkin::_Meta;
igMetaField *igSkin::k_skinnedGraph;
igMetaField *igSkin::k_bound;

igMetaObject *igSkin::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igSkin::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igSkin::retrieveVTablePointer()
{
    igSkin temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igSkin::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igSkin::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNode::arkRegister, igAABox::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igSkin",
        sizeof(igSkin),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igSkin::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_skinnedGraph", "_bound" };
    static igMetaField **enumStorage[] = { &k_skinnedGraph, &k_bound };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNode::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igAABox::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
