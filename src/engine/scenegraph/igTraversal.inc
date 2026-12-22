namespace Gap {
namespace Sg {

igTraversalFunctionList *igTraversal::travProcs;

void igTraversal::registerClass(igMetaObject *meta)
{
    _registerClass(travProcs, meta);
}

void igTraversal::_registerClass(igTraversalFunctionList *tpl, igMetaObject *meta)
{
    if (meta->isOfType(igNode::getClassTypeSafe())) {
        if (meta->isOfType(igGroup::getClassTypeSafe())) {
            _setFunction(tpl, meta, igTraverseGroup);
            return;
        }
        _setFunction(tpl, meta, igTraverseNode);
    }
}

void igTraversal::userInstantiate(bool fromPersistentObject)
{
    igObject::userInstantiate(fromPersistentObject);
    if (!fromPersistentObject) {
        cacheTravProcs();
    }
}
}
}

bool g_useScratchPadForTraversal;

namespace Gap {
namespace Sg {

void igTraversal::userRegister()
{
    travProcs = igTraversalFunctionList::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    ArkCore->getRegistry()->getValue(igRegistry::SECTION_SG, "useScratchPadForTraversal", g_useScratchPadForTraversal, g_useScratchPadForTraversal, 1);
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

/* Traverses {root} between the pre- and post-traversal hooks. With useScratchPadForTraversal set, the
 * outermost traversal runs on a stack at the top of the scratchpad and restores the caller's stack after. */
void igTraversal::apply(igNode *root)
{
    static igNode *activeRoot;
    static long long callerStack;
    if (g_useScratchPadForTraversal) {
        static int depth;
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

/* Enters a class's function in the list `tpl` of a kind of traversal, at the class's node handle. A class gets its handle, the
 * same for all lists, the first time it is entered. Only classes of nodes have one. */
void igTraversal::_setFunction(igTraversalFunctionList *tpl, igMetaObject *meta, igTraversalFunction *func)
{
    if (meta->isOfType(igNode::getClassMeta())) {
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
        igNode *const *end = child + children->getCount();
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
