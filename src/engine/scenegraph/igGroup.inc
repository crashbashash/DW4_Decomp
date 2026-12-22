namespace Gap {
namespace Sg {

void igGroup::userPostLoad()
{
    igNode::userPostLoad();
    int n = getChildCount();
    for (int i = 0; i < n; i++) {
        igNode *child = _childList->get(i);
        if (child != 0) {
            int j;
            int have = 0;
            for (j = 0; j < n; j++) {
                if (_childList->get(j) == child) {
                    have++;
                }
            }
            int want = 0;
            int parentCount = child->_parentList->getCount();
            for (j = 0; j < parentCount; j++) {
                if (child->_parentList->get(j) == this) {
                    want++;
                }
            }
            for (j = want; j < have; j++) {
                child->addParent(this);
            }
            for (; have < want; have++) {
                child->removeParent(this);
            }
        }
    }
}

int igGroup::appendChild(igNode *child)
{
    int index = getChildCount();
    if (insertChild(index, child)) {
        return index + 1;
    }
    return -1;
}

bool igGroup::insertChild(int i, igNode *child)
{
    if (child == 0) {
        return false;
    }
    if (child->addParent(this)) {
        _childList->insert(i, child);
        propagateFlagsUp(child->getFlags());
        return true;
    }
    return false;
}

void igGroup::userDestruct()
{
    unsigned int count = getChildCount();
    for (unsigned int i = 0; i < count; i++) {
        _childList->get(i)->removeParent(this);
    }
    igNode::userDestruct();
}

igSmartPointer<igNode> igGroup::removeChild(int i)
{
    igNodeList *children = getChildList();
    int count = children != 0 ? children->getCount() : 0;
    if (i < count) {
        igSmartPointer<igNode> node(getChild(i), kRetainReference);
        node->removeParent(this);
        igNodeList *list = _childList;
        igObject::release(list->get(i));
        List_RemoveWordAt((igDataList *)list, i);
        ((igNode **)list->_data)[list->_count] = 0;
        removeFlagsUp(node->getFlags());
        return node;
    }
    return igSmartPointer<igNode>(0, kRetainReference);
}

int igGroup::removeChild(igNode *child)
{
    unsigned int count = getChildCount();
    unsigned int i;
    bool found = false;
    for (i = 0; i < count; i++) {
        if (_childList->get(i) == child) {
            found = true;
            break;
        }
    }
    if (found) {
        removeChild((int)i);
        return i;
    }
    return -1;
}

void igGroup::removeFlagsUp(unsigned int flags)
{
    /* matching construct: the order of the declarations, and the parameter reused as the parent counter; with loop
     * variables of their own and locals declared at first use, notInherent takes t1 for a2 */
    int childFlags;
    int i;
    igNodeList *children;
    unsigned int notInherent;
    unsigned int mask;
    unsigned int clear;

    notInherent = ~getInherantFlags();
    mask = flagMask;
    flags = notInherent & (flags & mask);
    if (flags != 0) {
        children = _childList;
        childFlags = 0;
        i = 0;
        while (i < (children != 0 ? children->getCount() : 0)) {
            childFlags |= children->get(i)->getFlags();
            i++;
        }
        clear = notInherent & (mask & (flags & ~childFlags));
        if (clear != 0) {
            setFlags(clear, false);
            flags = 0;
            while ((int)flags < getParentCount()) {
                ((igGroup *)getParent(flags))->removeFlagsUp(clear);
                flags++;
            }
        }
    }
}

bool igGroup::isTransformable() const
{
    if (getParentCount() > 1) {
        return false;
    }
    unsigned int count = getChildCount();
    for (unsigned int i = 0; i < count; i++) {
        if (!_childList->get(i)->isTransformable()) {
            return false;
        }
    }
    return true;
}

void igGroup::transform(const igMatrix44f &matrix)
{
    unsigned int count = getChildCount();
    for (unsigned int i = 0; i < count; i++) {
        _childList->get(i)->transform(matrix);
    }
}
}
}
