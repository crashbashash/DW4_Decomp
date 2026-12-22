namespace Gap {
namespace Sg {

unsigned int igLightSet::getInherantFlags()
{
    return HAS_LIGHT;
}

void igLightSet::userConstruct(int flag)
{
    igNode::userConstruct(flag);
    if (flag == 0)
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
    igVec4f position;
    igVec4f direction;
    unsigned int count = _lights->getCount();
    for (unsigned int i = 0; i < count; i++) {
        igLightAttr *light = _lights->get(i);
        ((igVec3f *)&position)->transformPoint(*(igVec3f *)((char *)light + igLightAttr::k_position->_offset), matrix);
        light->setPosition(*(igVec3f *)&position);
        ((igVec3f *)&direction)->transformVector(*(igVec3f *)((char *)light + igLightAttr::k_direction->_offset), matrix);
        light->setDirection(*(igVec3f *)&direction);
    }
}
}
}
