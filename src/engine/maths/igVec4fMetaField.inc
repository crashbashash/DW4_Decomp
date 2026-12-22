namespace Gap {
namespace Math {

void igVec4fMetaField::endianSwapMemory(void *rawMem, int num) const
{
    int numElts = getSize() / sizeof(float);
    igFloatMetaField::getMetaField()->endianSwapMemory(rawMem, num * numElts);
}

/* Reads the value from text; returns how many characters it took, or 0 when they are not 4 numbers. */
int igVec4fMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    return igConvertStringToArray(strVal, dstMem, sizeof(igVec4f) / sizeof(float), sizeof(float), true);
}

igStringRef igVec4fMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    char buffer[1024];
    const float *value = (const float *)srcMem;

    sprintf(buffer, "%f,%f,%f,%f", value[0], value[1], value[2], value[3]);
    return igStringRef(buffer);
}

unsigned short igVec4fMetaField::computeSize()
{
    return sizeof(igVec4f);
}

void igVec4fMetaField::setDefault(const igVec4f &def)
{
    setDefaultMemory(&def);
}

int igVec4fMetaField::computeRequiredAlignment()
{
    return 0x10;
}
}
}
