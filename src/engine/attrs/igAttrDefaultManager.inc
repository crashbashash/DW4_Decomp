namespace Gap {
namespace Attrs {

igSmartPointer<igAttr> igAttrDefaultManager::getSharedDefaultAttr(igMetaObject *meta, int unitID) const
{
    igSmartPointer<igAttr> created = createDefaultAttr(meta, unitID);
    igSmartPointer<igAttr> shared = igAttrPool::getStaticAttrPool()->getSharedAttr(created);
    return shared;
}
}
}
