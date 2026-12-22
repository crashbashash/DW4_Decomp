namespace Gap {
namespace Core {

int igVirtualCFuncMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed = 0;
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
    return sizeof(void *);
}

/* A field of this kind keeps the address of one of the object's virtual functions, so that a call need not look it up.
 * The default value is the function's offset in the class's table of virtual functions; setting the field to its default
 * copies the entry at that offset from the object's own table. */
void igVirtualCFuncMetaField::resetByValue(igObject *src)
{
    if (src != 0) {
        int offset = *(int *)_default;
        char *vtable = *(char **)((char *)src + ArkCore->getVTableOffset());
        setFromMemory(src, vtable + offset);
    }
}

/* The same: an address has no copy to make. */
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
