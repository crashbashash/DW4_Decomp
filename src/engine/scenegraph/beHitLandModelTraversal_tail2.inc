namespace Gap {
namespace Sg {

void igIntersectTraversal::userRegister() {
    travProcs = igTraversalFunctionList::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
}

void igIntersectTraversal::userUnregister() {
    igObject::release(travProcs);
}

void igIntersectTraversal::_registerClass(igTraversalFunctionList *tpl, igMetaObject *meta)
{
    igTraversal::_registerClass(tpl, meta);
    if (igMetaObject_IsOfType(meta, igNode::getClassTypeSafe())) {
        if (igMetaObject_IsOfType(meta, igGeometry::getClassTypeSafe())) {
            _setFunction(tpl, meta, (igTraversalFunction *)igIntersectTraversal_TraverseGeometry);
            return;
        }
        if (igMetaObject_IsOfType(meta, igTransform::getClassTypeSafe())) {
            _setFunction(tpl, meta, (igTraversalFunction *)igIntersectTraversal_TraverseTransform);
            return;
        }
        if (igMetaObject_IsOfType(meta, igGroup::getClassTypeSafe())) {
            _setFunction(tpl, meta, (igTraversalFunction *)igIntersectTraversal_TraverseGroup);
            return;
        }
        _setFunction(tpl, meta, (igTraversalFunction *)igIntersectTraversal_TraverseNode);
    }
}

void igIntersectTraversal::resetFields(int flags) {
    igObject::resetFields(flags);
    _volumes = Gap::Math::igVolume::getRegisteredVolumesCopy(getMemoryPool());
    reset();
}

void igIntersectTraversal::reset()
{
    _matStack->reset();
    _matStack->push(g_matrix44Identity);
    _nodeStack->removeAll();
}

void igIntersectTraversal::begin(igNode *root)
{
    igTraversal::begin(root);
}

void igIntersectTraversal::end(igNode *root)
{
    igTraversal::end(root);
}
}
}

