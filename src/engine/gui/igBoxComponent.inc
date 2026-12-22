namespace Gap {
namespace Gui {

igMetaField *igBoxModel::k_children;

void igBoxModel::appendChild(igGuiComponent *child)
{
    insertChild(_children->getCount(), child);
}

void igBoxModel::insertChild(int i, igGuiComponent *child)
{
    child->setParent(_component);
    _children->insert(i, child);
    notifyAllViews(igNotifyEvent(igNotifyEvent::INSERT, k_children, i));
}

void igBoxComponent::appendChild(igGuiComponent *child)
{
    ((igBoxModel *)getModel())->appendChild(child);
}
}
}
