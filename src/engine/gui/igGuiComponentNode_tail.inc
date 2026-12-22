namespace Gap {
namespace Gui {

void igGuiComponentNode::resetFields(int persistent)
{
    igNode::resetFields(persistent);
    igSmartPointer<igAABox> box = igAABox::_instantiateRefFromPool(getMemoryPool());
    box->extendBy(igVec3f(0.0f, 0.0f, 0.0f));
    _bound = box;
}

int igMousePosObserver::hitFunction(igTraversal *traversal, igNode *node, igHit *hit)
{
    if (g_activeMousePosObserver)
        g_activeMousePosObserver->hit(hit);
    return 0;
}
}
}

