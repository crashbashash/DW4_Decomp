namespace Gap {
namespace Sg {

unsigned int igLightSet::getInherantFlags()
{
    return HAS_LIGHT;
}

void igLightSet::userInstantiate(bool fromPersistentObject)
{
    igNode::userInstantiate(fromPersistentObject);
    if (!fromPersistentObject)
        setFlags(HAS_LIGHT, true);
}

void igLightSet::reset()
{
    unsigned int count = _lights->getCount();
    for (unsigned int i = 0; i < count; i++)
        _lights->get(i)->reset();
}

void igLightSet::transform(const igMatrix44f &matrix)
{
    unsigned int count = _lights->getCount();
    for (unsigned int i = 0; i < count; i++) {
        igLightAttr *light = _lights->get(i);
        igVec3f position;
        position.transformPoint(light->getPosition(), matrix);
        light->setPosition(position);
        igVec3f direction;
        direction.transformVector(light->getDirection(), matrix);
        light->setDirection(direction);
    }
}
}
}
