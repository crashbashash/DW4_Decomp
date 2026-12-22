namespace Gap {
namespace Math {

void igPlane::igPlaneEmpty(igVolume *planeVol)
{

}

bool igPlane::igPlaneIsEmpty(const igVolume *planeVol)
{
    return false;
}

void igPlane::igPlaneGetCenter(const igVolume *planeVol, igVec3f &c)
{
    const igPlane *plane = (const igPlane *)planeVol;
    c.scale(plane->_offset, plane->_norm);
}

void igRay::make(const igVec3f &start, const igVec3f &end)
{
    _pos.set(start);
    _dir.subtract(end, start);
    _len = _dir.length();
    if (IGMINVALUE < _len) {
        _dir.scale(1.0f / _len);
    }
}

void igRay::transform(const igMatrix44f &mat)
{
    igVec3f end;

    getEndPoint(end);
    Vec3f_TransformProjective(_pos.vec, _pos.vec, mat.m);
    Vec3f_TransformProjective(end.vec, end.vec, mat.m);
    _dir.subtract(end, _pos);
    _len = _dir.normalize();
}
}
}

