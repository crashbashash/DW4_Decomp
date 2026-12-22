namespace Gap {
namespace Core {

void igUnsignedShortArrayMetaField::endianSwapMemory(void *mem, int num) const
{
    igUnsignedShortMetaField::getMetaField()->endianSwapMemory(mem, getNum() * num);
}

unsigned short igUnsignedShortArrayMetaField::computeSize()
{
    return getNum() * sizeof(unsigned short);
}
}
}
