namespace Gap {
namespace Sg {

void igGraphPath::configure(igNode *root)
{
    _path->append(root);
}

void igGraphPath::configure(igGraphPath *init)
{
    init->_path->clean();
    _path->copy(init->_path, kShallowCopy);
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
        list->remove(list->_count - 1);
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

    mat->makeIdentity();
    for (int i = 0; i < depth; i++) {
        igNode *node = _path->get(i);
        if (node->getMeta()->isOfType(igTransform::getClassMeta())) {
            igTransform *transform = (igTransform *)node;
            if (transform->_target == igTransform::MODEL_VIEW_MATRIX) {
                transform->update(time);
                mat->multiply(transform->_m);
            }
        } else if (node->getMeta()->isOfType(igTimeTransform::getClassMeta())) {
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
