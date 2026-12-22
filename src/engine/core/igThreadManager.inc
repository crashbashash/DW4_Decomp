namespace Gap {
namespace Core {

igMetaObject *igThreadManager::_Meta;
igMetaField *igThreadManager::k_threadList;
igMetaField *igThreadManager::k_sema;
igMetaEnum *igThread::Priority_Meta;
igMetaEnum *igThread::State_Meta;
igMetaEnum *igThread::Scope_Meta;
igMetaEnum *igThread::Type_Meta;

igThreadManager *igThreadManager::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igThreadManager *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igThreadManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igThreadManager::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igThreadManager::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igNonRefCountedThreadList::arkRegister, Gap::Core::igSemaphore::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igThreadManager",
        sizeof(igThreadManager),
        0,
        &arkRegisterInitialize,
        (igMetaObjectCallback)Gap::Core::igThreadManager::arkRegisterUser,
        regFunctions
    );
}

void igThreadManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_threadList", "_sema" };
    static igMetaField **enumStorage[] = { &k_threadList, &k_sema };
    static int offsets[] = { 8, 12 };
    _Meta->_volatile = 1;
    igMetaObject *metaObject = _Meta;
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igNonRefCountedThreadList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igSemaphore::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    _Meta->_abstractProxy = (int)Gap::Core::igPsx2ThreadManager::getClassMetaSafe;
    igMetaObject_AddExitCallback((int)_classDestructor);
}
}
}

