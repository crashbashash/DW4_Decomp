namespace Gap {
namespace Gui {

void igGuiComponentNode::userResetFields(bool resetPersistent)
{
    igNode::userResetFields(resetPersistent);
    igSmartPointer<igAABox> box = igAABox::_instantiateRefFromPool(getMemoryPool());
    box->extendBy(igVec3f(0.0f, 0.0f, 0.0f));
    _bound = box;
}
}
}
