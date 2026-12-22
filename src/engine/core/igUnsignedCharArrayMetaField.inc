namespace Gap {
namespace Core {

void igUnsignedCharArrayMetaField::endianSwapMemory(void *mem, int num) const
{
    igUnsignedCharMetaField::getMetaField()->endianSwapMemory(mem, getNum() * num);
}

unsigned short igUnsignedCharArrayMetaField::computeSize()
{
    return getNum() * sizeof(unsigned char);
}
}
}
