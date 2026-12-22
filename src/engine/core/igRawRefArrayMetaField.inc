namespace Gap {
namespace Core {

void igRawRefArrayMetaField::endianSwapMemory(void *mem, int num) const
{
    igRawRefMetaField::getMetaField()->endianSwapMemory(mem, getNum() * num);
}

int igRawRefArrayMetaField::readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const
{
    void **field = (void **)fieldMem;
    const char *src = (const char *)srcMem;
    const char *start = src;
    int i;

    for (i = 0; i < getNum(); i++) {
        src += igRawRefMetaField::readRawFieldMemory(field, src, dir, endianSwap);
        field++;
    }
    return src - start;
}

int igRawRefArrayMetaField::writeRawFieldMemory(const void *fieldMem, void *dstMem, igDirectory *dir, bool endianSwap) const
{
    void *const *field = (void *const *)fieldMem;
    char *dst = (char *)dstMem;
    char *start = dst;
    int i;

    for (i = 0; i < getNum(); i++) {
        dst += igRawRefMetaField::writeRawFieldMemory(field, dst, dir, endianSwap);
        field++;
    }
    return ((dst - start) + 3) & ~3;
}

unsigned short igRawRefArrayMetaField::computeSize()
{
    return getNum() * sizeof(void *);
}
}
}
