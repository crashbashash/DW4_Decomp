#ifndef DW4_P2DRAW_H
#define DW4_P2DRAW_H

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
extern int p2SpriteSizeMode;
/* The byte-per-vertex array only sprites unpack (p2SetSpriteByteArray). */
extern const unsigned char *p2SpriteBytes;
/* Statistics: vertices and primitives drawn, and vertices blended with four weights. */
extern unsigned long long p2VertexCount;
extern unsigned long long p2PrimitiveCount;
/* Those drawn from display lists. */
extern long long p2StatDisplayListVertices;
extern long long p2StatDisplayListPrimitives;
extern long long p2StatFourWeightBlendVertices;
extern unsigned long long p2IndexedVertexCount;
/* Vertices drawn per path, counted for the paths p2StatMask selects. */
extern unsigned long long p2StatVertexCount1;
extern unsigned long long p2StatVertexCount4;
extern unsigned long long p2StatVertexCount2;
extern unsigned long long p2StatVertexCount8;
extern unsigned long long p2StatVertexCount16;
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
void p2SetSpriteByteArray(const unsigned char *bytes);
void p2SetTexCoordArray(int unit, const float *texCoords);
void p2SetVertexArrays(const float *positions, const float *normals, const unsigned int *colours, const float *texCoords);

#ifdef __cplusplus
}
#endif

#endif
