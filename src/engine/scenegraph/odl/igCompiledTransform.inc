namespace Gap {
namespace Sg {

igCompiledTransform *igCompiledTransform::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igCompiledTransform *)_Meta->createInstance(pool);
}

igMetaObject *igCompiledTransform::_Meta;
igMetaField *igCompiledTransform::k_parentIdx;
igMetaField *igCompiledTransform::k_source;
igMetaField *igCompiledTransform::k_moIdx;
igMetaField *igCompiledTransform::k_invJoint;
igMetaField *igCompiledTransform::k_name;
igMetaField *igCompiledTransform::k_isNode;
igMetaField *igCompiledTransform::k_isJointChainStart;
igMetaField *igCompiledTransform::k_boneIndex;

igMetaObject *igCompiledTransform::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCompiledTransform::retrieveVTablePointer()
{
    igCompiledTransform temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCompiledTransform::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCompiledTransform::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTransformSource::arkRegister, igStringObj::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igCompiledTransform",
        sizeof(igCompiledTransform),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCompiledTransform::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_parentIdx", "_source", "_moIdx", "_invJoint", "_name", "_isNode", "_isJointChainStart", "_boneIndex" };
    static igMetaField **enumStorage[] = { &k_parentIdx, &k_source, &k_moIdx, &k_invJoint, &k_name, &k_isNode, &k_isJointChainStart, &k_boneIndex };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 29, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igMetaField *metaField = metaObject->getIndexedMetaField(start + 0);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igTransformSource::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = metaObject->getIndexedMetaField(start + 3);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igStringObj::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = metaObject->getIndexedMetaField(start + 6);
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = metaObject->getIndexedMetaField(start + 7);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
