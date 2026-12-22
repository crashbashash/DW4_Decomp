namespace Gap {
namespace Sg {

void igTraversal::registerClass(igMetaObject *meta)
{
    _registerClass(travProcs, meta);
}

void igTraversal::_registerClass(igTraversalFunctionList *tpl, igMetaObject *meta)
{
    if (igMetaObject_IsOfType(meta, Gap::Sg::igNode::getClassTypeSafe()) != 0) {
        if (igMetaObject_IsOfType(meta, Gap::Sg::igGroup::getClassTypeSafe()) != 0) {
            _setFunction(tpl, meta, (igTraversalFunction *)igTraversal_TraverseChildren);
            return;
        }
        _setFunction(tpl, meta, (igTraversalFunction *)igTraversal_TraverseLeaf);
    }
}

void igTraversal::userConstruct(int flag)
{
    igObject::userConstruct(flag);
    if (flag == 0) {
        cacheTravProcs();
    }
}
}
}

unsigned char g_useScratchPadForTraversal;

namespace Gap {
namespace Sg {

void igTraversal::userRegister()
{
    travProcs = igTraversalFunctionList::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    ((Gap::Core::igRegistry *)g_objectSystem->configRegistry)->getValue(7, "useScratchPadForTraversal", g_useScratchPadForTraversal, g_useScratchPadForTraversal, 1);
}

void igTraversal::userUnregister()
{
    igObject::release(travProcs);
}

int igTraversal::dispatch(igObject *node)
{
    if (_nodeSelectProcEnabled) {
        int selected = _nodeSelectProc((::igTraversal *)this, (::igNode *)node);
        if (selected != 0) {
            if (selected == 2) {
                igMetaObject *nodeMeta = Gap::Sg::igNode::getClassMeta(); /* matching construct: MWCC — igNode's meta is read before getMeta() */
                if (node->getMeta() != nodeMeta) {
                    int result;
                    if (igTraversal_TraverseChildren(this, (igNode *)node) == 2) {
                        result = 2;
                    } else {
                        result = 0;
                    }
                    return result;
                }
            } else {
                return 0;
            }
        }
    }
    return _travProcs->get(((::igNode *)node)->_handle)((::igTraversal *)this, (::igObject *)node);
}

void igTraversal::begin(igNode *root)
{
}

void igTraversal::end(igNode *root)
{
}

/* Traverses {node} between the pre- and post-traversal hooks. With useScratchPadForTraversal set, the
 * outermost traversal runs on a stack at the top of the scratchpad and restores the caller's stack after. */
void igTraversal::apply(igNode *root)
{
    static int depth;
    static long long callerStack;
    static igNode *activeRoot;
    if (g_useScratchPadForTraversal) {
        activeRoot = root;
        if (depth == 0) {
            long long *savedStack = &callerStack;
            unsigned int scratchPadTop = 0x70003fe0;
            __asm__("sd $sp, 0(%0)\n\tmove $sp, %1" : : "r"(savedStack), "r"(scratchPadTop));
        }
        depth = depth + 1;
        begin(root);
        dispatch(activeRoot);
        end(activeRoot);
        depth = depth - 1;
        if (depth == 0) {
            __asm__("ld $sp, 0(%0)" : : "r"(&callerStack));
        }
    } else {
        begin(root);
        dispatch((igObject *)root);
        end(root);
    }
}

void igTraversal::_setFunction(igTraversalFunctionList *tpl, igMetaObject *meta, igTraversalFunction *func)
{
    if (igMetaObject_IsOfType(meta, Gap::Sg::igNode::getClassMeta()) != 0) {
        int handle = getNodeHandle(meta);
        if (handle < 0) {
            handle = tpl->getCount();
            setNodeHandle(meta, handle);
        }
        if (handle >= tpl->getCount()) {
            tpl->setCount(handle + 1);
        }
        tpl->set(handle, func);
    }
}
}
}

int igTraversal_TraverseLeaf(void) {
    return 0;
}

int igTraversal_TraverseChildren(Gap::Sg::igTraversal *traversal, Gap::Sg::igNode *node) {
    Gap::Sg::igNodeList *children = ((Gap::Sg::igGroup *)node)->_childList;
    if (children != 0) {
        Gap::Sg::igNode *const *child = children->getArray();
        Gap::Sg::igNode *const *end = child + children->_count;
        for (; child < end; child++) {
            int result = traversal->dispatch(*child);
            if (result == 1) return 0;
            if (result == 2) return 2;
        }
    }
    return 0;
}
