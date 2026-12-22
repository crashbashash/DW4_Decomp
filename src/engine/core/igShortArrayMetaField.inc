namespace Gap {
namespace Core {

void igShortArrayMetaField::endianSwapMemory(void *mem, int num) const
{
    igShortMetaField::getMetaField()->endianSwapMemory(mem, getNum() * num);
}

unsigned short igShortArrayMetaField::computeSize()
{
    return getNum() * sizeof(short);
}
}
}
