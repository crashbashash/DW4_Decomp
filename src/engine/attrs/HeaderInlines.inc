namespace Gap {
namespace Attrs {

void igDisplayListAttr::synchronizeDefault(igVisualContext *vc)
{
}

void igParticleAttr::reset() {
    if (_particleArray != 0) {
        _particleArray->releaseContext();
    }
}

void igDisplayListAttr::reset()
{
    _contents->_count = 0;
}
}
}
