namespace Gap {
namespace Core {

int igCharMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed = 0;
    int parsed = 0;
    sscanf(strVal, "%d%n", &parsed, &consumed);
    *(char *)dstMem = parsed;
    return consumed;
}

igStringRef igCharMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    char buffer[1024];

    sprintf(buffer, "%d", *(const char *)srcMem);
    return igStringRef(buffer);
}

/* For an object made before the object system runs (_instantiateFromPool): the default constructor, run on this same object.
 * `boot` only tells the constructors apart. */
igCharMetaField::igCharMetaField(bool boot) : igMetaField(boot)
{
    new (this, 0) igCharMetaField;
}

igCharMetaField::igCharMetaField()
{
}

igCharMetaField::igCharMetaField(const igCharMetaField &other) : igMetaField(other)
{
}

void igCharMetaField::__bootstrapDestruct()
{
    igMetaField::__bootstrapDestruct();
}

unsigned short igCharMetaField::computeSize() {
    return 1;
}

void igCharMetaField::setDefault(char def)
{
    setDefaultMemory(&def);
}

int igCharMetaField::computeRequiredAlignment() {
    return 1;
}
}
}
