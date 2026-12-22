namespace Gap {
namespace Audio {

igMetaObject *igPsx2AudioSourceList::_Meta;

igPsx2AudioSourceList *igPsx2AudioSourceList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igPsx2AudioSourceList *)_Meta->createInstance(pool);
}

igMetaObject *igPsx2AudioSourceList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2AudioSourceList::retrieveVTablePointer()
{
    igPsx2AudioSourceList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2AudioSourceList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2AudioSourceList::arkRegisterInternal()
{
    AudioLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igPsx2AudioSourceList",
        sizeof(igPsx2AudioSourceList),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
