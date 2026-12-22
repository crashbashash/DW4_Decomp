namespace Gap {
namespace Sg {

igFrustCullTraversal *igFrustCullTraversal::_instantiateFromPool(igMemoryPool *pool) {
    arkRegister();
    return (igFrustCullTraversal *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFrustCullTraversal::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFrustCullTraversal::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igClippingStateAttr::arkRegister, igAABox::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igCommonTraversal::arkRegisterInternal,
        igCommonTraversal::getClassMeta,
        getClassMetaSafe,
        "igFrustCullTraversal",
        sizeof(igFrustCullTraversal),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        regFunctions
    );
}

void igFrustCullTraversal::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_compMat", "_curMVMat", "_curProjectionMat", "_cd", "_outerFrustCullScale", "_outerScissorWindowScale", "_boundingBox" };
    static igMetaField **enumStorage[] = { &k_compMat, &k_curMVMat, &k_curProjectionMat, &k_cd, &k_outerFrustCullScale, &k_outerScissorWindowScale, &k_boundingBox };
    static int offsets[] = { 476, 540, 544, 548, 552, 556, 472 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                                  igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igClippingStateAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(1.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(2.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igAABox::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    igMetaObject::registerClassDestructor(_classDestructor);
}

void igFrustCullTraversal::arkRegisterUser() {
    userRegister();
    igMetaObject::registerClassRegistrationCallback(registerClass);
}

void igFrustCullTraversal::_classDestructor()
{
    userUnregister();
}
}
}
