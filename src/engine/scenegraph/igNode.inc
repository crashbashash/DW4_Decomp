namespace Gap {
namespace Sg {

int igNode::getParentCount() const
{
    if (_parentList != 0) {
        return _parentList->getCount();
    }
    return 0;
}

igNode *igNode::getParent(int i) const
{
    return _parentList->get(i);
}

bool igNode::addParent(igNode *parent)
{
    if (_parentList != 0) {
        _parentList->append(parent);
    }
    return true;
}

bool igNode::removeParent(igNode *parent)
{
    if (_parentList != 0) {
        /* matching construct: variant sweep — the find's key is a local of this block, whose stack slot retail has */
        igNode *node = parent;
        igResult result = _parentList->igNonRefCountedObjectList::removeByValue((igObject *const &)node);
        return result == g_resultSuccess;
    }
    return false;
}

void igNode::propagateFlagsUp(unsigned int flags)
{
    flags = flags & flagMask;
    if (flags != (flags & _flags)) {
        _flags = _flags | flags;
        for (int i = 0; i < getParentCount(); i++) {
            getParent(i)->propagateFlagsUp(_flags);
        }
    }
}

/* Third copy of the slot 8 forwarder. */
void igNode::userDestruct()
{
    igNamedObject::userDestruct();
}

void igNode::userConstruct(int flag)
{
    igNamedObject::userConstruct(flag);
    if (flag == 0) {
        setFlags(getInherantFlags(), true);
    }
}

unsigned int igNode::getInherantFlags()
{
    return 0;
}

/* matching construct: igNodeRef's retain and release written over the held slot — retail reads the pointer back
 * from the slot for the null test, the increment and again after the decrement, which igSmartPointer's inlined
 * ref/release (a register copy of the pointer) does not. */
static inline void retainHeld(int *slot)
{
    ::igNode *node = (::igNode *)*slot;
    if (node != 0) {
        node->_refCount = node->_refCount + 1;
    }
}

static inline void releaseHeld(int *slot)
{
    if (*slot != 0) {
        ((::igNode *)*slot)->_refCount = ((::igNode *)*slot)->_refCount - 1;
        if ((((::igNode *)*slot)->_refCount & 0x7fffff) == 0) {
            igObject_Destroy((::igObject *)*slot);
        }
    }
}

void igNode::insertGroupAbove(igGroup *groupToInsert)
{
    ::igNode *held = (::igNode *)this;
    retainHeld((int *)&held);
    for (int i = getParentCount() - 1; i >= 0; i--) {
        igGroup *parent = (igGroup *)getParent(i);
        parent->insertChild(parent->getChild(this), groupToInsert);
        parent->removeChild(this);
    }
    groupToInsert->appendChild(this);
    releaseHeld((int *)&held);
}

void igNode::resetFields(int flag)
{
    igNamedObject::resetFields(flag);
    _handle = getMeta()->_id;
}

void igNode::userPostLoad()
{
    igNamedObject::userPostLoad();
    _handle = getMeta()->_id;
}
}
}

igSmartPointer<igObject> *igSmartPointer_igInfoList_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

igSmartPointer<igObject> *igSmartPointer_igSceneInfo_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

igSmartPointer<igObject> *igSmartPointer_igDirectory_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}
