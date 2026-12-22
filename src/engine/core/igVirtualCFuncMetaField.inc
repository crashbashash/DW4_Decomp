namespace Gap {
namespace Core {

int igVirtualCFuncMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed;

    consumed = 0;
    sscanf(strVal, "0x%08x%n", (int *)dstMem, &consumed);
    return consumed;
}

igStringRef igVirtualCFuncMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    char buffer[1024];

    sprintf(buffer, "0x%08x", *(const int *)srcMem);
    return igStringRef(buffer);
}

unsigned short igVirtualCFuncMetaField::computeSize()
{
    return 4;
}

void igVirtualCFuncMetaField::resetByValue(igObject *src)
{
    if (src != 0) {
        int offset = *(int *)_default;
        char *vtable = *(char **)((char *)src + ArkCore->getVTableOffset());
        setFromMemory(src, vtable + offset);
    }
}

void igVirtualCFuncMetaField::resetByReference(igObject *src)
{
    if (src != 0) {
        int offset = *(int *)_default;
        char *vtable = *(char **)((char *)src + ArkCore->getVTableOffset());
        setFromMemory(src, vtable + offset);
    }
}

int igVirtualCFuncMetaField::computeRequiredAlignment()
{
    return 4;
}
}
}
