namespace Gap {
namespace Gfx {

void igPsx2PointSpriteExt::setContext(igContext *context)
{
    igPointSpriteExt::setContext(context);
    _context_ = (igPsx2VisualContext *)context;
}

/* The p2 sprite size mode by the number of size coordinates, the second four for sprites with two texture corners. */
static const int g_spriteSizeModes[] = {
    P2_SPRITE_SIZE_GLOBAL, P2_SPRITE_SIZE_ONE, P2_SPRITE_SIZE_XY, P2_SPRITE_SIZE_GLOBAL,
    P2_SPRITE_SIZE_GLOBAL_TEXTURED, P2_SPRITE_SIZE_ONE_TEXTURED, P2_SPRITE_SIZE_XY_TEXTURED, P2_SPRITE_SIZE_GLOBAL_TEXTURED
};

void igPsx2PointSpriteExt::draw(int count, int first)
{
    if (!(_vertexArray->_usageFlags & IG_GFX_USAGE_POINT_SPRITES)) {
        igPointSpriteExt::draw(count, first);
        return;
    }
    int textureCoordCount = _vertexArray->getVertexFormat().getTextureCoordCount();
    int sizeCoordCount = _vertexArray->getVertexFormat().getPointSpriteCoordCount();
    int mode = g_spriteSizeModes[sizeCoordCount | ((textureCoordCount == 2) * 4)];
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
    if (!useHardwareSprites(format)) {
        return igPointSpriteExt::configureVertexArray(vertexArray, format, maxNum, (usageFlags & ~IG_GFX_USAGE_POINT_SPRITES) | IG_GFX_USAGE_UPDATE_AFTER_DRAW);
    }
    igVertexFormat spriteFormat(format);
    if (format.getTextureCoordCount() == 1) {
        spriteFormat.setTextureCoordCount(2);
    }
    return vertexArray->configure(spriteFormat, maxNum, usageFlags | IG_GFX_USAGE_POINT_SPRITES, _context_);
}

bool igPsx2PointSpriteExt::useHardwareSprites(const igVertexFormat &format) const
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
