namespace Gap {
namespace Sg {

void igTransform::userConstruct(int flag)
{
    igGroup::userConstruct(flag);
    if (flag == 0) {
        setFlags(HAS_TRANSFORM, true);
    }
}

bool igTransform::isTransformable() const
{
    if (getParentCount() > 1) {
        return false;
    }
    if (_transformInput == 0) {
        return true;
    }
    return _transformInput->isTransformable();
}

void igTransform::transform(const igMatrix44f &matrix)
{
    if (_transformInput == 0) {
        _m.multiply(_m, matrix);
        return;
    }
    _transformInput->transform(matrix);
}

unsigned int igTransform::getInherantFlags()
{
    return HAS_TRANSFORM;
}

void igTransform::reset()
{
    if (_transformInput != 0) {
        _transformInput->reset();
        _m.makeIdentity();
    }
}
}
}
