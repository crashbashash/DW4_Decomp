namespace Gap {
namespace Core {

int igUnsignedIntMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed;

    consumed = 0;
    sscanf(strVal, "%u%n", (unsigned int *)dstMem, &consumed);
    return consumed;
}

igStringRef igUnsignedIntMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    char buffer[1024];

    sprintf(buffer, "%ud", *(const unsigned int *)srcMem);
    return igStringRef(buffer);
}

unsigned short igUnsignedIntMetaField::computeSize() {
    return 4;
}

igUnsignedIntMetaField::igUnsignedIntMetaField(bool boot) : igMetaField(boot)
{
    new (this, 0) igUnsignedIntMetaField;
}

igUnsignedIntMetaField::igUnsignedIntMetaField()
{
}

igUnsignedIntMetaField::igUnsignedIntMetaField(const igUnsignedIntMetaField &other) : igMetaField(other)
{
}

void igUnsignedIntMetaField::__bootstrapDestruct()
{
    igMetaField::__bootstrapDestruct();
}

void igUnsignedIntMetaField::setDefault(unsigned int def)
{
    setDefaultMemory(&def);
}

int igUnsignedIntMetaField::computeRequiredAlignment() {
    return 4;
}
}
}
