#ifndef DW4_GFX_IGPSX2TEXTURERECORD_H
#define DW4_GFX_IGPSX2TEXTURERECORD_H
#include "dw4/gfx/igImage.h"

#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igPsx2HandlePool.h"

namespace Gap {
namespace Gfx {
class igImage;
}
}

struct P2Texture;

/* igPsx2TextureRecord.state: what its GS texture holds. */
enum {
    TEXTURE_FROM_IMAGE = 0,
    TEXTURE_IS_TARGET = 2,        /* a render destination draws into it */
    TEXTURE_COPIED_INTO = 3
};

/* One texture of igPsx2VisualContext (an element of its _pTexList pool, 136 bytes): the format, filters and
 * wrap modes the game gave it, the images it was made from, and the GS textures (`buffers`) that back it once
 * it is resident. Enumerated fields hold the kit's igGfx enums as words, as igPsx2RenderDestination does. */
struct igPsx2TextureRecord {
    int format;                   /* IG_GFX_TEXTURE_FORMAT; 0x10000 and up are the indexed formats */
    int minFilter;                /* IG_GFX_TEXTURE_FILTER */
    int magFilter;                /* IG_GFX_TEXTURE_FILTER */
    int wrapU;                    /* IG_GFX_TEXTURE_WRAP */
    int wrapV;                    /* IG_GFX_TEXTURE_WRAP */
    int source;                   /* IG_GFX_TEXTURE_SOURCE; VIDEO keeps an image the game writes, BUFFER backs a render destination */
    unsigned int mode;            /* createTexture's textureMode, IG_GFX_TEXTURE_MODE */
    int stage;                    /* the stage setTexture last bound it to, -1 for none */
    int width;
    int height;
    int depth;                    /* -1, never set otherwise */
    int unused44;
    igSmartPointer<igImage> sourceImage;  /* the image setTextureSource was given (getTextureImage) */
    igSmartPointer<igImage> image;        /* the level 0 image the GS texture is built from */
    igSmartPointer<igImage> *mipImages;   /* the six mip level images, allocated when mipCount is not 0 */
    unsigned int mipCount;        /* mip levels below level 0, at most 6 */
    int unused64[2];
    P2Texture **buffers;          /* eight textures: level 0, its mip levels, then the CLUT's palette texture */
    P2Texture *buffer;            /* a render destination's depth buffer */
    unsigned char stateChanged;   /* a filter or wrap mode was stored since the texture was last bound */
    unsigned char reload;         /* the image changed, so the GS texture is refilled on the next bind */
    char pad82[2];
    int clampRegion[4];           /* the region arguments p2SetTextureClamp takes, reset to 0, 32, 0, 32 */
    int sharedClut;               /* handle of the shared intensity/alpha colour table of an 8-bit format, -1 for none */
    int clut;                     /* handle of the colour table of the image's own igClut, -1 for none */
    int bufferIndex;              /* the `buffers` word that receives the palette texture */
    int pixelFormat;              /* the kind of texel setTextureComponentSize made of the bit counts; nothing reads it */
    int redBits;
    int greenBits;
    int blueBits;
    int alphaBits;
    int state;                    /* TEXTURE_*; nothing reads it */

    void reset();
    void releaseImages();
};

typedef igPsx2HandlePool<igPsx2TextureRecord> igPsx2TexturePool;

#endif
