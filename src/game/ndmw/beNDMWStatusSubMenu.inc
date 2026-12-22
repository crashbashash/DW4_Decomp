namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusSubMenu::_Meta;
igMetaField *beNDMWStatusSubMenu::k_selectDevice;
igMetaField *beNDMWStatusSubMenu::k_deviceFolderList;
igMetaField *beNDMWStatusSubMenu::k_receipt;
igMetaField *beNDMWStatusSubMenu::k_playerNoList;
igMetaField *beNDMWStatusSubMenu::k_playerDeviceCnt;

beNDMWStatusSubMenu *beNDMWStatusSubMenu::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWStatusSubMenu *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWStatusSubMenu::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusSubMenu::retrieveVTablePointer()
{
    beNDMWStatusSubMenu temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beNDMWStatusSubMenu::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStatusSubMenu::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beNDMWWindowCtrl::arkRegister, Gap::Core::igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWWindowCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWStatusSubMenu",
        sizeof(beNDMWStatusSubMenu),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWStatusSubMenu::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_selectDevice", "_deviceFolderList", "_receipt", "_playerNoList", "_playerDeviceCnt" };
    static igMetaField **enumStorage[] = { &k_selectDevice, &k_deviceFolderList, &k_receipt, &k_playerNoList, &k_playerDeviceCnt };
    static int offsets[] = { 84, 88, 92, 96, 100 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::beNDMWWindowCtrl::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

