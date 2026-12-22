namespace Gap {
namespace Bec {

igMetaObject *beWeapon::_Meta;
igMetaField *beWeapon::k_attachDataList;

beWeapon *beWeapon::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beWeapon *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beWeapon::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beWeapon::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beWeapon::retrieveVTablePointer()
{
    beWeapon temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beWeapon::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beWeapon::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { beWeaponAttachDataList_EnsureRegistered, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoManager::arkRegisterInternal,
        Gap::Bec::beBaseInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beWeapon",
        sizeof(beWeapon),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beWeapon::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_attachDataList" };
    static igMetaField **enumStorage[] = { &k_attachDataList };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)beWeaponAttachDataList_GetOrCreateMetaObject();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

