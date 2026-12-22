namespace Gap {
namespace Math {

void igVec2fMetaField::endianSwapMemory(void *rawMem, int num) const
{
    int numElts = getSize() / sizeof(float);
    igFloatMetaField::getMetaField()->endianSwapMemory(rawMem, num * numElts);
}

/* Reads the value from text; returns how many characters it took, or 0 when they are not 2 numbers. */
int igVec2fMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    return igConvertStringToArray(strVal, dstMem, sizeof(igVec2f) / sizeof(float), sizeof(float), true);
}

igStringRef igVec2fMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    char buffer[1024];
    const float *value = (const float *)srcMem;

    sprintf(buffer, "%f,%f", value[0], value[1]);
    return igStringRef(buffer);
}

unsigned short igVec2fMetaField::computeSize()
{
    return sizeof(igVec2f);
}

void igVec2fMetaField::setDefault(const igVec2f &def)
{
    setDefaultMemory(&def);
}

/* Override of the igMetaField slot at vtable +0x6c (slot 27): returns 16, one quadword rather than
 * the 8-byte element size. The receiver is not read. */
int igVec2fMetaField::computeRequiredAlignment()
{
    return 0x10;
}
}
}
