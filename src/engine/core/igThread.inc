namespace Gap {
namespace Core {

igMetaEnum *igThread::getPriorityMetaEnum()
{
    static const char *names[] = { "kFirst", "kLow", "kNormal", "kHigh", "kUrgent", "kLast" };
    static int values[] = { kFirst, kLow, kNormal, kHigh, kUrgent, kLast };
    if (Priority_Meta == 0) {
        Priority_Meta = igMetaEnum::createMetaEnum("Priority", names, values, 6);
    }
    return Priority_Meta;
}

igMetaEnum *igThread::getStateMetaEnum()
{
    static const char *names[] = { "kJoinable", "kUnJoinable" };
    static int values[] = { kJoinable, kUnJoinable };
    if (State_Meta == 0) {
        State_Meta = igMetaEnum::createMetaEnum("State", names, values, 2);
    }
    return State_Meta;
}

igMetaEnum *igThread::getScopeMetaEnum()
{
    static const char *names[] = { "kLocal", "kGlobal", "kGlobalBound" };
    static int values[] = { kLocal, kGlobal, kGlobalBound };
    if (Scope_Meta == 0) {
        Scope_Meta = igMetaEnum::createMetaEnum("Scope", names, values, 3);
    }
    return Scope_Meta;
}

igMetaEnum *igThread::getTypeMetaEnum()
{
    static const char *names[] = { "kUser", "kSystem" };
    static int values[] = { kUser, kSystem };
    if (Type_Meta == 0) {
        Type_Meta = igMetaEnum::createMetaEnum("Type", names, values, 2);
    }
    return Type_Meta;
}

igMetaObject *igThread::_Meta;
igMetaField *igThread::k_priority;
igMetaField *igThread::k_type;
igMetaField *igThread::k_scope;
igMetaField *igThread::k_state;
igMetaField *igThread::k_arg;
igMetaField *igThread::k_stack;
igMetaField *igThread::k_stackSize;
igMetaField *igThread::k_function;
igMetaField *igThread::k_isMaster;
igMetaField *igThread::k_userStack;

igThread *igThread::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igThread *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igThread::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igThread::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igThread::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igThread::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igThread",
        sizeof(igThread),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

int g_igThread_defaultPriority = 0x80;

namespace Gap {
namespace Core {

void igThread::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_priority", "_type", "_scope", "_state", "_arg", "_stack", "_stackSize", "_function", "_isMaster", "_userStack" };
    static igMetaField **enumStorage[] = { &k_priority, &k_type, &k_scope, &k_state, &k_arg, &k_stack, &k_stackSize, &k_function, &k_isMaster, &k_userStack };
    static int offsets[] = { 24, 12, 16, 20, 28, 32, 36, 40, 44, 45 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 10);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(128);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Core::igThread::getPriorityMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Core::igThread::getTypeMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Core::igThread::getScopeMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Core::igThread::getStateMetaEnum;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(4096);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_abstractProxy = (void (*)())Gap::Core::igPsx2Thread::getClassMetaSafe;
}
}
}

