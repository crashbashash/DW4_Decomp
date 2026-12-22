/* the shortest frame since the last frame-rate report */
float g_minFrameTime = 1000000.0f;

/* The kinds of TGA image the loader reads, by the header's image type and bit depth. */
enum {
    TGA_NONE,
    TGA_MAPPED_8, TGA_MAPPED_16,
    TGA_COLOUR_16, TGA_COLOUR_24, TGA_COLOUR_32,
    TGA_GREY_8,
    TGA_RLE_MAPPED_8, TGA_RLE_MAPPED_16,
    TGA_RLE_COLOUR_16, TGA_RLE_COLOUR_24, TGA_RLE_COLOUR_32,
    TGA_RLE_GREY_8
};
enum {
    TGA_HAS_PALETTE = 1,
    TGA_IS_RLE = 2,
    TGA_IS_GREY = 4
};

/* The kind of a TGA image (igTgaLoader::load's `kind`) by the header's image type, 1 colour-mapped, 2 true-colour and 3 grey,
 * 8 more when run-length encoded, and by the bytes a pixel, 1 to 4; 0 is not read. */
unsigned char g_tgaImageKinds[12][4] = {
    { TGA_NONE, TGA_NONE, TGA_NONE, TGA_NONE },
    { TGA_MAPPED_8, TGA_MAPPED_16, TGA_NONE, TGA_NONE },
    { TGA_NONE, TGA_COLOUR_16, TGA_COLOUR_24, TGA_COLOUR_32 },
    { TGA_GREY_8, TGA_NONE, TGA_NONE, TGA_NONE },
    { TGA_NONE, TGA_NONE, TGA_NONE, TGA_NONE },
    { TGA_NONE, TGA_NONE, TGA_NONE, TGA_NONE },
    { TGA_NONE, TGA_NONE, TGA_NONE, TGA_NONE },
    { TGA_NONE, TGA_NONE, TGA_NONE, TGA_NONE },
    { TGA_NONE, TGA_NONE, TGA_NONE, TGA_NONE },
    { TGA_RLE_MAPPED_8, TGA_RLE_MAPPED_16, TGA_NONE, TGA_NONE },
    { TGA_NONE, TGA_RLE_COLOUR_16, TGA_RLE_COLOUR_24, TGA_RLE_COLOUR_32 },
    { TGA_RLE_GREY_8, TGA_NONE, TGA_NONE, TGA_NONE },
};
/* By kind: 1 has a colour map, 2 is run-length encoded, 4 is grey. */
unsigned char g_tgaKindFlags[13] = {
    0,
    TGA_HAS_PALETTE, TGA_HAS_PALETTE,
    0, 0, 0,
    TGA_IS_GREY,
    TGA_HAS_PALETTE | TGA_IS_RLE, TGA_HAS_PALETTE | TGA_IS_RLE,
    TGA_IS_RLE, TGA_IS_RLE, TGA_IS_RLE,
    TGA_IS_GREY | TGA_IS_RLE,
};
/* a five-bit channel as eight bits: i * 255 / 31 */
unsigned char g_tgaExpand5To8[32] = {
    0, 8, 16, 24, 32, 41, 49, 57,
    65, 74, 82, 90, 98, 106, 115, 123,
    131, 139, 148, 156, 164, 172, 180, 189,
    197, 205, 213, 222, 230, 238, 246, 255,
};
/* The p2 format of each palette record layout, then the one storage layout all of them upload with. */
int g_p2PaletteFormats[4] = {
    0, 1, 2,        /* 16 colours, 256, and one p2CreateImage refuses */
    P2_PSM_CT32,
};
int g_p2DisplayListModes[2] = {
    1, 2,           /* the list keeps a copy of its vertices, or refers to the arrays */
};
int g_p2AlphaTests[8] = {
    P2_ATST_NEVER, P2_ATST_LESS, P2_ATST_EQUAL, P2_ATST_LEQUAL, P2_ATST_GREATER, P2_ATST_NOTEQUAL, P2_ATST_GEQUAL, P2_ATST_ALWAYS,
};
/* off, on for vertices with a colour, always on */
int g_p2ColorScalerStates[3] = {
    0, 1, 2,
};
int g_p2ShadingModes[2] = {
    1, 2,           /* flat, smooth */
};
int g_p2CullFaceCapabilities[2] = {
    P2_CAP_CULL_BACK, P2_CAP_CULL_FRONT,
};
/* By IG_GFX_DEPTH_TEST_FUNCTION. The GS keeps a nearer point's z larger, so LESS becomes GREATER and LEQUAL
 * GEQUAL; GREATER and GEQUAL are not turned. EQUAL and NOTEQUAL, which the GS lacks, never and always pass. */
int g_p2DepthFunctions[8] = {
    P2_ZTST_NEVER, P2_ZTST_GREATER, P2_ZTST_NEVER, P2_ZTST_GEQUAL, P2_ZTST_GREATER, P2_ZTST_ALWAYS, P2_ZTST_GEQUAL, P2_ZTST_ALWAYS,
};
int g_p2FogModes[3] = {
    0, 1, 2,
};
/* For one source blend function each, the GS's (A - B) * C + D that blends it with each destination function; the GS has no
 * equation for most pairs, and none for a colour as the source's factor. */
#define NO_BLEND_EQUATION { BLEND_ZERO, BLEND_ZERO, BLEND_FIX, BLEND_ZERO, NO_EQUATION }
static Psx2BlendEquation blendZero[12] = {
    { BLEND_ZERO, BLEND_ZERO, BLEND_FIX, BLEND_ZERO, 0 },              /* ZERO */
    { BLEND_ZERO, BLEND_ZERO, BLEND_FIX, BLEND_CD, 0 },                /* ONE */
    NO_BLEND_EQUATION,                                                 /* SOURCE_COLOR */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_SOURCE_COLOR */
    { BLEND_CD, BLEND_ZERO, BLEND_AS, BLEND_ZERO, 0 },                 /* SOURCE_ALPHA */
    { BLEND_ZERO, BLEND_CD, BLEND_AS, BLEND_CD, 0 },                   /* ONE_MINUS_SOURCE_ALPHA */
    NO_BLEND_EQUATION,                                                 /* DESTINATION_COLOR */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_DESTINATION_COLOR */
    { BLEND_CD, BLEND_ZERO, BLEND_AD, BLEND_ZERO, 0 },                 /* DESTINATION_ALPHA */
    { BLEND_ZERO, BLEND_CD, BLEND_AD, BLEND_CD, 0 },                   /* ONE_MINUS_DESTINATION_ALPHA */
    NO_BLEND_EQUATION,                                                 /* SOURCE_ALPHA_SATURATE */
    { BLEND_CD, BLEND_ZERO, BLEND_FIX, BLEND_ZERO, FIX_IS_CONSTANT },  /* the constant */
};
static Psx2BlendEquation blendOne[12] = {
    { BLEND_ZERO, BLEND_ZERO, BLEND_FIX, BLEND_CS, 0 },                /* ZERO */
    { BLEND_CS, BLEND_ZERO, BLEND_FIX, BLEND_CD, 128 },                /* ONE */
    NO_BLEND_EQUATION,                                                 /* SOURCE_COLOR */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_SOURCE_COLOR */
    { BLEND_CD, BLEND_ZERO, BLEND_AS, BLEND_CS, 0 },                   /* SOURCE_ALPHA */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_SOURCE_ALPHA */
    NO_BLEND_EQUATION,                                                 /* DESTINATION_COLOR */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_DESTINATION_COLOR */
    { BLEND_CD, BLEND_ZERO, BLEND_AD, BLEND_CS, 0 },                   /* DESTINATION_ALPHA */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_DESTINATION_ALPHA */
    NO_BLEND_EQUATION,                                                 /* SOURCE_ALPHA_SATURATE */
    { BLEND_CD, BLEND_ZERO, BLEND_FIX, BLEND_CS, FIX_IS_CONSTANT },    /* the constant */
};
static Psx2BlendEquation blendSourceAlpha[12] = {
    { BLEND_CS, BLEND_ZERO, BLEND_AS, BLEND_ZERO, 0 },                 /* ZERO */
    { BLEND_CS, BLEND_ZERO, BLEND_AS, BLEND_CD, 0 },                   /* ONE */
    NO_BLEND_EQUATION,                                                 /* SOURCE_COLOR */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_SOURCE_COLOR */
    NO_BLEND_EQUATION,                                                 /* SOURCE_ALPHA */
    { BLEND_CS, BLEND_CD, BLEND_AS, BLEND_CD, 0 },                     /* ONE_MINUS_SOURCE_ALPHA */
    NO_BLEND_EQUATION,                                                 /* DESTINATION_COLOR */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_DESTINATION_COLOR */
    NO_BLEND_EQUATION,                                                 /* DESTINATION_ALPHA */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_DESTINATION_ALPHA */
    NO_BLEND_EQUATION,                                                 /* SOURCE_ALPHA_SATURATE */
    { BLEND_CS, BLEND_ZERO, BLEND_FIX, BLEND_CD, FIX_IS_CONSTANT },    /* the constant */
};
static Psx2BlendEquation blendOneMinusSourceAlpha[12] = {
    { BLEND_ZERO, BLEND_CS, BLEND_AS, BLEND_CS, 0 },                   /* ZERO */
    NO_BLEND_EQUATION,                                                 /* ONE */
    NO_BLEND_EQUATION,                                                 /* SOURCE_COLOR */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_SOURCE_COLOR */
    { BLEND_CD, BLEND_CS, BLEND_AS, BLEND_CS, 0 },                     /* SOURCE_ALPHA */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_SOURCE_ALPHA */
    NO_BLEND_EQUATION,                                                 /* DESTINATION_COLOR */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_DESTINATION_COLOR */
    NO_BLEND_EQUATION,                                                 /* DESTINATION_ALPHA */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_DESTINATION_ALPHA */
    NO_BLEND_EQUATION,                                                 /* SOURCE_ALPHA_SATURATE */
    NO_BLEND_EQUATION,                                                 /* the constant */
};
static Psx2BlendEquation blendDestinationAlpha[12] = {
    { BLEND_CS, BLEND_ZERO, BLEND_AD, BLEND_ZERO, 0 },                 /* ZERO */
    { BLEND_CS, BLEND_ZERO, BLEND_AD, BLEND_CD, 0 },                   /* ONE */
    NO_BLEND_EQUATION,                                                 /* SOURCE_COLOR */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_SOURCE_COLOR */
    NO_BLEND_EQUATION,                                                 /* SOURCE_ALPHA */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_SOURCE_ALPHA */
    NO_BLEND_EQUATION,                                                 /* DESTINATION_COLOR */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_DESTINATION_COLOR */
    NO_BLEND_EQUATION,                                                 /* DESTINATION_ALPHA */
    { BLEND_CS, BLEND_CD, BLEND_AD, BLEND_CD, 0 },                     /* ONE_MINUS_DESTINATION_ALPHA */
    NO_BLEND_EQUATION,                                                 /* SOURCE_ALPHA_SATURATE */
    { BLEND_CS, BLEND_CD, BLEND_FIX, BLEND_CD, FIX_IS_CONSTANT },      /* the constant */
};
static Psx2BlendEquation blendOneMinusDestinationAlpha[12] = {
    { BLEND_CS, BLEND_ZERO, BLEND_AD, BLEND_CS, 0 },                   /* ZERO */
    NO_BLEND_EQUATION,                                                 /* ONE */
    NO_BLEND_EQUATION,                                                 /* SOURCE_COLOR */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_SOURCE_COLOR */
    NO_BLEND_EQUATION,                                                 /* SOURCE_ALPHA */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_SOURCE_ALPHA */
    NO_BLEND_EQUATION,                                                 /* DESTINATION_COLOR */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_DESTINATION_COLOR */
    { BLEND_CD, BLEND_CS, BLEND_AD, BLEND_CS, 0 },                     /* DESTINATION_ALPHA */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_DESTINATION_ALPHA */
    NO_BLEND_EQUATION,                                                 /* SOURCE_ALPHA_SATURATE */
    NO_BLEND_EQUATION,                                                 /* the constant */
};
static Psx2BlendEquation blendConstant[12] = {
    { BLEND_CS, BLEND_ZERO, BLEND_FIX, BLEND_ZERO, FIX_IS_CONSTANT },  /* ZERO */
    { BLEND_CS, BLEND_ZERO, BLEND_FIX, BLEND_CD, FIX_IS_CONSTANT },    /* ONE */
    { BLEND_CD, BLEND_ZERO, BLEND_FIX, BLEND_CS, FIX_IS_CONSTANT },    /* SOURCE_COLOR */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_SOURCE_COLOR */
    NO_BLEND_EQUATION,                                                 /* SOURCE_ALPHA */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_SOURCE_ALPHA */
    NO_BLEND_EQUATION,                                                 /* DESTINATION_COLOR */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_DESTINATION_COLOR */
    NO_BLEND_EQUATION,                                                 /* DESTINATION_ALPHA */
    NO_BLEND_EQUATION,                                                 /* ONE_MINUS_DESTINATION_ALPHA */
    NO_BLEND_EQUATION,                                                 /* SOURCE_ALPHA_SATURATE */
    NO_BLEND_EQUATION,                                                 /* the constant */
};
Psx2BlendEquation *g_blendEquationTables[12] = {
    blendZero,
    blendOne,
    0,
    0,
    blendSourceAlpha,
    blendOneMinusSourceAlpha,
    0,
    0,
    blendDestinationAlpha,
    blendOneMinusDestinationAlpha,
    0,
    blendConstant,
};
int g_statisticsNeedReset = 1;
/* By IG_GFX_TEXTURE_FORMAT, the format a texture is uploaded in and its size in memory. */
int g_p2TextureFormats[12] = {
    P2_TEXTURE_FORMAT_T8,        /* L_8 */
    P2_TEXTURE_FORMAT_T8,        /* A_8 */
    P2_TEXTURE_FORMAT_CT16,      /* LA_44_8 */
    P2_TEXTURE_FORMAT_CT16,      /* LA_88_16 */
    P2_TEXTURE_FORMAT_CT24,      /* RGB_332_8 */
    P2_TEXTURE_FORMAT_CT24,      /* RGB_888_24 */
    P2_TEXTURE_FORMAT_CT32,      /* RGBA_2222_8 */
    P2_TEXTURE_FORMAT_CT32,      /* RGBA_8888_32 */
    P2_TEXTURE_FORMAT_CT16,      /* RGBA_5551_16 */
    P2_TEXTURE_FORMAT_CT16,      /* RGBA_4444_16 */
    P2_TEXTURE_FORMAT_CT16,      /* RGB_565_16 */
    P2_TEXTURE_FORMAT_CT16,      /* RGBA_3328_16 */
};
int g_textureFormatBytesPerPixel[12] = {
    1, 1, 2, 2, 1, 3,
    1, 4, 2, 2, 2, 2,
};
/* The same for the formats with a palette: X_8, X_4 and XA_88_16. */
unsigned int g_indexedTextureFormatNibblesPerPixel[3] = {
    2, 1, 2,
};
int g_p2IndexedTextureFormats[3] = {
    P2_TEXTURE_FORMAT_T8, P2_TEXTURE_FORMAT_T4, P2_TEXTURE_FORMAT_T8,
};
int g_p2TextureWraps[4] = {
    P2_WRAP_CLAMP, P2_WRAP_REPEAT, P2_WRAP_REGION_CLAMP, P2_WRAP_REGION_REPEAT,
};
int g_p2TextureFilters[6] = {
    0, 1, 2, 3, 4, 5,
};
int g_p2TextureFunctions[4] = {
    P2_TFX_DECAL, P2_TFX_MODULATE, P2_TFX_HIGHLIGHT, P2_TFX_HIGHLIGHT2,
};
