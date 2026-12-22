namespace Gap {
namespace Gfx {

unsigned int igPrimLengthArray1_1::configure(unsigned int num, int dataSize, igVisualContext *context)
{
    unsigned int size;

    _dataSize = dataSize;
    _numStrips = num;
    size = _numStrips * 4;
    if (size != 0) {
        _lengthData = (unsigned char *)realloc(_lengthData, size);
    } else {
        if (_lengthData != 0) {
            free(_lengthData);
        }
        _lengthData = 0;
    }
    return size;
}

/* Stores the length `length` of primitive strip `stripIndex` in the per-strip length table
 * (_lengthData is an int array, _numStrips entries). */

void igPrimLengthArray1_1::setPrimLength(unsigned int stripNumber, unsigned int value)
{
    ((unsigned int *)_lengthData)[stripNumber] = value;
}

/* Returns the length of primitive strip `stripIndex` from the per-strip length table (_lengthData
 * is an int array, _numStrips entries); the getter paired with the setter in vfunc_26. */

unsigned int igPrimLengthArray1_1::getPrimLength(unsigned int stripNumber) const
{
    return ((unsigned int *)_lengthData)[stripNumber];
}

unsigned int *igPrimLengthArray1_1::getEditablePrimLength(unsigned int editFlags, unsigned int startLength, unsigned int num)
{
    return (unsigned int *)_lengthData + startLength;
}

void igPrimLengthArray1_1::commitPrimLengthEdits(unsigned int *lengths, unsigned int commitFlags, unsigned int startLength, unsigned int num)
{

}
}
}

void *pngAllocate(png_structp png, png_size_t size) {
    return g_pngMemoryOwner->malloc(size);
}

void pngFree(png_structp png, void *storage) {
    g_pngMemoryOwner->free(storage);
}

void pngRead(png_structp png, png_bytep data, png_size_t length) {
    ((Gap::Core::igFile *)png_get_io_ptr(png))->fread(data, 1, length);
}

void pngError(png_structp png, png_const_charp message) {

}

void pngWarning(png_structp png, png_const_charp message) {

}

