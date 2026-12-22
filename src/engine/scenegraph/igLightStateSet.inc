namespace Gap {
namespace Sg {

void igLightStateSet::userConstruct(int flag) {
    igNode_userConstruct((void * *)(void * *)this, flag);
}

void igLightStateSet::reset() {
    unsigned int count = _lightEnables->getCount();
    for (unsigned int i = 0; i < count; i++)
        _lightEnables->get(i)->reset();
}
}
}
