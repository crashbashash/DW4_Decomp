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
            _setFunction(tpl, meta, igTraverseGroup);
            return;
        }
        _setFunction(tpl, meta, igTraverseNode);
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

IG_TRAVERSAL_RETURN igTraversal::dispatch(igObject *node)
{
    if (_nodeSelectProcEnabled) {
        IG_TRAVERSAL_SELECT_NODE_RETURN selected = _nodeSelectProc(this, (igNode *)node);
        if (selected != IG_SELECT_NODE_TRAVERSE) {
            if (selected == IG_SELECT_NODE_PASS_THROUGH) {
                if (node->getMeta() != igNode::getClassMeta()) {
                    IG_TRAVERSAL_RETURN result;
                    if (igTraverseGroup(this, node) == IG_TRAVERSAL_STOP) {
                        result = IG_TRAVERSAL_STOP;
                    } else {
                        result = IG_TRAVERSAL_CONTINUE;
                    }
                    return result;
                }
            } else {
                return IG_TRAVERSAL_CONTINUE;
            }
        }
    }
    return _travProcs->get(((igNode *)node)->_handle)(this, node);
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

IG_TRAVERSAL_RETURN igTraverseNode(igTraversal *traversal, igObject *object) {
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igTraverseGroup(igTraversal *traversal, igObject *object) {
    igNode *node = (igNode *)object;
    igNodeList *children = ((igGroup *)node)->_childList;
    if (children != 0) {
        igNode *const *child = children->getArray();
        igNode *const *end = child + children->_count;
        for (; child < end; child++) {
            IG_TRAVERSAL_RETURN result = traversal->dispatch(*child);
            if (result == IG_TRAVERSAL_PRUNE) return IG_TRAVERSAL_CONTINUE;
            if (result == IG_TRAVERSAL_STOP) return IG_TRAVERSAL_STOP;
        }
    }
    return IG_TRAVERSAL_CONTINUE;
}
}
}
