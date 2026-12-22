namespace Gap {
namespace Core {

int igShortMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed = 0;
    sscanf(strVal, "%hd%n", (short *)dstMem, &consumed);
    return consumed;
}

igStringRef igShortMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    char buffer[1024];

    sprintf(buffer, "%hd", *(const short *)srcMem);
    return igStringRef(buffer);
}

/* For an object made before the object system runs (_instantiateFromPool): the default constructor, run on this same object.
 * `boot` only tells the constructors apart. */
igShortMetaField::igShortMetaField(bool boot) : igMetaField(boot)
{
    new (this, 0) igShortMetaField;
}

igShortMetaField::igShortMetaField()
{
}

igShortMetaField::igShortMetaField(const igShortMetaField &other) : igMetaField(other)
{
}

void igShortMetaField::__bootstrapDestruct()
{
    igMetaField::__bootstrapDestruct();
}

unsigned short igShortMetaField::computeSize() {
    return sizeof(short);
}

void igShortMetaField::setDefault(short def)
{
    setDefaultMemory(&def);
}

int igShortMetaField::computeRequiredAlignment() {
    return sizeof(short);
}
}
}
