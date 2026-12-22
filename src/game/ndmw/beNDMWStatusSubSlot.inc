namespace Gap {
namespace Bec {

beNDMWStatusSubSlot *beNDMWStatusSubSlot::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusSubSlot *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

