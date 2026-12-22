namespace Gap {
namespace Sg {

igMetaObject *igIntersectTraversal::_Meta;
igMetaField *igIntersectTraversal::k_matStack;
igMetaField *igIntersectTraversal::k_nodeStack;
igMetaField *igIntersectTraversal::k_probe;
igMetaField *igIntersectTraversal::k_mode;
igMetaField *igIntersectTraversal::k_hitProc;
igMetaField *igIntersectTraversal::k_volumes;
igMetaField *igIntersectTraversal::k_ray;
igTraversalFunctionList *igIntersectTraversal::travProcs;

igMetaObject *igIntersectTraversal::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igIntersectTraversal::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIntersectTraversal::retrieveVTablePointer()
{
    igIntersectTraversal temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igIntersectTraversal::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igIntersectTraversal::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMatrixStack::arkRegister, igNodeList::arkRegister, igProbe::arkRegister, igVolumeList::arkRegister, igRay::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igTraversal::arkRegisterInternal,
        igTraversal::getClassMeta,
        getClassMetaSafe,
        "igIntersectTraversal",
        sizeof(igIntersectTraversal),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        regFunctions
    );
}

void igIntersectTraversal::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_matStack", "_nodeStack", "_probe", "_mode", "_hitProc", "_volumes", "_ray" };
    static igMetaField **enumStorage[] = { &k_matStack, &k_nodeStack, &k_probe, &k_mode, &k_hitProc, &k_volumes, &k_ray };
    static int offsets[] = { 32, 36, 40, 44, 48, 52, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igMatrixStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igNodeList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igProbe::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(5);
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igVolumeList::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igRay::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    igMetaObject::registerClassDestructor(_classDestructor);
}

void igIntersectTraversal::arkRegisterUser() {
    userRegister();
    igMetaObject::registerClassRegistrationCallback(registerClass);
}

void igIntersectTraversal::_classDestructor()
{
    userUnregister();
}
}
}
