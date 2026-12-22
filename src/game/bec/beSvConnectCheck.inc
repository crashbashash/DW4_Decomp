namespace Gap {
namespace Bec {

igMetaObject *beSvConnectCheck::_Meta;

beSvConnectCheck *beSvConnectCheck::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSvConnectCheck *)_Meta->createInstance(pool);
}

igMetaObject *beSvConnectCheck::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSvConnectCheck::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvConnectCheck::retrieveVTablePointer()
{
    beSvConnectCheck temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beSvConnectCheck::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvConnectCheck::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSaveApi::arkRegisterInternal,
        beSaveApi::getClassMeta,
        getClassMetaSafe,
        "beSvConnectCheck",
        sizeof(beSvConnectCheck),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

