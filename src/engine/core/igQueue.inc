namespace Gap {
namespace Core {

igMetaObject *igQueue::_Meta;
igMetaField *igQueue::k_serviceThreads;

igQueue *igQueue::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igQueue *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igQueue::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igQueue::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igQueue::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igQueue::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igThreadList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igQueue",
        sizeof(igQueue),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igQueue::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_serviceThreads" };
    static igMetaField **enumStorage[] = { &k_serviceThreads };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igThreadList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_abstractProxy = (void (*)())Gap::Core::igStandardQueue::getClassMetaSafe;
}
}
}

