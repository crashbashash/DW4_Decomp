#ifndef DW4_GFX_IGPARTICLEFORMAT_H
#define DW4_GFX_IGPARTICLEFORMAT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Gfx {
/* Which attributes the particles of an array have, and how each changes with time. 48 bytes. */
class igParticleFormat : public igObject {
public:
    IG_GFX_PARTICLE_COORD _position;               /* +8 */
    IG_GFX_PARTICLE_COORD _color;                  /* +12 */
    IG_GFX_PARTICLE_COORD _width;                  /* +16 */
    IG_GFX_PARTICLE_COORD _height;                 /* +20 */
    IG_GFX_PARTICLE_COORD _textureCoord;           /* +24 */
    IG_GFX_DRAW _primType;                         /* +28 */
    IG_GFX_SPRITE_TYPE _spriteType;                /* +32 */
    IG_GFX_SPRITE_SIZE_SPACE _spriteSpace;         /* +36 */
    IG_GFX_PARTICLE_COORD _rotation;               /* +40 */
    IG_GFX_PARTICLE_COORD _lifetime;               /* +44 */
    IG_OBJECT_DEFINE(igParticleFormat)
protected:
    static igMetaField *k_position;
    static igMetaField *k_color;
    static igMetaField *k_width;
    static igMetaField *k_height;
    static igMetaField *k_textureCoord;
    static igMetaField *k_primType;
    static igMetaField *k_spriteType;
    static igMetaField *k_spriteSpace;
    static igMetaField *k_rotation;
    static igMetaField *k_lifetime;
public:
    inline IG_GFX_PARTICLE_COORD getPosition() const { return _position; }
    inline IG_GFX_PARTICLE_COORD getColor() const { return _color; }
    inline IG_GFX_PARTICLE_COORD getWidth() const { return _width; }
    inline IG_GFX_PARTICLE_COORD getHeight() const { return _height; }
    inline IG_GFX_PARTICLE_COORD getTextureCoord() const { return _textureCoord; }
    inline IG_GFX_DRAW getPrimType() const { return _primType; }
    inline IG_GFX_SPRITE_TYPE getSpriteType() const { return _spriteType; }
    inline IG_GFX_SPRITE_SIZE_SPACE getSpriteSpace() const { return _spriteSpace; }
    inline IG_GFX_PARTICLE_COORD getRotation() const { return _rotation; }
    inline IG_GFX_PARTICLE_COORD getLifetime() const { return _lifetime; }
};
}
}

#endif
