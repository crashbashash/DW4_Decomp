namespace Gap {
namespace Bec {

igMetaObject *beCriAcxData::_Meta;

igMetaObject *beCriAcxData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCriAcxData::retrieveVTablePointer()
{
    beCriAcxData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beCriAcxData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCriAcxData::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBinDataObject::arkRegisterInternal,
        beBinDataObject::getClassMeta,
        getClassMetaSafe,
        "beCriAcxData",
        sizeof(beCriAcxData),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

