namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemImportant::_Meta;

beNDMWItemImportant *beNDMWItemImportant::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWItemImportant *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWItemImportant::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWItemImportant::retrieveVTablePointer()
{
    beNDMWItemImportant temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWItemImportant::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWItemImportant::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWItemBase::arkRegisterInternal,
        beNDMWItemBase::getClassMeta,
        getClassMetaSafe,
        "beNDMWItemImportant",
        sizeof(beNDMWItemImportant),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

