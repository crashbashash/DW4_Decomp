namespace Gap {
namespace Core {

void igCharArrayMetaField::endianSwapMemory(void *mem, int num) const
{
    igCharMetaField::getMetaField()->endianSwapMemory(mem, getNum() * num);
}

unsigned short igCharArrayMetaField::computeSize()
{
    return getNum() * sizeof(char);
}

void igCharArrayMetaField::setDefault(unsigned int index, char val)
{
    setDefaultMemory(0);
    *(char *)(_default + index) = val;
}
}
}
