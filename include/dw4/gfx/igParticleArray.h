#include "dw4/support/reflected.h"
#ifndef DW4_IGPARTICLEARRAY_H
#define DW4_IGPARTICLEARRAY_H

#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/GfxMetaEnums.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/p2/psx2ParticleFormat.h"

/* The retail name of igParticleArray's implicit destructor, which the flat ParticleArray still calls. */
extern "C" void *igParticleArray_Destroy(struct igParticleArray *self, short flags);

/* One record of igParticleArray::_particleArray (144 bytes): each attribute's start value with its velocity and
 * acceleration, the texture coordinates of the sprite's two corners, and the particle's own time. */
struct igParticleRecord {
    igVec3f position;
    igVec3f velocity;
    igVec3f acceleration;
    igVec4f color;
    igVec4f colorVelocity;
    igVec4f colorAcceleration;
    igVec2f size;
    igVec2f sizeVelocity;
    igVec2f sizeAcceleration;
    igVec2f textureCoord0;
    igVec2f textureCoord1;
    igVec3f rotation;    /* from the highest power of time down: acceleration, velocity, angle */
    igVec2f lifetime;    /* likewise: time scale, time offset */

    void reset();
    const igVec3f &getPosition() const { return position; }
    const igVec3f &getVelocity() const { return velocity; }
    const igVec3f &getAcceleration() const { return acceleration; }
    const igVec4f &getColor() const { return color; }
    const igVec4f &getColorVelocity() const { return colorVelocity; }
    const igVec4f &getColorAcceleration() const { return colorAcceleration; }
    const igVec2f &getSize() const { return size; }
    const igVec2f &getSizeVelocity() const { return sizeVelocity; }
    const igVec2f &getSizeAcceleration() const { return sizeAcceleration; }
};

#endif
