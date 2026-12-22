namespace Gap {
namespace Core {

int igCharMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed;
    int parsed;

    consumed = 0;
    parsed = 0;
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
