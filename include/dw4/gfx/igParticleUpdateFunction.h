#ifndef DW4_GFX_IGPARTICLEUPDATEFUNCTION_H
#define DW4_GFX_IGPARTICLEUPDATEFUNCTION_H

/* What igParticleArray stores in _updateFunction and its update() calls: the time, how many particles to write and the
 * first one, the particle array and its record size, the internal vertex array and the point-sprite interface. */
namespace Gap {
namespace Gfx {
class igVertexArray;
class igPointSpriteExt;
}
}
typedef void (*igParticleUpdateFunction)(float time, int count, unsigned int first, const void *particles,
                                         unsigned int particleSize, igVertexArray *vertexArray,
                                         igPointSpriteExt *sprites);

#endif
