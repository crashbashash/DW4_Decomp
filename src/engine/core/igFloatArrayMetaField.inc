namespace Gap {
namespace Core {

unsigned short igFloatArrayMetaField::computeSize()
{
    return getNum() * sizeof(float);
}

void igFloatArrayMetaField::endianSwapMemory(void *mem, int num) const
{
    igFloatMetaField::getMetaField()->endianSwapMemory(mem, getNum() * num);
}
}
}
