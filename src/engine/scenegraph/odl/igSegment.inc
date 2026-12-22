namespace Gap {
namespace Sg {

igMetaObject *igSegment::_Meta;

igMetaObject *igSegment::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igSegment::retrieveVTablePointer()
{
    igSegment temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igSegment::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igSegment::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "igSegment",
        sizeof(igSegment),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
