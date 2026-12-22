namespace Gap {
namespace Bec {

igMetaObject *beNDMWMcSlotXbox::_Meta;
igMetaField *beNDMWMcSlotXbox::k_mName;

beNDMWMcSlotXbox *beNDMWMcSlotXbox::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMcSlotXbox *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMcSlotXbox::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMcSlotXbox::retrieveVTablePointer()
{
    beNDMWMcSlotXbox temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMcSlotXbox::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMcSlotXbox::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWMcSlot::arkRegisterInternal,
        beNDMWMcSlot::getClassMeta,
        getClassMetaSafe,
        "beNDMWMcSlotXbox",
        sizeof(beNDMWMcSlotXbox),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

namespace Gap {
namespace Bec {

void beNDMWMcSlotXbox::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_mName" };
    static igMetaField **enumStorage[] = { &k_mName };
    static int offsets[] = { 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

