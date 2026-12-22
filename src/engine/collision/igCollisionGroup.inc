namespace Gap {
namespace Collision {

void igCollisionGroup::resetPositions()
{
    _time = -1.0f;
    igSphere *sphere = (igSphere *)_bound.get();
    _position = sphere->_center;
    _lastPosition = sphere->_center;
    _collisionPosition = sphere->_center;
    _radius = sphere->_radius;
}
}
}
