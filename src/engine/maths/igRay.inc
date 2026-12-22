namespace Gap {
namespace Math {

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
