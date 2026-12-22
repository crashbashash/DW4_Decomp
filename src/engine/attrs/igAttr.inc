namespace Gap {
namespace Attrs {

void igAttr::userRegister()
{
}

void igAttr::setUnitID(short id)
{
    _cachedUnitID = id;
}

void igAttr::postFileRead()
{
    igObject::postFileRead();
    _cachedUnitID = 0;
    _cachedAttrIndex = (short)getMeta()->_id;
}

void igAttr::userResetFields(bool resetPersistent)
{
    igObject::userResetFields(resetPersistent);
    _cachedAttrIndex = (short)getMeta()->_id;
}

void igAttr::registerClass(igMetaObject *meta)
{
    if (meta->isOfType(getClassTypeSafe()) && !meta->_abstractState) {
        short index = _gNextAttrIndex;

        _gNextAttrIndex = index + 1;
        meta->_id = index;
    }
}
}
}
