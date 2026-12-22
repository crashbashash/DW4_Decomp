namespace Gap {
namespace Bec {

igMetaObject *beMovieInfo::_Meta;

igMetaObject *beMovieInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMovieInfo::retrieveVTablePointer()
{
    beMovieInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMovieInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMovieInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beMovieInfo",
        sizeof(beMovieInfo),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

