namespace Gap {
namespace Collision {

void igCollisionCell::addStaticGroup(igCollisionGroup *group)
{
    _objects->insert(_staticCount, group);
    _staticCount++;
}
}
}
