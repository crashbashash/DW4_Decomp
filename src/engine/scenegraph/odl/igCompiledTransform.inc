namespace Gap {
namespace Sg {

igCompiledTransform *igCompiledTransform::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igCompiledTransform *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCompiledTransform::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCompiledTransform::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Sg::igTransformSource::arkRegister, Gap::Core::igStringObj::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCompiledTransform",
        sizeof(igCompiledTransform),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCompiledTransform::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_parentIdx", "_source", "_moIdx", "_invJoint", "_name", "_isNode", "_isJointChainStart", "_boneIndex" };
    static igMetaField **enumStorage[] = { &k_parentIdx, &k_source, &k_moIdx, &k_invJoint, &k_name, &k_isNode, &k_isJointChainStart, &k_boneIndex };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 29, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 8);
    {
        igMetaField *metaField = (igMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Sg::igTransformSource::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = (igMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Core::igStringObj::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = (igMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = (igMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
