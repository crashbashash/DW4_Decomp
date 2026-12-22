namespace Gap {
namespace Gfx {

float igParticleArray::getCurrentTime() {
    return _currentTime;
}

float igParticleArray::getLifeStart() {
    return _particleLifeStart;
}

void igPsx2VisualContext::setNativeWindowHandle(void *pHandle) {

}

void *igPsx2VisualContext::getNativeWindowHandle() const {
    return 0;
}

void igPsx2VisualContext::setNativeDeviceHandle(void *pHandle) {

}

void *igPsx2VisualContext::getNativeDeviceHandle() const {
    return 0;
}

void igPsx2VisualContext::setNativeRenderContextHandle(void *pHandle) {

}

void *igPsx2VisualContext::getNativeRenderContextHandle() const {
    return 0;
}

void igPsx2VisualContext::setNativeVisualInfo(void *pInfo) {

}

void *igPsx2VisualContext::getNativeVisualInfo() const {
    return 0;
}

bool igPsx2VisualContext::getMaterialSpecularState() const {
    return _materialSpecularState;
}

void igPsx2VisualContext::getTextureInfo(int handle, int &width, int &height, int &format, int &source, unsigned int &textureMode) const {

}

bool igPsx2VisualContext::getTextureMatrixState(int stage) const {
    return _textureMatrixState != 0;
}

void igParticleArray::setLifeStart(float time) {
    _particleLifeStart = time;
}

void igParticleArray::setLifeEnd(float time) {
    _particleLifeEnd = time;
}

void igParticleArray::setTimeControlState(IG_GFX_PARTICLE_ARRAY_LIFE_CONTROL state) {
    _timeControlState = state;
}
}
}
