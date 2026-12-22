namespace Gap {
namespace Core {

igMetaObject *igThreadManager::_Meta;
igMetaField *igThreadManager::k_threadList;
igMetaField *igThreadManager::k_sema;
igMetaEnum *igThread::Priority_Meta;
igMetaEnum *igThread::State_Meta;
igMetaEnum *igThread::Scope_Meta;
igMetaEnum *igThread::Type_Meta;

igThreadManager *igThreadManager::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igThreadManager *)_Meta->createInstance(pool);
}

igMetaObject *igThreadManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igThreadManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igThreadManager::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNonRefCountedThreadList::arkRegister, igSemaphore::arkRegister, 0 };

    _libIGCore_Init();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igThreadManager",
        sizeof(igThreadManager),
        0,
        &arkRegisterInitialize,
        igThreadManager::arkRegisterUser,
        regFunctions
    );
}

void igThreadManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_threadList", "_sema" };
    static igMetaField **enumStorage[] = { &k_threadList, &k_sema };
    static int offsets[] = { 8, 12 };
    _Meta->_volatile = 1;
    igMetaObject *metaObject = _Meta;
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNonRefCountedThreadList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igSemaphore::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2ThreadManager::getClassMetaSafe;
    igMetaObject::registerClassDestructor(_classDestructor);
}

void igThreadManager::arkRegisterUser() {
    userRegister();
}

void igThreadManager::_classDestructor() {
    userUnregister();
}
}
}
