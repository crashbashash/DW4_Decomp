namespace Gap {
namespace Attrs {

void igParticleAttr::apply(igVisualContext *vc) {
    if (_bUseCurrentTime) {
        if (_startTime == -1) {
            _startTime = vc->_renderingTime;
        }
        long long elapsed = vc->_renderingTime - _startTime;
        float fraction = (float)(elapsed % 1000000000) / 1000000000.0f;
        float seconds = (float)(elapsed / 1000000000);
        _time = seconds + fraction;
    }
    int status;
    _particleArray->update(_particleNum, _particleOffset, &status, _time + _offset);
    if (status == IG_GFX_PARTICLE_ARRAY_ACTIVE) {
        _particleArray->draw();
    }
}

void igParticleAttr::setParticleArray(igParticleArray *particleArray, int particleNum, int particleOffset) {
    _particleArray = particleArray;
    _particleOffset = particleOffset;
    _particleNum = particleNum;
}

/* Whether the particles still live at the time last applied. */
bool igParticleAttr::isAlive() {
    return _particleArray->getLifeEnd() >= _time;
}

void igParticleAttr::synchronizeDefault(igVisualContext *vc)
{
}
}
}
