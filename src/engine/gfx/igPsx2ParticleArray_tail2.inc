namespace Gap {
namespace Gfx {

/* Sizes the array for `maxNum` particles of `format`. The VU1 path takes every format but two: sprites sized in screen
 * coordinates and several triangle strips, which go to igParticleArray's vertex arrays. Returns the bytes the arrays
 * take. */
int igPsx2ParticleArray::configure(igParticleFormat *format, unsigned int maxNum, igVisualContext *context, float lifeStart, float lifeEnd) {
    if (_particleFormat == 0) {
        _particleFormat = igSmartPointer<Gap::Gfx::igParticleFormat>((Gap::Gfx::igParticleFormat *)Gap::Gfx::igParticleFormat::_instantiateFromPool(getMemoryPool()));
    }
    ((Gap::Core::igObject *)_particleFormat.p)->copy((Gap::Core::igObject *)format, 1);
    if (_particleFormat->getSpriteSpace() == IG_GFX_SPRITE_SIZE_SCREEN_COORDINATE && _particleFormat->getSpriteType() != IG_GFX_SPRITE_TYPE_NONE
        || _particleFormat->getPrimType() == IG_GFX_DRAW_TRIANGLE_STRIP && _particleFormat->getSpriteType() == IG_GFX_SPRITE_TYPE_NONE && _primLengthArrayNum > 1) {
        return igParticleArray::configure(format, maxNum, context, lifeStart, lifeEnd);
    }
    _particleLifeStart = lifeStart;
    _particleLifeEnd = lifeEnd;
    _currentTime = 0.0f;
    _context = context;
    _maxNum = maxNum;
    _hardwareSupport = true;
    if (_particleDataSize == 0) {
        _particleDataSize = sizeof(igParticleRecord);
    }
    return createParticleBlock();
}

int igPsx2ParticleArray::update(unsigned int num, unsigned int offset, int *status, float time) {
    if (!_hardwareSupport) {
        return igParticleArray::update(num, offset, status, time);
    }
    _currentTime = time;
    if (!(time <= _particleLifeEnd + _particleLifetimeEndOffset)) {
        *status = 1;
        return 1;
    }
    if (time < _particleLifeStart) {
        *status = 2;
        return 1;
    }
    g_particleUpdateCount++;
    _particleNum = num;
    _particleOffset = offset;
    if (_context == 0) {
        Gap::Gfx::igVisualContext *context = (Gap::Gfx::igVisualContext *)igVisualContext_FindFirst();
        if (context != 0) {
            configure(_particleFormat, _maxNum, context, _particleLifeStart, _particleLifeEnd);
            *status = 0;
        } else {
            *status = 1;
            return 0;
        }
    } else {
        *status = 0;
    }
    if (g_igPsx2DisableExt_particleRenderVu1Disabled) {
        *status = 1;
        _currentTime = 1.0f + _particleLifeEnd;
    }
    return 1;
}

void igPsx2ParticleArray::draw() {
    if (!_hardwareSupport) {
        igParticleArray::draw();
        return;
    }
    float time = _currentTime;
    if (!(time <= _particleLifeEnd + _particleLifetimeEndOffset) || time < _particleLifeStart) return;
    g_particleCount += _particleNum;
    if (p2IsCapabilityEnabled(0x17) != 0) {
        p2DisableCapability(0x17);
    }
    p2DrawParticles(_ps2ParticleFormat, _particleNum, _particleOffset, _currentTime);
    if (_bSynchronize) {
        _lSequence = p2GetVif1WaitSequence();
    }
}

int igPsx2ParticleArray::appendParticle(const igParticleRecord *particle) {
    setParticle(particle, _arrayIndex);
    return _arrayIndex - 1;
}

/* Decodes particle `index` out of the PS2 block, 0 when the array has none there; commitParticle writes it back. */
igParticleRecord *igPsx2ParticleArray::getParticle(unsigned int index) {
    _currentEditIndex = index;
    if (!_hardwareSupport) {
        return igParticleArray::getParticle(index);
    }
    if (index >= _arrayIndex) {
        return 0;
    }
    igParticleRecord_Reset(&g_decodedParticle);
    Psx2ParticleFormat *format = _ps2ParticleFormat;
    p2GetParticlePosition(format, index, g_decodedParticle.position.vec, g_decodedParticle.velocity.vec, g_decodedParticle.acceleration.vec);
    p2GetParticleColour(format, index, g_decodedParticle.color.vec, g_decodedParticle.colorVelocity.vec, g_decodedParticle.colorAcceleration.vec);
    p2GetParticleSize(format, index, g_decodedParticle.size.vec, g_decodedParticle.sizeVelocity.vec, g_decodedParticle.sizeAcceleration.vec);
    p2GetParticleRotation(format, index, &g_decodedParticle.rotation.vec[2], &g_decodedParticle.rotation.vec[1], &g_decodedParticle.rotation.vec[0]);
    p2GetParticleLifetime(format, index, &g_decodedParticle.lifetime.vec[1], &g_decodedParticle.lifetime.vec[0]);
    p2GetParticleTexCoord(format, index, g_decodedParticle.textureCoord0.vec);
    return &g_decodedParticle;
}

/* Writes `particle` back over the one the last getParticle handed out. */
void igPsx2ParticleArray::commitParticle(const igParticleRecord *particle) {
    igParticleRecord record(*particle);
    setParticle(&record, _currentEditIndex);
}

/* Writes `particle` into the PS2 particle block as particle `index`, its colour clamped to [0, 1] when it is constant,
 * once the DMA that still reads the block is done. */
void igPsx2ParticleArray::setParticle(const igParticleRecord *particle, unsigned int index) {
    if (!_hardwareSupport) {
        igParticleArray::setParticle(particle, index);
        return;
    }
    if (_bSynchronize) {
        p2WaitDmaSequence(1, _lSequence);
    }
    Psx2ParticleFormat *format = _ps2ParticleFormat;
    p2SetParticlePosition(format, index, particle->position.vec, particle->velocity.vec, particle->acceleration.vec);
    if (_particleFormat->getColor() != IG_GFX_PARTICLE_COORD_NONE) {
        if (_particleFormat->getColor() == IG_GFX_PARTICLE_COORD_CONSTANT) {
            igVec4f color = particle->color;
            color.makeMax(g_vec4Zero);
            color.makeMin(g_vec4One);
            p2SetParticleColour(format, index, color.vec, 0, 0);
        } else {
            p2SetParticleColour(format, index, particle->color.vec, particle->colorVelocity.vec, particle->colorAcceleration.vec);
        }
    }
    if (_particleFormat->getHeight() != IG_GFX_PARTICLE_COORD_NONE || _particleFormat->getWidth() != IG_GFX_PARTICLE_COORD_NONE) {
        p2SetParticleSize(format, index, particle->size.vec, particle->sizeVelocity.vec, particle->sizeAcceleration.vec);
    }
    if (_particleFormat->getTextureCoord() != IG_GFX_PARTICLE_COORD_NONE) {
        p2SetParticleTexCoord(format, index, particle->textureCoord0.vec);
    }
    if (_particleFormat->getRotation() != IG_GFX_PARTICLE_COORD_NONE) {
        igVec3f rotation = particle->rotation;
        p2SetParticleRotation(format, index, &rotation.vec[2], &rotation.vec[1], &rotation.vec[0]);
    }
    if (_particleFormat->getLifetime() != IG_GFX_PARTICLE_COORD_NONE) {
        igVec2f lifetime = particle->lifetime;
        p2SetParticleLifetime(format, index, &lifetime.vec[1], &lifetime.vec[0]);
    }
    if (_arrayIndex <= index) {
        _arrayIndex = index + 1;
    }
}

void igPsx2ParticleArray::setLifeStart(float time) {
    _particleLifeStart = time;
    if (_timeControlState & IG_GFX_PARTICLE_ARRAY_START_END) {
        _ps2ParticleFormat->lifeStart = time;
        return;
    }
    *(int *)&_ps2ParticleFormat->lifeStart = 0xFF800000; /* minus infinity */
}

void igPsx2ParticleArray::setLifeEnd(float time) {
    _particleLifeEnd = time;
    if (_timeControlState & IG_GFX_PARTICLE_ARRAY_START_END) {
        _ps2ParticleFormat->lifeEnd = time;
        return;
    }
    *(int *)&_ps2ParticleFormat->lifeEnd = 0x7F800000; /* infinity */
}

void igPsx2ParticleArray::setTimeControlState(int state) {
    _timeControlState = state;
    setLifeStart(_particleLifeStart);
    setLifeEnd(_particleLifeEnd);
}

/* Creates the PS2 particle format from the array's own, lays out its packet block and moves the particles already in
 * the array there. Returns the block's size. */
int igPsx2ParticleArray::createParticleBlock() {
    _ps2ParticleFormat = (Psx2ParticleFormat *)getMemoryPool()->Allocate(sizeof(Psx2ParticleFormat));
    Psx2ParticleFormat *format = _ps2ParticleFormat;
    format->positionCount = _particleFormat->getPosition();
    format->colourCount = _particleFormat->getColor();
    format->widthCount = _particleFormat->getWidth();
    format->heightCount = _particleFormat->getHeight();
    format->texCoordCount = _particleFormat->getTextureCoord();
    format->rotationCount = _particleFormat->getRotation();
    format->lifetimeCount = (unsigned char)_particleFormat->getLifetime() < IG_GFX_PARTICLE_COORD_LINEAR
        ? (unsigned char)_particleFormat->getLifetime() : (unsigned char)IG_GFX_PARTICLE_COORD_LINEAR;
    format->count = _maxNum;
    format->timeControlState = _timeControlState;
    setLifeStart(_particleLifeStart);
    setLifeEnd(_particleLifeEnd);
    if (_particleFormat->getSpriteType() != IG_GFX_SPRITE_TYPE_NONE) {
        format->primitive = P2_PRIM_SPRITE;
    } else {
        switch (_particleFormat->getPrimType()) {
        case IG_GFX_DRAW_POINTS: format->primitive = P2_PRIM_POINT; break;
        case IG_GFX_DRAW_LINES: format->primitive = P2_PRIM_LINE; break;
        case IG_GFX_DRAW_LINE_STRIP: format->primitive = P2_PRIM_LINE_STRIP; break;
        case IG_GFX_DRAW_TRIANGLES: format->primitive = P2_PRIM_TRIANGLE; break;
        case IG_GFX_DRAW_TRIANGLE_STRIP: format->primitive = P2_PRIM_TRIANGLE_STRIP; break;
        case IG_GFX_DRAW_TRIANGLE_FAN: format->primitive = P2_PRIM_TRIANGLE_FAN; break;
        }
    }
    int size = p2LayoutParticleFormat(format);
    char *data = (char *)getMemoryPool()->AllocateAligned(size, 16);
    format->data = data;
    p2WriteParticleBlockCodes(format);
    if (_particleArray != 0) {
        for (unsigned int i = 0; i < _maxNum; i++) {
            igParticleRecord *particle = (igParticleRecord *)((char *)_particleArray + i * _particleDataSize);
            p2SetParticlePosition(format, i, particle->position.vec, particle->velocity.vec, particle->acceleration.vec);
            if (_particleFormat->getColor() != IG_GFX_PARTICLE_COORD_NONE) {
                p2SetParticleColour(format, i, particle->color.vec, particle->colorVelocity.vec, particle->colorAcceleration.vec);
            }
            if (_particleFormat->getHeight() != IG_GFX_PARTICLE_COORD_NONE || _particleFormat->getWidth() != IG_GFX_PARTICLE_COORD_NONE) {
                p2SetParticleSize(format, i, particle->size.vec, particle->sizeVelocity.vec, particle->sizeAcceleration.vec);
            }
            if (_particleFormat->getRotation() != IG_GFX_PARTICLE_COORD_NONE) {
                igVec3f rotation = particle->rotation;
                p2SetParticleRotation(format, i, &rotation.vec[2], &rotation.vec[1], &rotation.vec[0]);
            }
            if (_particleFormat->getLifetime() != IG_GFX_PARTICLE_COORD_NONE) {
                igVec2f lifetime = particle->lifetime;
                p2SetParticleLifetime(format, i, &lifetime.vec[1], &lifetime.vec[0]);
            }
            if (_particleFormat->getTextureCoord() != IG_GFX_PARTICLE_COORD_NONE) {
                p2SetParticleTexCoord(format, i, particle->textureCoord0.vec);
            }
        }
        Memory_FreeBuffer(_particleArray);
    }
    _particleArray = data;
    return size;
}

/* Unpacks the particles from the PS2 block into plain records for the file writer. */
void igPsx2ParticleArray::userApplyWriteProxy(int value) {
    if (_hardwareSupport) {
        char *records = (char *)getMemoryPool()->Allocate(_particleDataSize * _maxNum);
        for (unsigned int i = 0; i < _maxNum; i++) {
            igParticleRecord *particle = getParticle(i);
            igParticleRecord *record = (igParticleRecord *)(records + i * _particleDataSize);
            *record = *particle;
        }
        if (_particleArray != 0) {
            Memory_FreeBuffer(_particleArray);
        }
        _particleArray = records;
    }
}

void igPsx2ParticleArray::releaseDefaults() {
    if (_ps2ParticleFormat != 0) {
        if (_bSynchronize) {
            long long sequence = _lSequence;
            if (sequence != 0) {
                p2WaitDmaSequence(1, sequence);
            }
        }
        Memory_FreeBuffer(_ps2ParticleFormat);
    }
    igParticleArray::releaseDefaults();
}

void igPsx2PointSpriteExt::setContext(igContext *context)
{
    igPointSpriteExt::setContext(context);
    _context_ = (igPsx2VisualContext *)context;
}

/* The p2 sprite size mode by the number of size coordinates, the second four for sprites with two texture corners. */
static const int g_spriteSizeModes[] = {2, 0, 1, 2, 5, 3, 4, 5};

void igPsx2PointSpriteExt::draw(int count, int first)
{
    int textureCoordCount;
    int sizeCoordCount;
    int mode;

    if (!(_vertexArray->_usageFlags & IG_GFX_USAGE_POINT_SPRITES)) {
        igPointSpriteExt::draw(count, first);
        return;
    }
    textureCoordCount = _vertexArray->getVertexFormat().getTextureCoordCount();
    sizeCoordCount = _vertexArray->getVertexFormat().getPointSpriteCoordCount();
    mode = g_spriteSizeModes[sizeCoordCount | ((textureCoordCount == 2) * 4)];
    if (mode != p2GetSpriteSizeMode()) {
        p2SetSpriteSizeMode(mode);
    }
    _context_->draw((IG_GFX_DRAW)DRAW_SPRITES, count, first);
}

void igPsx2PointSpriteExt::setSpriteSize(float size)
{
    _spriteSize = size;
    p2SetSpriteHalfSize(0.5f * size);
}

void igPsx2PointSpriteExt::beginSprites()
{
    _vertexArray = _context_->getVertexArray();
    if (!(_vertexArray->_usageFlags & IG_GFX_USAGE_POINT_SPRITES)) {
        igPointSpriteExt::beginSprites();
        return;
    }
    if (_spriteSizeSpace == IG_GFX_SPRITE_SIZE_SCREEN_COORDINATE) {
        igPointSpriteExt::beginSprites();
    }
    _inSpriteMode = true;
}

void igPsx2PointSpriteExt::endSprites()
{
    if (!(_vertexArray->_usageFlags & IG_GFX_USAGE_POINT_SPRITES)) {
        igPointSpriteExt::endSprites();
        return;
    }
    if (_spriteSizeSpace == IG_GFX_SPRITE_SIZE_SCREEN_COORDINATE) {
        igPointSpriteExt::endSprites();
    }
    _inSpriteMode = false;
}

int igPsx2PointSpriteExt::configureVertexArray(igVertexArray *vertexArray, const igVertexFormat &format, unsigned int maxNum, int usageFlags)
{
    _vertexArray = vertexArray;
    if (useHardwareSprites(format) == 0) {
        return igPointSpriteExt::configureVertexArray(vertexArray, format, maxNum, (usageFlags & ~IG_GFX_USAGE_POINT_SPRITES) | IG_GFX_USAGE_UPDATE_AFTER_DRAW);
    }
    igVertexFormat spriteFormat(format);
    if (format.getTextureCoordCount() == 1) {
        spriteFormat.setTextureCoordCount(2);
    }
    return vertexArray->configure(spriteFormat, maxNum, usageFlags | IG_GFX_USAGE_POINT_SPRITES, _context_);
}

int igPsx2PointSpriteExt::useHardwareSprites(const igVertexFormat &format) const
{
    return _spriteSizeSpace != IG_GFX_SPRITE_SIZE_SCREEN_COORDINATE;
}

void igPsx2PointSpriteExt::setPosition(unsigned int index, const igVec3f &position)
{
    if (_vertexArray->_usageFlags & IG_GFX_USAGE_POINT_SPRITES) {
        _vertexArray->setPosition(index, position);
        return;
    }
    igPointSpriteExt::setPosition(index, position);
}

void igPsx2PointSpriteExt::getPosition(unsigned int index, igVec3f &position) const
{
    if (_vertexArray->_usageFlags & IG_GFX_USAGE_POINT_SPRITES) {
        _vertexArray->getPosition(index, position);
        return;
    }
    igPointSpriteExt::getPosition(index, position);
}

void igPsx2PointSpriteExt::setColor(unsigned int index, unsigned int abgr)
{
    if (_vertexArray->_usageFlags & IG_GFX_USAGE_POINT_SPRITES) {
        _vertexArray->setColor(index, abgr);
        return;
    }
    igPointSpriteExt::setColor(index, abgr);
}

void igPsx2PointSpriteExt::setColor(unsigned int index, const igVec4f &rgba)
{
    if (_vertexArray->_usageFlags & IG_GFX_USAGE_POINT_SPRITES) {
        _vertexArray->setColor(index, rgba);
        return;
    }
    igPointSpriteExt::setColor(index, rgba);
}

unsigned int igPsx2PointSpriteExt::getColor(unsigned int index) const
{
    if (_vertexArray->_usageFlags & IG_GFX_USAGE_POINT_SPRITES) {
        return _vertexArray->getColor(index);
    }
    return igPointSpriteExt::getColor(index);
}

void igPsx2PointSpriteExt::getColor(unsigned int index, igVec4f &rgba) const
{
    if (_vertexArray->_usageFlags & IG_GFX_USAGE_POINT_SPRITES) {
        _vertexArray->getColor(index, rgba);
        return;
    }
    igPointSpriteExt::getColor(index, rgba);
}

void igPsx2PointSpriteExt::setTextureCoord(int which, unsigned int index, const igVec2f &coord)
{
    if (_vertexArray->_usageFlags & IG_GFX_USAGE_POINT_SPRITES) {
        igVec2f corner0;
        igVec2f corner1;

        _vertexArray->getTextureCoord(0, index, corner0);
        _vertexArray->getTextureCoord(1, index, corner1);
        if (which == 0) {
            corner1.vec[1] = coord.vec[1];
            corner0.vec[0] = coord.vec[0];
            _vertexArray->setTextureCoord(0, index, corner0);
            _vertexArray->setTextureCoord(1, index, corner1);
            return;
        }
        corner0.vec[1] = coord.vec[1];
        corner1.vec[0] = coord.vec[0];
        _vertexArray->setTextureCoord(0, index, corner0);
        _vertexArray->setTextureCoord(1, index, corner1);
        return;
    }
    igPointSpriteExt::setTextureCoord(which, index, coord);
}

void igPsx2PointSpriteExt::getTextureCoord(int which, unsigned int index, igVec2f &coord) const
{
    if (_vertexArray->_usageFlags & IG_GFX_USAGE_POINT_SPRITES) {
        _vertexArray->getTextureCoord(which, index, coord);
        return;
    }
    igPointSpriteExt::getTextureCoord(which, index, coord);
}

const igVec2f *igPsx2PointSpriteExt::getTextureCoord(int which, unsigned int index) const
{
    if (_vertexArray->_usageFlags & IG_GFX_USAGE_POINT_SPRITES) {
        return _vertexArray->getTextureCoord(which, index);
    }
    return igPointSpriteExt::getTextureCoord(which, index);
}

void igPsx2PointSpriteExt::setRadian(unsigned int index, float radian)
{
    if (_vertexArray->_usageFlags & IG_GFX_USAGE_POINT_SPRITES) {
        _vertexArray->setPointSpriteRadian(index, radian);
        return;
    }
    igPointSpriteExt::setRadian(index, radian);
}

float igPsx2PointSpriteExt::getRadian(unsigned int index) const
{
    if (_vertexArray->_usageFlags & IG_GFX_USAGE_POINT_SPRITES) {
        return _vertexArray->getPointSpriteRadian(index);
    }
    return igPointSpriteExt::getRadian(index);
}
}
}

