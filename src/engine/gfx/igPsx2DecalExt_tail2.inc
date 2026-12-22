namespace Gap {
namespace Gfx {

void igPsx2DecalExt::setContext(igContext *context)
{
    _context = (igPsx2VisualContext *)context;
}

void igPsx2DecalExt::setDecalOffset(unsigned int offset)
{
    _decalOffset = offset;
    p2SetDepthBias(offset * _offsetUnits);
}
}
}

