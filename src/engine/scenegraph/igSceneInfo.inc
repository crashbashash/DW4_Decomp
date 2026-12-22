namespace Gap {
namespace Sg {

void igSceneInfo::setSceneGraph(igNode *sceneGraphParam)
{
    _sceneGraph = sceneGraphParam;
}

/* Name lookup: the info's own name resolves to its scene graph; any other name falls through to
 * igObject_GetFieldValueByName, which finds the reflected field of that name
 * (igMetaObject_FindFieldByName) and returns its value in this object. */
void *igSceneInfo::resolve(const char *key)
{
    if (strcmp(key, (const char *)_name.p) == 0) {
        return _sceneGraph;
    }
    return igObject_GetFieldValueByName((::igInfo *)this, key);
}
}
}

/* Appends the path of every camera under `node` to the scene's camera list. */
void igSceneInfo_AppendCameraPaths(Gap::Sg::igSceneInfo *info, Gap::Sg::igNode *node, Gap::Sg::igGraphPath *path) {
    unsigned int count;
    unsigned int i;
    if (node != 0) {
        if (node->isOfType(Gap::Sg::igGroup::getClassMeta())) {
            count = ((Gap::Sg::igGroup *)node)->getChildCount();
            for (i = 0; i < count; i++) {
                Gap::Sg::igNode *child = ((Gap::Sg::igGroup *)node)->getChild(i);
                path->pushNode(i);
                igSceneInfo_AppendCameraPaths(info, child, path);
                path->popNode();
            }
        }
        if (node->isOfType(Gap::Sg::igCamera::getClassMeta())) {
            igSmartPointer<Gap::Sg::igGraphPath> cameraPath(Gap::Sg::igGraphPath::_instantiateFromPool(info->getMemoryPool()));
            cameraPath->configure(path);
            info->_cameras->append(cameraPath);
        }
    }
}

igSmartPointer<igObject> *igSmartPointer_igGraphPath_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

namespace Gap {
namespace Sg {

void igSceneInfo::updateCameraList()
{
    _cameras = igGraphPathList::_instantiateFromPool(getMemoryPool());
    _cameras->release();
    igSmartPointer<igGraphPath> path(igGraphPath::_instantiateFromPool(getMemoryPool()));
    path->configure(_sceneGraph);
    igSceneInfo_AppendCameraPaths(this, _sceneGraph, path);
}

void igSceneInfo::updateAnimationTime()
{
    igSmartPointer<igDirectory> directory(igDirectory::_instantiateFromPool(getMemoryPool()));
    directory->addObject(_sceneGraph, 0, 0);
    updateAnimationTime(directory);
}

/* The span of time the directory's transform sources have keyframes in. */
void igSceneInfo::updateAnimationTime(igDirectory *dir)
{
    _animationBegin = 0;
    _animationEnd = 0;
    const unsigned int count = dir->_count;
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
