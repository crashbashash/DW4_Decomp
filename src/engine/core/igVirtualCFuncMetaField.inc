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

/* Sets the field to its default for a class that asks for a reference to the default instead of a copy. An address has
 * nothing below it that could be shared or copied, so this does the same as resetByValue: it takes the function's address
 * from the object's own table, at the offset that is the field's default value. */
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
