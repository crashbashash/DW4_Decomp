namespace Gap {
namespace Core {

void igUnsignedLongArrayMetaField::endianSwapMemory(void *mem, int num) const
{
    igUnsignedLongMetaField::getMetaField()->endianSwapMemory(mem, getNum() * num);
}

unsigned short igUnsignedLongArrayMetaField::computeSize()
{
    return getNum() * sizeof(unsigned long long);
}
}
}
