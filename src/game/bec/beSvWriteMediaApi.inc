namespace Gap {
namespace Bec {

igMetaObject *beSvWriteMediaApi::_Meta;
igMetaField *beSvWriteMediaApi::k_nowGamedata;
igMetaField *beSvWriteMediaApi::k_saveWork;

beSvWriteMediaApi *beSvWriteMediaApi::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beSvWriteMediaApi *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beSvWriteMediaApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvWriteMediaApi::retrieveVTablePointer()
{
    beSvWriteMediaApi temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beSvWriteMediaApi::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSvWriteMediaApi::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beSvPlatBaseData::arkRegister, Gap::Bec::beSaveMemoryObj::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beSaveApi::arkRegisterInternal,
        Gap::Bec::beSaveApi::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSvWriteMediaApi",
        sizeof(beSvWriteMediaApi),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSvWriteMediaApi::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_nowGamedata", "_saveWork" };
    static igMetaField **enumStorage[] = { &k_nowGamedata, &k_saveWork };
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

