namespace Gap {
namespace Core {

void igIntArrayMetaField::endianSwapMemory(void *mem, int num) const
{
    igIntMetaField::getMetaField()->endianSwapMemory(mem, getNum() * num);
}

unsigned short igIntArrayMetaField::computeSize()
{
    return getNum() * sizeof(int);
}

void igIntArrayMetaField::setDefault(int val)
{
    setDefaultMemory(0);
    int *mem = (int *)_default;
    for (int i = 0; i < getNum(); i++) {
        mem[i] = val;
    }
}
}
}
