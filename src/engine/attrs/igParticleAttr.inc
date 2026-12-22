namespace Gap {
namespace Attrs {

void igParticleAttr::apply(igVisualContext *vc) {
    int status;
    if (_bUseCurrentTime) {
        if (_startTime == -1) {
            _startTime = vc->_renderingTime;
        }
        long long elapsed = vc->_renderingTime - _startTime;
        float fraction = __floatdisf(__moddi3(elapsed, 1000000000)) / (float)1000000000;
        float seconds = __floatdisf(__divdi3(elapsed, 1000000000));
        _time = seconds + fraction;
    }
    _particleArray->update(_particleNum, _particleOffset, &status, _time + _offset);
    if (status == 0) {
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
}

namespace Gfx {

float igParticleArray::getLifeEnd() {
    return _particleLifeEnd;
}
}

namespace Attrs {

void igParticleAttr::synchronizeDefault(igVisualContext *vc)
{

}
}
}
