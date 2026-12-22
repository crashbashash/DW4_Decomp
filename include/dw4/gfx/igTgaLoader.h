#ifndef DW4_GFX_IGTGALOADER_H
#define DW4_GFX_IGTGALOADER_H

#include "dw4/gfx/igImageLoader.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Gfx {
/* Reads Targa files. 48 bytes. */
class igTgaLoader : public igImageLoader {
public:
    igSmartPointer<igFile> _file;                  /* +8 */
    unsigned char *_palette;                       /* +12 */
    unsigned char *_tempMap;                       /* +16 */
    unsigned char *_tempRow;                       /* +20 */
    int _bCount;                                   /* +24 */
    int _bType;                                    /* +28 */
    int _psize;                                    /* +32 */
    int _nextChar;                                 /* +36 */
    int _limitChar;                                /* +40 */
    int _sbpr;                                     /* +44 */
    IG_OBJECT_DEFINE(igTgaLoader)
protected:
    static igMetaField *k_file;
    static igMetaField *k_palette;
    static igMetaField *k_tempMap;
    static igMetaField *k_tempRow;
    static igMetaField *k_bCount;
    static igMetaField *k_bType;
    static igMetaField *k_psize;
    static igMetaField *k_nextChar;
    static igMetaField *k_limitChar;
    static igMetaField *k_sbpr;
public:
    virtual void releaseDefaults();
    virtual bool load(igStringObj *fileName, igImage *image);
protected:
    bool cleanup(bool retVal);
public:
    void cGetPixel(unsigned char *pixel);
    IG_GFX_TEXTURE_FORMAT estimateImageFormat(int ftype, int w, IG_GFX_TEXTURE_FORMAT &igFmt, int &srcBpr, IG_GFX_IMAGE_ORDER &order, bool &isCompressed);
    bool fillBuffer();
    bool isBufEmpty();
    unsigned char getNextChar();
};
}
}

#endif
