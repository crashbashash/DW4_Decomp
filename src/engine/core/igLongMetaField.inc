namespace Gap {
namespace Core {

int igLongMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed;

    consumed = 0;
    sscanf(strVal, "%ld%n", (long long *)dstMem, &consumed);
    return consumed;
}

igStringRef igLongMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    char buffer[1024];

    sprintf(buffer, "%ld", *(const long long *)srcMem);
    return igStringRef(buffer);
}

unsigned short igLongMetaField::computeSize() {
    return 8;
}

void igLongMetaField::setDefault(long long def)
{
    setDefaultMemory(&def);
}

int igLongMetaField::computeRequiredAlignment() {
    return 8;
}
}
}
