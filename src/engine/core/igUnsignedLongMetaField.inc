namespace Gap {
namespace Core {

int igUnsignedLongMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed = 0;
    sscanf(strVal, "%ld%n", (unsigned long long *)dstMem, &consumed);
    return consumed;
}

igStringRef igUnsignedLongMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    char buffer[1024];

    /* A bug of the original: the number is printed as signed */
    sprintf(buffer, "%ld", *(const unsigned long long *)srcMem);
    return igStringRef(buffer);
}

unsigned short igUnsignedLongMetaField::computeSize() {
    return sizeof(unsigned long long);
}

/* For an object made before the object system runs (_instantiateFromPool): the default constructor, run on this same object.
 * `boot` only tells the constructors apart. */
igUnsignedLongMetaField::igUnsignedLongMetaField(bool boot) : igMetaField(boot)
{
    new (this, 0) igUnsignedLongMetaField;
}

igUnsignedLongMetaField::igUnsignedLongMetaField()
{
}

igUnsignedLongMetaField::igUnsignedLongMetaField(const igUnsignedLongMetaField &other) : igMetaField(other)
{
}

void igUnsignedLongMetaField::__bootstrapDestruct()
{
    igMetaField::__bootstrapDestruct();
}

void igUnsignedLongMetaField::setDefault(unsigned long long def)
{
    setDefaultMemory(&def);
}

int igUnsignedLongMetaField::computeRequiredAlignment() {
    return sizeof(unsigned long long);
}
}
}
