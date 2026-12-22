namespace Gap {
namespace Bec {

beNDMWShopJunk *beNDMWShopJunk::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShopJunk *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWShopJunk::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopJunk::retrieveVTablePointer()
{
    beNDMWShopJunk temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

