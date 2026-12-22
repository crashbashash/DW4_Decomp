#ifndef DW4_P2_P2DRAW_H
#define DW4_P2_P2DRAW_H

#include "dw4/p2/p2core.h"

#ifdef __cplusplus
extern "C" {
#endif

extern enum p2Primitive p2CurrentPrimitive;
extern int p2VertexFormat;
/* What the last draw came from: the vertex buffers are laid out again when it changes. */
#define P2_PIPELINE_VERTEX_ARRAYS 0
#define P2_PIPELINE_ARRAY_FORMAT 1
#define P2_PIPELINE_RECORDING 2
#define P2_PIPELINE_DISPLAY_LIST 3
#define P2_PIPELINE_PARTICLES 4
extern int p2DrawPipeline;
extern int p2ConstantColour;
/* How sprites take their size; p2SetSpriteSizeMode sets it. */
/* p2SpriteSizeMode: where a sprite's size comes from, and whether its texture corners come with it. A particle's rotation adds
 * 8 to the program's number. */
enum {
    P2_SPRITE_SIZE_ONE = 0,             /* a size a sprite (TRANS_SPRITE) */
    P2_SPRITE_SIZE_XY = 1,              /* a width and a height a sprite (TRANS_SPRITE_XY) */
    P2_SPRITE_SIZE_GLOBAL = 2,          /* one size for all (TRANS_SPRITE_GLOBAL) */
    P2_SPRITE_SIZE_ONE_TEXTURED = 3,
    P2_SPRITE_SIZE_XY_TEXTURED = 4,
    P2_SPRITE_SIZE_GLOBAL_TEXTURED = 5
};
extern int p2SpriteSizeMode;
/* The rotations of sprites, a word each (p2SetSpriteRotationArray). */
extern const float *p2SpriteRotations;
/* Statistics: vertices and primitives drawn, and vertices blended with four weights. */
extern unsigned long long p2VertexCount;
extern unsigned long long p2PrimitiveCount;
/* Those drawn from display lists. */
extern long long p2StatDisplayListVertices;
extern long long p2StatDisplayListPrimitives;
extern long long p2StatFourWeightBlendVertices;
extern unsigned long long p2IndexedVertexCount;
/* Vertices drawn per path, counted for the paths p2StatMask selects. */
extern unsigned long long p2StatFastPathVertices;
extern unsigned long long p2StatFastLitPathVertices;
extern unsigned long long p2StatLitPathVertices;
extern unsigned long long p2StatVu1BlendVertices;
extern unsigned long long p2StatVu1MultiPassVertices;
extern unsigned long long p2ColourModeChanges;
extern unsigned long long p2PrimitiveChanges;

void p2LayoutVuBuffers(void);
void p2DrawIndexedSprites(unsigned int count, unsigned short *indices);
void p2DrawIndexedTriangleFan(unsigned int count, unsigned short *indices);
void p2DrawIndexedTriangleStrip(unsigned int count, unsigned short *indices);
void p2DrawIndexedTriangles(unsigned int count, unsigned short *indices);
void p2DrawLineStrip(unsigned int count);
void p2DrawLines(unsigned int count);
void p2DrawPoints(unsigned int count);
void p2DrawSprites(unsigned int count);
void p2DrawTriangleFan(unsigned int count);
void p2DrawTriangleStrip(unsigned int count);
void p2DrawTriangleStrips(int count, const int *lengths);
void p2DrawTriangles(unsigned int count);
void p2SetSpriteRotationArray(const float *rotations);
void p2SetTexCoordArray(int unit, const float *texCoords);
void p2SetVertexArrays(const float *positions, const float *normals, const unsigned int *colours, const float *texCoords);

#ifdef __cplusplus
}
#endif

#endif
