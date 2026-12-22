namespace Gap {
namespace Core {

igMetaObject *igPsx2LongTimer::_Meta;

igMetaObject *igPsx2LongTimer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2LongTimer::retrieveVTablePointer()
{
    igPsx2LongTimer temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2LongTimer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2LongTimer::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igLongTimer::arkRegisterInternal,
        igLongTimer::getClassMeta,
        getClassMetaSafe,
        "igPsx2LongTimer",
        sizeof(igPsx2LongTimer),
        retrieveVTablePointer,
        0,
        igPsx2LongTimer::arkRegisterUser,
        0
    );
}

void igPsx2LongTimer::arkRegisterUser() {
    userRegister();
}
}
}

