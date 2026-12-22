namespace Gap {
namespace Core {

int igUnsignedIntMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed = 0;
    sscanf(strVal, "%u%n", (unsigned int *)dstMem, &consumed);
    return consumed;
}

igStringRef igUnsignedIntMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    char buffer[1024];

    /* A bug of the original: the format is %u, so a d stands after the number */
    sprintf(buffer, "%ud", *(const unsigned int *)srcMem);
    return igStringRef(buffer);
}

unsigned short igUnsignedIntMetaField::computeSize() {
    return sizeof(unsigned int);
}

/* For an object made before the object system runs (_instantiateFromPool): the default constructor, run on this same object.
 * `boot` only tells the constructors apart. */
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
    return sizeof(unsigned int);
}
}
}
