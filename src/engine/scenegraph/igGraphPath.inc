namespace Gap {
namespace Sg {

void igGraphPath::configure(igNode *root)
{
    _path->append(root);
}

void igGraphPath::configure(igGraphPath *init)
{
    init->_path->trimCapacity();
    _path->copy(init->_path, 0);
}

void igGraphPath::configure(igNodeList *nodes)
{
    _path->removeAll();
    _path->concatenate(nodes);
}

void igGraphPath::pushNode(int child)
{
    _path->append(((igGroup *)getTop())->getChild(child));
}

igNode *igGraphPath::popNode()
{
    if (!isTop()) {
        igNodeList *list = _path;
        igNode *top = list->get(list->getCount() - 1);
        /* matching construct: retail reads the count a second time; through getCount() it is read once
         * (12 bytes less), as with the list's remove() */
        int last = list->_count - 1;
        igObject::release(list->get(last));
        List_RemoveWordAt((::igDataList *)list, last);
        ((igNode **)list->_data)[list->_count] = 0;
        return top;
    }
    return 0;
}

igNode *igGraphPath::getTop() const
{
    return _path->get(_path->getCount() - 1);
}

bool igGraphPath::isTop() const
{
    return getDepth() == 1;
}

int igGraphPath::getDepth() const
{
    return _path->getCount();
}

void igGraphPath::getTransformMatrix(int depth, igMatrix44f *mat, long long time) const
{
    int i;
    igNode *node;

    mat->makeIdentity();
    for (i = 0; i < depth; i++) {
        node = _path->get(i);
        if (igMetaObject_IsOfType(node->getMeta(), igTransform::getClassMeta())) {
            igTransform *transform = (igTransform *)node;
            if (transform->_target == 0) {
                transform->update(time);
                mat->multiply(transform->_m);
            }
        } else if (igMetaObject_IsOfType(node->getMeta(), g_igTimeTransform_metaObject)) {
            time = ((igTimeTransform *)node)->getTransformedTime(time);
        }
    }
}

void igGraphPath::getTransformMatrixInclusive(igMatrix44f *mat, long long time) const
{
    getTransformMatrix(getDepth(), mat, time);
}
}
}
