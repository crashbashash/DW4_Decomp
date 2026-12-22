namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlItemInfoWork::_Meta;
igMetaField *beNDMWMdlItemInfoWork::k_dbId;
igMetaField *beNDMWMdlItemInfoWork::k_itemObject;
igMetaField *beNDMWMdlItemInfoWork::k_kind;
igMetaField *beNDMWMdlItemInfoWork::k_isNamed;
igMetaField *beNDMWMdlItemInfoWork::k_dispPlayerRamNo;
igMetaField *beNDMWMdlItemInfoWork::k_isDispName;
igMetaField *beNDMWMdlItemInfoWork::k_fontType;
igMetaField *beNDMWMdlItemInfoWork::k_isColorLight;

beNDMWMdlItemInfoWork *beNDMWMdlItemInfoWork::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWMdlItemInfoWork *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWMdlItemInfoWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlItemInfoWork::retrieveVTablePointer()
{
    beNDMWMdlItemInfoWork temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beNDMWMdlItemInfoWork::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWMdlItemInfoWork::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beNDMWItemBase::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beModelCtrlInfoWork::arkRegisterInternal,
        Gap::Bec::beModelCtrlInfoWork::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWMdlItemInfoWork",
        sizeof(beNDMWMdlItemInfoWork),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWMdlItemInfoWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_dbId", "_itemObject", "_kind", "_isNamed", "_dispPlayerRamNo", "_isDispName", "_fontType", "_isColorLight" };
    static igMetaField **enumStorage[] = { &k_dbId, &k_itemObject, &k_kind, &k_isNamed, &k_dispPlayerRamNo, &k_isDispName, &k_fontType, &k_isColorLight };
    static int offsets[] = { 236, 240, 244, 248, 252, 256, 260, 264 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::beNDMWItemBase::getClassTypeLazy();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(-1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

