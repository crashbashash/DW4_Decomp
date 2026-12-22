namespace Gap {
namespace Core {

void igEnumMetaField::setDefault(const int &def)
{
    setDefaultMemory(&def);
}

int igEnumMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed = 0;
    int scanned = sscanf(strVal, "%d%n", (int *)dstMem, &consumed);
    if ((scanned == 0 || scanned == -1) && strVal != 0) {
        int named;
        if (g_resultSuccess == ((igMetaEnum *)getMetaEnum())->getEnumValue(strVal, named)) {
            *(int *)dstMem = named;
            consumed = strlen(strVal);
        }
    }
    return consumed;
}

igStringRef igEnumMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    return ((igMetaEnum *)getMetaEnum())->getEnumName(*(const int *)srcMem);
}

/* For an object made before the object system runs (_instantiateFromPool): the default constructor, run on this same object.
 * `boot` only tells the constructors apart. */
igEnumMetaField::igEnumMetaField(bool boot) : igMetaField(boot)
{
    new (this, 0) igEnumMetaField;
}

igEnumMetaField::igEnumMetaField()
{
}

igEnumMetaField::igEnumMetaField(const igEnumMetaField &other) : igMetaField(other)
{
}

void igEnumMetaField::__bootstrapDestruct()
{
    igMetaField::__bootstrapDestruct();
}

unsigned short igEnumMetaField::computeSize()
{
    return 4;
}

int igEnumMetaField::computeRequiredAlignment()
{
    return 4;
}
}
}
