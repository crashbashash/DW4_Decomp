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
        return _parentList->removeByValue(parent) == g_resultSuccess;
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
void igNode::userRelease()
{
    igNamedObject::userRelease();
}

void igNode::userInstantiate(bool fromPersistentObject)
{
    igNamedObject::userInstantiate(fromPersistentObject);
    if (!fromPersistentObject) {
        setFlags(getInherantFlags(), true);
    }
}

unsigned int igNode::getInherantFlags()
{
    return 0;
}

void igNode::insertGroupAbove(igGroup *groupToInsert)
{
    igSmartPointer<igNode> held = this;
    for (int i = getParentCount() - 1; i >= 0; i--) {
        igGroup *parent = (igGroup *)getParent(i);
        parent->insertChild(parent->getChild(this), groupToInsert);
        parent->removeChild(this);
    }
    groupToInsert->appendChild(this);
}

void igNode::userResetFields(bool resetPersistent)
{
    igNamedObject::userResetFields(resetPersistent);
    _handle = getMeta()->_id;
}

void igNode::postFileRead()
{
    igNamedObject::postFileRead();
    _handle = getMeta()->_id;
}
}
}

igSmartPointer<igObject> *igSmartPointer_igSceneInfo_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}
