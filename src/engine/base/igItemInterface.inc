namespace Gap {
namespace Opt {

igMetaObject *igItemInterface::_Meta;
igMetaField *igItemInterface::k_itemDataBaseList;
igMetaField *igItemInterface::k_metaList;
igMetaField *igItemInterface::k_itemList;
igMetaField *igItemInterface::k_itemNameList;
igMetaField *igItemInterface::k_currentKnownItem;

igMetaObject *igItemInterface::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igItemInterface::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igItemInterface::retrieveVTablePointer()
{
    igItemInterface temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

/* Deleting destructor; the deletion flag is a signed short. */
namespace Gap {
namespace Opt {

void igItemInterface::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igItemInterface::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Opt::igItemDataBaseList::arkRegister, igMetaObjectList_EnsureRegistered, igMetaObjectListList_EnsureRegistered, igStringRefListList_EnsureRegistered, 0 };

    BaseLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Opt::igInterface::arkRegisterInternal,
        Gap::Opt::igInterface::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igItemInterface",
        sizeof(igItemInterface),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igItemInterface::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { igObjectRefMetaField_Create, igObjectRefMetaField_Create, igObjectRefMetaField_Create, igObjectRefMetaField_Create, igUnsignedIntMetaField_Create };
    static const char *names[] = { "_itemDataBaseList", "_metaList", "_itemList", "_itemNameList", "_currentKnownItem" };
    static igMetaField **enumStorage[] = { &k_itemDataBaseList, &k_metaList, &k_itemList, &k_itemNameList, &k_currentKnownItem };
    static int offsets[] = { 32, 36, 40, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Opt::igItemDataBaseList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)igMetaObjectList_GetOrCreateMetaObject();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)igMetaObjectListList_GetOrCreateMetaObject();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)igStringRefListList_GetOrCreateMetaObject();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    igMetaObject_AddExitCallback((int)FUN_002280a0);
}
}
}

void FUN_002280a0(void) {
    FUN_00229980();
}

