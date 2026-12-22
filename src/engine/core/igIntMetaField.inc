namespace Gap {
namespace Core {

int igIntMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed = 0;
    sscanf(strVal, "%d%n", (int *)dstMem, &consumed);
    return consumed;
}

igStringRef igIntMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    char buffer[1024];

    sprintf(buffer, "%d", *(const int *)srcMem);
    return igStringRef(buffer);
}

unsigned short igIntMetaField::computeSize()
{
    return 4;
}

/* For an object made before the object system runs (_instantiateFromPool): the default constructor, run on this same object.
 * `boot` only tells the constructors apart. */
igIntMetaField::igIntMetaField(bool boot) : igMetaField(boot)
{
    new (this, 0) igIntMetaField;
}

igIntMetaField::igIntMetaField()
{
}

igIntMetaField::igIntMetaField(const igIntMetaField &other) : igMetaField(other)
{
}

void igIntMetaField::__bootstrapDestruct()
{
    igMetaField::__bootstrapDestruct();
}

void igIntMetaField::setDefault(int def)
{
    setDefaultMemory(&def);
}

int igIntMetaField::computeRequiredAlignment()
{
    return 4;
}
}
}
