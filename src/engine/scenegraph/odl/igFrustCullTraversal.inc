namespace Gap {
namespace Sg {

igFrustCullTraversal *igFrustCullTraversal::_instantiateFromPool(igMemoryPoolView *pool) {
    arkRegister();
    return (igFrustCullTraversal *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igFrustCullTraversal::_Meta;
igMetaField *igFrustCullTraversal::k_compMat;
igMetaField *igFrustCullTraversal::k_curMVMat;
igMetaField *igFrustCullTraversal::k_curProjectionMat;
igMetaField *igFrustCullTraversal::k_cd;
igMetaField *igFrustCullTraversal::k_outerFrustCullScale;
igMetaField *igFrustCullTraversal::k_outerScissorWindowScale;
igMetaField *igFrustCullTraversal::k_boundingBox;
igTraversalFunctionList *igFrustCullTraversal::travProcs;

igMetaObject *igFrustCullTraversal::getClassTypeSafe()
{
    igMetaObject *g = _Meta;
    if (!g || ((g->_validity & 4) != 0) == false)
        arkRegister();
    return _Meta;
}

void *igFrustCullTraversal::retrieveVTablePointer()
{
    igFrustCullTraversal temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igFrustCullTraversal::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igFrustCullTraversal::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Attrs::igClippingStateAttr::arkRegister, Gap::Math::igAABox::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igCommonTraversal::arkRegisterInternal,
        Gap::Sg::igCommonTraversal::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igFrustCullTraversal",
        sizeof(igFrustCullTraversal),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        (igMetaObjectCallback)arkRegisterUser,
        regFunctions
    );
}

void igFrustCullTraversal::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_compMat", "_curMVMat", "_curProjectionMat", "_cd", "_outerFrustCullScale", "_outerScissorWindowScale", "_boundingBox" };
    static igMetaField **enumStorage[] = { &k_compMat, &k_curMVMat, &k_curProjectionMat, &k_cd, &k_outerFrustCullScale, &k_outerScissorWindowScale, &k_boundingBox };
    static int offsets[] = { 476, 540, 544, 548, 552, 556, 472 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 7);
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                                  igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)igClippingStateAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(1.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(2.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Math::igAABox::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    igMetaObject_AddExitCallback((int)_classDestructor);
}

void igFrustCullTraversal::arkRegisterUser() {
    userRegister();
    igMetaObject_AddRegistrationCallback((int)((int *)registerClass));
}

void igFrustCullTraversal::_classDestructor()
{
    userUnregister();
}
}
}
