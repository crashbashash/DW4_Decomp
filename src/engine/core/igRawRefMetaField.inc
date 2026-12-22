namespace Gap {
namespace Core {

unsigned short igRawRefMetaField::computeSize()
{
    return 4;
}

/* Prints `<indent><field> = 0x<value>`: a raw reference is a pointer, shown as its address. */
void igRawRefMetaField::print(const igObject *src, unsigned int deep, const char *indent)
{
    IG_PRINTF(("%s%s = 0x%x\n", indent, getFieldName(), (int)*(void **)((char *)src + _offset)));
}

int igRawRefMetaField::addToDirectory(igObject *obj, igDirectory *dir)
{
    if (_persistent == 1) {
        return dir->addRawRef(get(obj), 0, igDirEntry::kLocal);
    }
    return -1;
}

/* For an object made before the object system runs (_instantiateFromPool): the default constructor, run on this same object.
 * `boot` only tells the constructors apart. */
igRawRefMetaField::igRawRefMetaField(bool boot) : igRefMetaField(boot)
{
    new (this, 0) igRawRefMetaField;
}

igRawRefMetaField::igRawRefMetaField()
{
}

igRawRefMetaField::igRawRefMetaField(const igRawRefMetaField &other) : igRefMetaField(other)
{
}

void igRawRefMetaField::__bootstrapDestruct()
{
    igRefMetaField::__bootstrapDestruct();
}
}
}
