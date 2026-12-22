#ifndef DW4_GFX_IGIMAGE_H
#define DW4_GFX_IGIMAGE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/gfx/igClut.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Gfx {
/* A picture: its size, its format, its pixels and, for a paletted one, its colour table. 92 bytes. */
class igImage : public igObject {
public:
    unsigned int _px;                              /* +8 */
    unsigned int _py;                              /* +12 */
    unsigned int _pz;                              /* +16 */
    unsigned int _ps;                              /* +20 */
    unsigned int _order;                           /* +24 */
    unsigned int _bitsRed;                         /* +28 */
    unsigned int _bitsGrn;                         /* +32 */
    unsigned int _bitsBlu;                         /* +36 */
    unsigned int _bitsAlpha;                       /* +40 */
    IG_GFX_TEXTURE_FORMAT _pfmt;                   /* +44 */
    int _imageSize;                                /* +48 */
    unsigned char *_pImage;                        /* +52 */
    char *_pName;                                  /* +56 */
    bool _localImage;                              /* +60 */
    char _pad61[3];
    unsigned int _bitsInt;                         /* +64 */
    igSmartPointer<igClut> _pClut;                 /* +68 */
    unsigned int _bitsIdx;                         /* +72 */
    int _bytesPerRow;                              /* +76 */
    bool _compressed;                              /* +80 */
    char _pad81[3];
    unsigned int _bitsDepth;                       /* +84 */
    igStringRef _pNameString;                      /* +88 */
    IG_ABSTRACT_OBJECT_DEFINE(igImage)
protected:
    static igMetaField *k_px;
    static igMetaField *k_py;
    static igMetaField *k_pz;
    static igMetaField *k_ps;
    static igMetaField *k_order;
    static igMetaField *k_bitsRed;
    static igMetaField *k_bitsGrn;
    static igMetaField *k_bitsBlu;
    static igMetaField *k_bitsAlpha;
    static igMetaField *k_pfmt;
    static igMetaField *k_imageSize;
    static igMetaField *k_pImage;
    static igMetaField *k_pName;
    static igMetaField *k_localImage;
    static igMetaField *k_bitsInt;
    static igMetaField *k_pClut;
    static igMetaField *k_bitsIdx;
    static igMetaField *k_bytesPerRow;
    static igMetaField *k_compressed;
    static igMetaField *k_bitsDepth;
    static igMetaField *k_pNameString;
public:
    inline void setBitsRed(unsigned int bitsRedParam) { _bitsRed = bitsRedParam; }
    inline unsigned int getBitsRed() const { return _bitsRed; }
    inline void setBitsGreen(unsigned int bitsGreenParam) { _bitsGrn = bitsGreenParam; }
    inline unsigned int getBitsGreen() const { return _bitsGrn; }
    inline void setBitsBlue(unsigned int bitsBlueParam) { _bitsBlu = bitsBlueParam; }
    inline unsigned int getBitsBlue() const { return _bitsBlu; }
    inline void setBitsAlpha(unsigned int bitsAlphaParam) { _bitsAlpha = bitsAlphaParam; }
    inline unsigned int getBitsAlpha() const { return _bitsAlpha; }
    inline void setImageSize(int imageSizeParam) { _imageSize = imageSizeParam; }
    inline void setLocalImage(bool localImageParam) { _localImage = localImageParam; }
    inline bool getLocalImage() const { return _localImage; }
    inline void setBitsLuminance(unsigned int bitsLuminanceParam) { _bitsInt = bitsLuminanceParam; }
    inline unsigned int getBitsLuminance() const { return _bitsInt; }
    inline void setBitsIndex(unsigned int bitsIndexParam) { _bitsIdx = bitsIndexParam; }
    inline unsigned int getBitsIndex() const { return _bitsIdx; }
    inline void setBytesPerRow(int bytesPerRowParam) { _bytesPerRow = bytesPerRowParam; }
    inline void setCompressed(bool compressedParam) { _compressed = compressedParam; }
    inline bool getCompressed() const { return _compressed; }
    inline void setBitsDepth(unsigned int bitsDepthParam) { _bitsDepth = bitsDepthParam; }
    inline unsigned int getBitsDepth() const { return _bitsDepth; }
protected:
    void fixBytesPerRowAndReallocate();
public:
    void setName(igStringRef name);
    inline const char *getName() const { return _pNameString.p; }
    inline const igStringRef &getNameRef() const { return _pNameString; }
    virtual void copy(const igImage *src, bool copyImage = true);
    virtual void copySubImage(const igImage *src, int offX, int offY, int width, int height);
    virtual void scale(int x, int y, igImage *src = 0);
    void setClut(igClut *clut);
    bool canConvert(IG_GFX_TEXTURE_FORMAT format, igSmartPointer<igImageConvert> convert) const;
    bool convert(IG_GFX_TEXTURE_FORMAT format, const igImage *src);
    virtual void reduce(igImage *img);
    inline int getSize() const { return _imageSize; }
    inline void *getData() { return _pImage; }
    inline const void *getData() const { return _pImage; }
    virtual void setData(void *data, int size);
    inline int getNumPixels() const { return (int)(_px * _py); }
    inline int getWidth() const { return (int)_px; }
    inline virtual void setWidth(int w) { _px = (unsigned short)w; }
    inline int getHeight() const { return (int)_py; }
    inline virtual void setHeight(int h) { _py = (unsigned short)h; }
    inline int getNumComponents() const { return (int)_pz; }
    virtual void setPixelFormat(IG_GFX_TEXTURE_FORMAT pixelFormat);
    inline IG_GFX_TEXTURE_FORMAT getPixelFormat() const { return (IG_GFX_TEXTURE_FORMAT)(igEnum)_pfmt; }
    inline int getBytesPerRow() const { return _bytesPerRow; }
    virtual void allocateImageMemory();
    inline int getTotalBitsPerPixel() const { return (int)(_bitsRed + _bitsGrn + _bitsBlu + _bitsAlpha + _bitsIdx + _bitsInt + _bitsDepth); }
    inline virtual void setComponentOrder(IG_GFX_IMAGE_ORDER order) { _order = order; }
    inline IG_GFX_IMAGE_ORDER getComponentOrder() const { return (IG_GFX_IMAGE_ORDER)_order; }
    virtual bool load(const char *fileName);
    inline igClut *getClut() { return _pClut; }
    inline const igClut *getClut() const { return _pClut; }
    inline bool isCompressed() const { return _compressed; }
    inline int getImageSize() const { return _imageSize; }
    virtual bool swapComponentOrder();
    inline virtual void setNumComponents(int num) { _pz = (unsigned short)num; }
    virtual void setPixel(int x, int y, const void *src); /* our name */
    virtual void load(void *data, IG_GFX_TEXTURE_FORMAT pixelFormat, IG_GFX_IMAGE_ORDER order, int width, int height);
    void load(void *data, IG_GFX_TEXTURE_FORMAT pixelFormat, int width, int height);
    virtual void reduceAux(igImage *img, int reduceType);
    virtual bool platformLoad(const char *fileName);
    virtual bool platformLoad(igFile *file);
    virtual bool platformSave(igFile *file); /* our name */
    virtual bool platformConvert(IG_GFX_TEXTURE_FORMAT format, const igImage *img);
    inline virtual void correctBytesPerRow(int &bytesPerRow) {}
    virtual bool oldLoad(igFile *file); /* our name */
    virtual bool toggleComponentOrder() = 0; /* our name */
protected:
    bool newLoad(igFile *file); /* our name */
public:
    virtual void releaseDefaults();
    virtual void postRead();
    virtual void postFileRead();
    static void userRegister();
private:
    static void arkRegisterUser();
public:
    bool unScaleAlpha();
    bool scaleAlpha();
    static void unScaleAlpha(unsigned char *dp, int nSample, IG_GFX_TEXTURE_FORMAT fmt);
    static void scaleAlpha(unsigned char *dp, int nSample, IG_GFX_TEXTURE_FORMAT fmt);
    int estimateImageSize(IG_GFX_TEXTURE_FORMAT pfmt, unsigned int w, unsigned int h, int &imageSize, unsigned int &components, int &pitch);
    static void estimateBitDepths(IG_GFX_TEXTURE_FORMAT pfmt, unsigned int &bI, unsigned int &bIdx, unsigned int &bR, unsigned int &bG, unsigned int &bB, unsigned int &bA, unsigned int &bD);
    static IG_GFX_TEXTURE_FORMAT guessPixelFormatFromNumComponents(unsigned int numComponents);
    static IG_GFX_TEXTURE_FORMAT estimateUnpackedFmt2(IG_GFX_TEXTURE_FORMAT packed);
    static bool isPacked(IG_GFX_TEXTURE_FORMAT fmt);
    static bool isUninterpreted(IG_GFX_TEXTURE_FORMAT fmt);
    static bool isIndexed(IG_GFX_TEXTURE_FORMAT fmt);
    static bool isPackedSubByte(IG_GFX_TEXTURE_FORMAT fmt);
    static bool hasAlpha(IG_GFX_TEXTURE_FORMAT fmt);
    static void makeTiledFormat(const igImage *image, void *newdata);
    void setPlatformSpecificOrder();
    void autoSetUnfilledParameters();
private:
    static void makeTiledCompressedFormat(const igImage *image, void *newdata); /* our name */
    inline void freePixels() { if (_pImage != 0 && _localImage) { Gap::Core::igMemory::igFree((Gap::igMemoryRef)_pImage); } } /* our name */
};
}
}

#endif
