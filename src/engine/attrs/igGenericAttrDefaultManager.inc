namespace Gap {
namespace Attrs {

igSmartPointer<igAttr> igGenericAttrDefaultManager::createDefaultAttr(igMetaObject *meta, int unitID) const
{
    meta->isOfType(igAttr::getClassMeta());
    return meta->createInstanceRef();
}
}
}
