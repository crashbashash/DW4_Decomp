namespace Gap {
namespace Sg {

igMetaObject *igTraversal::_Meta;
igMetaField *igTraversal::k_nodeSelectProcEnabled;
igMetaField *igTraversal::k_nodeSelectProc;
igMetaField *igTraversal::k_timeLong;
igMetaField *igTraversal::k_userTimeState;
igMetaField *igTraversal::k_travProcs;
igTraversalFunctionList *igTraversal::travProcs;

igMetaObject *igTraversal::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTraversal::retrieveVTablePointer()
{
    igTraversal temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTraversal::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTraversal::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTraversalFunctionList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igTraversal",
        sizeof(igTraversal),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        igTraversal::arkRegisterUser,
        regFunctions
    );
}

void igTraversal::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_nodeSelectProcEnabled", "_nodeSelectProc", "_timeLong", "_userTimeState", "_travProcs" };
    static igMetaField **enumStorage[] = { &k_nodeSelectProcEnabled, &k_nodeSelectProc, &k_timeLong, &k_userTimeState, &k_travProcs };
    static int offsets[] = { 8, 12, 16, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igTraversalFunctionList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    igMetaObject::registerClassDestructor(_classDestructor);
}

void igTraversal::arkRegisterUser() {
    userRegister();
    igMetaObject::registerClassRegistrationCallback(registerClass);
}

void igTraversal::_classDestructor()
{
    userUnregister();
}
}
}
