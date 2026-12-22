namespace Gap {
namespace Core {

void igDoubleArrayMetaField::endianSwapMemory(void *mem, int num) const
{
    igDoubleMetaField::getMetaField()->endianSwapMemory(mem, getNum() * num);
}

unsigned short igDoubleArrayMetaField::computeSize()
{
    return getNum() * sizeof(double);
}
}
}
