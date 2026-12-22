namespace Gap {
namespace Bec {

igMetaObject *beSvFileMakeApi::_Meta;
igMetaField *beSvFileMakeApi::k_earlyGamedata;
igMetaField *beSvFileMakeApi::k_saveWork;

beSvFileMakeApi *beSvFileMakeApi::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beSvFileMakeApi *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beSvFileMakeApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvFileMakeApi::retrieveVTablePointer()
{
    beSvFileMakeApi temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beSvFileMakeApi::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSvFileMakeApi::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beSvPlatBaseData::arkRegister, Gap::Bec::beSaveMemoryObj::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beSaveApi::arkRegisterInternal,
        Gap::Bec::beSaveApi::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSvFileMakeApi",
        sizeof(beSvFileMakeApi),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSvFileMakeApi::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_earlyGamedata", "_saveWork" };
    static igMetaField **enumStorage[] = { &k_earlyGamedata, &k_saveWork };
    static int offsets[] = { 64, 68 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beSvPlatBaseData::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::beSaveMemoryObj::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

