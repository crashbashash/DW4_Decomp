namespace Gap {
namespace Core {

int igUnsignedCharMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed = 0;
    int parsed = 0;
    sscanf(strVal, "%u%n", &parsed, &consumed);
    *(char *)dstMem = parsed;
    return consumed;
}

igStringRef igUnsignedCharMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    char buffer[1024];

    sprintf(buffer, "%u", *(const unsigned char *)srcMem);
    return igStringRef(buffer);
}

unsigned short igUnsignedCharMetaField::computeSize() {
    return sizeof(unsigned char);
}

void igUnsignedCharMetaField::setDefault(unsigned char def)
{
    setDefaultMemory(&def);
}

int igUnsignedCharMetaField::computeRequiredAlignment() {
    return sizeof(unsigned char);
}
}
}
