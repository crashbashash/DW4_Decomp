namespace Gap {
namespace Sg {

void igSceneInfo::setSceneGraph(igNode *sceneGraphParam)
{
    _sceneGraph = sceneGraphParam;
}

/* Name lookup: the info's own name resolves to its scene graph; any other name falls through to
 * igInfo::resolve, which returns the value of the reflected field of that name. */
void *igSceneInfo::resolve(const char *key)
{
    if (strcmp(key, _name) == 0) {
        return _sceneGraph;
    }
    return igInfo::resolve(key);
}

/* Appends the path of every camera under `node` to the scene's camera list. */
void igSceneInfo::appendCameraPaths(igNode *node, igGraphPath *path) {
    if (node != 0) {
        if (node->isOfType(igGroup::getClassMeta())) {
            unsigned int count = ((igGroup *)node)->getChildCount();
            for (unsigned int i = 0; i < count; i++) {
                igNode *child = ((igGroup *)node)->getChild(i);
                path->pushNode(i);
                appendCameraPaths(child, path);
                path->popNode();
            }
        }
        if (node->isOfType(igCamera::getClassMeta())) {
            igSmartPointer<igGraphPath> cameraPath = igGraphPath::_instantiateRefFromPool(getMemoryPool());
            cameraPath->configure(path);
            _cameras->append(cameraPath);
        }
    }
}

void igSceneInfo::updateCameraList()
{
    _cameras = igGraphPathList::_instantiateFromPool(getMemoryPool());
    _cameras->release();
    igSmartPointer<igGraphPath> path = igGraphPath::_instantiateRefFromPool(getMemoryPool());
    path->configure(_sceneGraph);
    appendCameraPaths(_sceneGraph, path);
}

void igSceneInfo::updateAnimationTime()
{
    igSmartPointer<igDirectory> directory = igDirectory::_instantiateRefFromPool(getMemoryPool());
    directory->addObject(_sceneGraph, 0, igDirEntry::kLocal);
    updateAnimationTime(directory);
}

/* The span of time that holds 0 and every transform source of the directory: from its first keyframe to its last, or for an
 * igTransformSequence1_5 to the end of its duration when that is later. */
void igSceneInfo::updateAnimationTime(igDirectory *dir)
{
    _animationBegin = 0;
    _animationEnd = 0;
    const unsigned int count = dir->getCount();
    for (unsigned int i = 0; i < count; i++) {
        igDirEntry *entry = dir->get(i);
        if (entry->isOfType(igObjectDirEntry::getClassMeta())) {
            igObject *object = (igObject *)((igObjectDirEntry *)entry)->getRef();
            if (object->isOfType(igTransformSource::getClassMeta())) {
                const long long first = ((igTransformSource *)object)->getFirstFrameTime();
                long long last = ((igTransformSource *)object)->getLastFrameTime();
                if (object->isOfType(igTransformSequence1_5::getClassMeta())) {
                    const long long end = first + ((igTransformSequence1_5 *)object)->getDuration();
                    if (last < end) {
                        last = end;
                    }
                }
                if (first < _animationBegin) {
                    _animationBegin = first;
                }
                if (_animationEnd < last) {
                    _animationEnd = last;
                }
            }
        }
    }
}
}
}
