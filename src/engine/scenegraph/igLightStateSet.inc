namespace Gap {
namespace Sg {

void igLightStateSet::userInstantiate(bool fromPersistentObject) {
    igNode::userInstantiate(fromPersistentObject);
}

void igLightStateSet::reset() {
    unsigned int count = _lightEnables->getCount();
    for (unsigned int i = 0; i < count; i++)
        _lightEnables->get(i)->reset();
}
}
}
