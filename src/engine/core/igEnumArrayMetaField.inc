namespace Gap {
namespace Core {

void igEnumArrayMetaField::endianSwapMemory(void *mem, int num) const
{
    igEnumMetaField::getMetaField()->endianSwapMemory(mem, getNum() * num);
}

unsigned short igEnumArrayMetaField::computeSize()
{
    return getNum() * sizeof(int);
}

void igEnumArrayMetaField::setDefault(int val)
{
    int *mem;
    int i;

    setDefaultMemory(0);
    mem = (int *)_default;
    for (i = 0; i < getNum(); i++) {
        mem[i] = val;
    }
}
}
}
