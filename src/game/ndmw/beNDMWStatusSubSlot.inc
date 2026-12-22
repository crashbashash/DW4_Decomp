namespace Gap {
namespace Bec {

beNDMWStatusSubSlot *beNDMWStatusSubSlot::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWStatusSubSlot *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWStatusSubSlot::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusSubSlot::retrieveVTablePointer()
{
    beNDMWStatusSubSlot temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

