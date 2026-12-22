namespace Gap {
namespace Core {

void igBoolArrayMetaField::endianSwapMemory(void *mem, int num) const
{
    igBoolMetaField::getMetaField()->endianSwapMemory(mem, getNum() * num);
}

unsigned short igBoolArrayMetaField::computeSize()
{
    return getNum() * sizeof(bool);
}

void igBoolArrayMetaField::setDefault(bool val)
{
    setDefaultMemory(0);
    bool *mem = (bool *)_default;
    for (int i = 0; i < getNum(); i++) {
        mem[i] = val;
    }
}
}
}
