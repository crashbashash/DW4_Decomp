namespace Gap {
namespace Sg {

/* Moves the joint to a time, gives its blending matrix the matrix it then stands at, and does the same for the joints
 * below it; any other child is traversed with that matrix pushed. */
void igJoint::traverseJoint(igCommonTraversal *traversal, const igMatrix44f &combinedTransform, long long time)
{
    update(time);
    igMatrix44f world;
    igMatrix44f_Multiply(world.m, _m.m, combinedTransform.m);
    igMatrix44f_Multiply(_blendingMatrix->getMatrix()->m, _inverseOriginalTransform.m, world.m);
    const int count = getChildCount();
    for (int i = 0; i < count; i++) {
        igNode *child = getChild(i);
        if (Gap::Sg::igJoint::getClassMeta() == child->getMeta()) {
            ((igJoint *)child)->traverseJoint(traversal, world, time);
        } else {
            igModelViewMatrixAttr *attr = traversal->_matrixPool->allocate();
            attr->setMatrix(world);
            igAttrStackManager *manager = traversal->_attrStack;
            manager->pushAttr(attr);
            traversal->dispatch(child);
            manager->popAttr(attr);
        }
    }
}
}
}
