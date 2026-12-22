namespace Gap {
namespace Bec {

igMetaObject *beSvConnectCheck::_Meta;

beSvConnectCheck *beSvConnectCheck::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beSvConnectCheck *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beSvConnectCheck::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beSvConnectCheck::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSvConnectCheck::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beSaveApi::arkRegisterInternal,
        Gap::Bec::beSaveApi::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSvConnectCheck",
        sizeof(beSvConnectCheck),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

