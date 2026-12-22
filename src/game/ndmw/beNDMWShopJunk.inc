namespace Gap {
namespace Bec {

beNDMWShopJunk *beNDMWShopJunk::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopJunk *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

