namespace Gap {
namespace Gfx {

int igVisualContextCapabilityManager::getCapability(IG_GFX_CAPABILITY which) const
{
    int result = 0;

    if (_visualContext != 0) {
        result = _visualContext->getCapability(which);
    }
    return result;
}
}
}
