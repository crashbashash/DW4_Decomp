namespace Gap {
namespace Sg {

void igSwitch::activateChild(unsigned int index)
{
    _childMask->setBit(index);
}

void igSwitch::activateAllChildren()
{
    _childMask->setAll();
}

void igSwitch::deactivateChild(unsigned int index)
{
    _childMask->clearBit(index);
}

void igSwitch::deactivateAllChildren()
{
    _childMask->clearAll();
}

int igSwitch::appendChild(igNode *child)
{
    int index = igGroup::appendChild(child);
    _childMask->setBitCount(getChildCount());
    return index;
}

bool igSwitch::insertChild(int index, igNode *child)
{
    bool inserted = igGroup::insertChild(index, child);
    _childMask->setBitCount(getChildCount());
    return inserted;
}

igNode *igSwitch::removeChild(int index)
{
    igNode *removed = igGroup::removeChild(index).p;
    _childMask->setBitCount(getChildCount());
    return removed;
}
}
}
