namespace Gap {
namespace Attrs {

void igGeometryAttr::synchronizeDefault(igVisualContext *vc)
{

}

bool igGeometryAttr::intersectRay(const igRay *ray, igVec3f &intersectPoint, igVec3f &norm, igRay::ISET_SIDES whichFaces)
{
    int primIndex = -1;
    int polyIndex = -1;
    return intersectRay(ray, intersectPoint, norm, primIndex, polyIndex, whichFaces, false);
}

void igGeometryAttr::reset()
{
    if (_vertexArray != 0) {
        _vertexArray->reset();
    }
    if (_indexArray != 0) {
        _indexArray->reset();
    }
}

unsigned int igGeometryAttr::getPrimitiveLength(unsigned int i) const
{
    if (_primLengths != 0) {
        return _primLengths->get(i);
    }
    return 0;
}
}
}
