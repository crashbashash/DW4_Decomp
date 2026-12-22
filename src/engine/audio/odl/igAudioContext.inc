namespace Gap {
namespace Audio {

igMetaObject *igAudioContext::_Meta;
igMetaField *igAudioContext::k_immediateMode;

igAudioContext *igAudioContext::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igAudioContext *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igAudioContext::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAudioContext::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igAudioContext::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igAudioContext::arkRegisterInternal()
{
    AudioLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igAudioContext",
        sizeof(igAudioContext),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igAudioContext::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_immediateMode" };
    static igMetaField **enumStorage[] = { &k_immediateMode };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_abstractProxy = (void (*)())Gap::Audio::igPsx2AudioContext::getClassMetaSafe;
}
}
}
