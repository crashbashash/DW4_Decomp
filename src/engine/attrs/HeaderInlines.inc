namespace Gap {
namespace Attrs {

void igDisplayListAttr::synchronizeDefault(igVisualContext *vc)
{

}
}
}

namespace Gap {
namespace Attrs {

void igParticleAttr::reset() {
    if (_particleArray != 0) {
        _particleArray->releaseContext();
    }
}
}
}

namespace Gap {
namespace Attrs {

void igDisplayListAttr::reset()
{
    _contents->_count = 0;
}
}
}

