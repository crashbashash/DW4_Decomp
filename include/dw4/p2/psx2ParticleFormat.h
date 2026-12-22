#ifndef DW4_PSX2PARTICLEFORMAT_H
#define DW4_PSX2PARTICLEFORMAT_H

#include "dw4/p2/p2draw.h"

/* The PS2 particle format an igPsx2ParticleArray keeps in _ps2ParticleFormat: how many terms of each
 * attribute a particle has (the value, its velocity, its acceleration; igParticleFormat names the attributes),
 * and the layout of the block at `data`, a VIF1 packet that draws all `count` particles: rows of `keysPerRow`
 * particles, each with one array for every attribute. Width, height, rotation and lifetime share an array. */
typedef struct Psx2ParticleFormat {
    int count;
    enum p2Primitive primitive;
    unsigned char positionCount;
    unsigned char colourCount;
    unsigned char widthCount;           /* a width alone: square sprites */
    unsigned char heightCount;          /* a width and a height */
    unsigned char texCoordCount;
    unsigned char rotationCount;
    unsigned char lifetimeCount;
    char pad15;
    char *data;
    int size;                           /* of data, in bytes */
    float lifeStart;
    float lifeEnd;
    int timeControlState;
    unsigned char sizeWords;            /* of a term of the size array: width, height, rotation, lifetime */
    unsigned char verticesPerPrimitive;
    unsigned char headerBytes;
    unsigned char tagBytes;
    unsigned char trailerBytes;
    char pad41[3];
    short rowStride;
    short rowCount;
    short keysPerRow;
    short positionOffset;               /* where the arrays start in a row */
    short colourOffset;
    short sizeOffset;
    short texCoordOffset;
    short endOffset;
    short positionAddress;              /* where their UNPACKs write in VU1 data memory */
    short colourAddress;
    short sizeAddress;
    short texCoordAddress;
    int vertexFormat;
} Psx2ParticleFormat;

#ifdef __cplusplus
extern "C" {
#endif

/* The format of the particles being drawn, 0 outside p2DrawParticles. */
extern Psx2ParticleFormat *p2CurrentParticleFormat;

/* Each function writes (the first six) or reads one attribute of particle `index`: its value, velocity and
 * acceleration, the time offset and time scale of its lifetime, or its texture coordinate. */
void p2SetParticlePosition(Psx2ParticleFormat *format, int index, const float *position, const float *velocity,
                  const float *acceleration);
void p2SetParticleColour(Psx2ParticleFormat *format, int index, const float *colour, const float *velocity,
                  const float *acceleration);
void p2SetParticleSize(Psx2ParticleFormat *format, int index, const float *size, const float *velocity,
                  const float *acceleration);
void p2SetParticleRotation(Psx2ParticleFormat *format, int index, const float *angle, const float *velocity,
                  const float *acceleration);
void p2SetParticleLifetime(Psx2ParticleFormat *format, int index, const float *offset, const float *scale);
void p2SetParticleTexCoord(Psx2ParticleFormat *format, int index, const float *texCoord);
void p2GetParticlePosition(Psx2ParticleFormat *format, int index, float *position, float *velocity, float *acceleration);
void p2GetParticleColour(Psx2ParticleFormat *format, int index, float *colour, float *velocity, float *acceleration);
void p2GetParticleSize(Psx2ParticleFormat *format, int index, float *size, float *velocity, float *acceleration);
void p2GetParticleRotation(Psx2ParticleFormat *format, int index, float *angle, float *velocity, float *acceleration);
void p2GetParticleLifetime(Psx2ParticleFormat *format, int index, float *offset, float *scale);
void p2GetParticleTexCoord(Psx2ParticleFormat *format, int index, float *texCoord);
/* Lays out a block for the format's particles and returns its size; p2WriteParticleBlockCodes then writes the VIF codes
 * around its arrays. */
int p2LayoutParticleFormat(Psx2ParticleFormat *format);
void p2WriteParticleBlockCodes(Psx2ParticleFormat *format);
/* Draws `count` particles from particle `first` on, at `time`. */
void p2DrawParticles(Psx2ParticleFormat *format, unsigned int count, unsigned int first, float time);

#ifdef __cplusplus
}
#endif

#endif
