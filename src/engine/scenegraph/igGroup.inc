namespace Gap {
namespace Sg {

/* A child's parent list names the group once for each place the child has in it. */
void igGroup::postFileRead()
{
    igNode::postFileRead();
    int childCount = getChildCount();
    for (int i = 0; i < childCount; i++) {
        igNode *child = _childList->get(i);
        if (child != 0) {
            int j;
            int places = 0;
            for (j = 0; j < childCount; j++) {
                if (_childList->get(j) == child) {
                    places++;
                }
            }
            int links = 0;
            int parentCount = child->_parentList->getCount();
            for (j = 0; j < parentCount; j++) {
                if (child->_parentList->get(j) == this) {
                    links++;
                }
            }
            for (j = links; j < places; j++) {
                child->addParent(this);
            }
            for (; places < links; places++) {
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

void igGroup::userRelease()
{
    unsigned int count = getChildCount();
    for (unsigned int i = 0; i < count; i++) {
        _childList->get(i)->removeParent(this);
    }
    igNode::userRelease();
}

igSmartPointer<igNode> igGroup::removeChild(int i)
{
    igNodeList *children = getChildList();
    int count = children != 0 ? children->getCount() : 0;
    if (i < count) {
        igSmartPointer<igNode> node(getChild(i));
        node->removeParent(this);
        _childList->remove(i);
        removeFlagsUp(node->getFlags());
        return node;
    }
    return 0;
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
    /* matching construct: the three locals on top, in this order; declared at first use they take other registers */
    int childFlags;
    int i;
    igNodeList *children;

    unsigned int notInherent = ~getInherantFlags();
    unsigned int mask = flagMask;
    flags = notInherent & (flags & mask);
    if (flags != 0) {
        children = _childList;
        childFlags = 0;
        for (i = 0; i < (children != 0 ? children->getCount() : 0); i++) {
            childFlags |= children->get(i)->getFlags();
        }
        unsigned int clear = notInherent & (mask & (flags & ~childFlags));
        if (clear != 0) {
            setFlags(clear, false);
            for (i = 0; i < getParentCount(); i++) {
                ((igGroup *)getParent(i))->removeFlagsUp(clear);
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
