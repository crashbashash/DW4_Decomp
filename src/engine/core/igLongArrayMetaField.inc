namespace Gap {
namespace Core {

void igLongArrayMetaField::endianSwapMemory(void *mem, int num) const
{
    igLongMetaField::getMetaField()->endianSwapMemory(mem, getNum() * num);
}

unsigned short igLongArrayMetaField::computeSize()
{
    return getNum() * sizeof(long long);
}
}
}
