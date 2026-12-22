namespace Gap {
namespace Core {

int igBoolMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed = 0;
    int number = 0;
    sscanf(strVal, "%d%n", &number, &consumed);
    if (consumed > 0) {
        *(bool *)dstMem = number != 0;
        return consumed;
    }
    if (strncasecmp("true", strVal, 4) == 0) {
        *(bool *)dstMem = true;
        return 4;
    }
    if (strncasecmp("false", strVal, 5) == 0) {
        *(bool *)dstMem = false;
        return 5;
    }
    return 0;
}

igStringRef igBoolMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    char buffer[1024];

    sprintf(buffer, "%s", *(const bool *)srcMem ? "true" : "false");
    return igStringRef(buffer);
}

/* For an object made before the object system runs (_instantiateFromPool): the default constructor, run on this same object.
 * `boot` only tells the constructors apart. */
igBoolMetaField::igBoolMetaField(bool boot) : igMetaField(boot)
{
    new (this, 0) igBoolMetaField;
}

igBoolMetaField::igBoolMetaField()
{
}

igBoolMetaField::igBoolMetaField(const igBoolMetaField &other) : igMetaField(other)
{
}

void igBoolMetaField::__bootstrapDestruct()
{
    igMetaField::__bootstrapDestruct();
}

unsigned short igBoolMetaField::computeSize() {
    return 1;
}

void igBoolMetaField::setDefault(bool def)
{
    setDefaultMemory(&def);
}

int igBoolMetaField::computeRequiredAlignment() {
    return 1;
}
}
}
