namespace Gap {
namespace Core {

void igUnsignedIntArrayMetaField::endianSwapMemory(void *mem, int num) const
{
    igUnsignedIntMetaField::getMetaField()->endianSwapMemory(mem, getNum() * num);
}

unsigned short igUnsignedIntArrayMetaField::computeSize()
{
    return getNum() * sizeof(unsigned int);
}
}
}
