namespace Gap {
namespace Gfx {

void igParticleArray::setPrimLengthArray(igPrimLengthArray *lengthArray, int num, int offset) {
    _primLengthArray = lengthArray;
    _primLengthArrayNum = num;
    _primLengthArrayOffset = offset;
}

igParticleFormat *igParticleArray::getParticleFormat() {
    return _particleFormat;
}

unsigned int igParticleArray::getMaxNum() {
    return _maxNum;
}

void igParticleArray::releaseDefaults() {
    if (_particleArray != 0) {
        Memory_FreeBuffer(_particleArray);
    }
    _particleArray = 0;
    if (_pointSpriteInterface != 0 && _pointSpriteInterface->_vertexArray == _internalVertexArray) {
        _pointSpriteInterface->setVertexArray(0);
    }
}
}
}

