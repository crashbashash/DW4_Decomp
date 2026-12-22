namespace Gap {
namespace Attrs {

/* Registers nothing in this build. */
void igAttr::userRegister()
{
}

void igAttr::setUnitID(short id)
{
    _cachedUnitID = id;
}

void igAttr::userPostLoad()
{
    igObject::userPostLoad();
    _cachedUnitID = 0;
    _cachedAttrIndex = (short)getMeta()->_id;
}

void igAttr::resetFields(int flag)
{
    igObject::resetFields(flag);
    _cachedAttrIndex = (short)getMeta()->_id;
}

void igAttr::registerClass(igMetaObject *meta)
{
    if (igMetaObject_IsOfType(meta, getClassTypeSafe()) && !meta->_abstractState) {
        short index = _gNextAttrIndex;

        _gNextAttrIndex = index + 1;
        meta->_id = index;
    }
}
}
}
