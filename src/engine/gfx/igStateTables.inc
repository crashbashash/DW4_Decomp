/* the shortest frame since the last frame-rate report */
float g_minFrameTime = 1000000.0f;

/* by a TGA header's image type, the kind of image for each size of pixel */
unsigned char g_tgaImageKinds[12][4] = {
    { 0, 0, 0, 0 },
    { 1, 2, 0, 0 },
    { 0, 3, 4, 5 },
    { 6, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 7, 8, 0, 0 },
    { 0, 9, 10, 11 },
    { 12, 0, 0, 0 },
};
unsigned char g_tgaKindFlags[13] = {
    0, 1, 1, 0, 0, 0, 4, 3, 3, 2, 2, 2, 6,
};
/* a five-bit channel as eight bits */
unsigned char g_tgaExpand5To8[32] = {
    0, 8, 16, 24, 32, 41, 49, 57,
    65, 74, 82, 90, 98, 106, 115, 123,
    131, 139, 148, 156, 164, 172, 180, 189,
    197, 205, 213, 222, 230, 238, 246, 255,
};
/* The p2 format of each palette record layout, then the one storage layout all of them upload with. */
int g_p2PaletteFormats[4] = {
    0, 1, 2,
    0,
};
int g_p2DisplayListModes[2] = {
    1, 2,
};
int g_p2AlphaTests[8] = {
    0, 2, 4, 3, 6, 7, 5, 1,
};
int g_p2ColorScalerStates[3] = {
    0, 1, 2,
};
int g_p2ShadingModes[2] = {
    1, 2,
};
int g_p2CullFaceCapabilities[2] = {
    16, 15,
};
int g_p2DepthFunctions[8] = {
    0, 3, 0, 2, 3, 1, 2, 1,
};
int g_p2FogModes[3] = {
    0, 1, 2,
};
/* For one source function each, a row per destination function: p2SetBlendEquation's a, b, c, d and fix. */
static Psx2BlendEquation blendEquationsSource0[12] = {
    { 2, 2, 2, 2, 0 },
    { 2, 2, 2, 1, 0 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 1, 2, 0, 2, 0 },
    { 2, 1, 0, 1, 0 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 1, 2, 1, 2, 0 },
    { 2, 1, 1, 1, 0 },
    { 2, 2, 2, 2, -1 },
    { 1, 2, 2, 2, -2 },
};
static Psx2BlendEquation blendEquationsSource1[12] = {
    { 2, 2, 2, 0, 0 },
    { 0, 2, 2, 1, 128 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 1, 2, 0, 0, 0 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 1, 2, 1, 0, 0 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 1, 2, 2, 0, -2 },
};
static Psx2BlendEquation blendEquationsSource4[12] = {
    { 0, 2, 0, 2, 0 },
    { 0, 2, 0, 1, 0 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 0, 1, 0, 1, 0 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 0, 2, 2, 1, -2 },
};
static Psx2BlendEquation blendEquationsSource5[12] = {
    { 2, 0, 0, 0, 0 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 1, 0, 0, 0, 0 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
};
static Psx2BlendEquation blendEquationsSource8[12] = {
    { 0, 2, 1, 2, 0 },
    { 0, 2, 1, 1, 0 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 0, 1, 1, 1, 0 },
    { 2, 2, 2, 2, -1 },
    { 0, 1, 2, 1, -2 },
};
static Psx2BlendEquation blendEquationsSource9[12] = {
    { 0, 2, 1, 0, 0 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 1, 0, 1, 0, 0 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
};
static Psx2BlendEquation blendEquationsSource11[12] = {
    { 0, 2, 2, 2, -2 },
    { 0, 2, 2, 1, -2 },
    { 1, 2, 2, 0, -2 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
    { 2, 2, 2, 2, -1 },
};
Psx2BlendEquation *g_blendEquationTables[12] = {
    blendEquationsSource0,
    blendEquationsSource1,
    0,
    0,
    blendEquationsSource4,
    blendEquationsSource5,
    0,
    0,
    blendEquationsSource8,
    blendEquationsSource9,
    0,
    blendEquationsSource11,
};
int g_statisticsNeedReset = 1;
int g_p2TextureFormats[12] = {
    4, 4, 2, 2, 1, 1,
    0, 0, 2, 2, 2, 2,
};
int g_textureFormatBytesPerPixel[12] = {
    1, 1, 2, 2, 1, 3,
    1, 4, 2, 2, 2, 2,
};
unsigned int g_indexedTextureFormatNibblesPerPixel[3] = {
    2, 1, 2,
};
int g_p2IndexedTextureFormats[3] = {
    4, 5, 4,
};
int g_p2TextureWraps[4] = {
    1, 0, 2, 3,
};
int g_p2TextureFilters[6] = {
    0, 1, 2, 3, 4, 5,
};
int g_p2TextureFunctions[4] = {
    1, 0, 2, 3,
};
