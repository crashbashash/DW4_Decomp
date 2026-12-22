namespace Gap {
namespace Opt {

bool igOptInterface::getOptCancelState()
{
    return false;
}
}
}

igSmartPointer<igObject> *igSmartPointer_igLightStateAttr_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

namespace Gap {
namespace Opt {

igMemoryPoolView *igOptConfiguration::getCreationMemoryPool(const igOptBase *opt) const
{
    return (igMemoryPoolView *)Memory_GetDefaultHandleAllocator();
}
}
}

int igDataList_GetCount(igDataList *list)
{
    return list->_count;
}

namespace Gap {
namespace Opt {

int igInterfaced::printf(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    int result = _logInterface->vprintf(format, args);
    va_end(args);
    return result;
}

void igInterfaced::setVerbose()
{
    _logInterface->_verbose = true;
}

bool igInterfaced::fflush(void *stream)
{
    return _logInterface->fflush(stream);
}

void igInterfaced::setSilent()
{
    _logInterface->_verbose = false;
}

/* Fills the interface fields of `this` from the fields of `interfaced`. */
void igInterfaced::setupInterfaced(igInterfaced *interfaced)
{
    igSmartPointer<igIterateField> iterator = igIterateField::_instantiateRef();
    iterator->begin(getMeta());
    while (igMetaField *current = iterator->getCurrent()) {
        iterator->getNext();
        igObjectRefMetaField *field = igObjectRefMetaField::dynamicCast((igObject *)current);
        if (field && field->_metaObject != 0
            && igMetaObject_IsOfType((igMetaObject *)field->_metaObject, igInterface::getClassMeta())
            && igMetaObject_GetMetaField(interfaced->getMeta(), (::igMetaField *)field)) {
            igInterfaced_CopyField((::igMetaField *)field, (const char *)this, (::igMetaField *)field, (char *)interfaced);
        }
    }
}

void *igItemDataBase::operator new(size_t size, void *address)
{
    return address;
}

igItemDataBase::igItemDataBase()
{
    _interfacedMeta = 0;
    _itemList = 0;
    _itemName = 0;
}

igItemDataBase::~igItemDataBase()
{
    _interfacedMeta = 0;
    _itemList = 0;
    _itemName = 0;
}

void igItemInterface::userArkUnregister()
{
}

void igItemInterface::resetFields(int flags) {
    igObject::resetFields(flags);
    _itemInterface = this;
}

/* Registers the interface of every item class again when classes have been added since the last call. */
void igItemInterface::updateItemList()
{
    const unsigned int count = igMetaObject_CountTree(igItemBase::getClassTypeSafe());
    if (count == _currentKnownItem) {
        return;
    }
    _currentKnownItem = count;
    igSmartPointer<igIterateDerived> iterator = igIterateDerived::_instantiateRef();
    iterator->begin(igItemBase::getClassMeta());
    while (igMetaObject *itemType = iterator->getCurrent()) {
        iterator->next();
        igSmartPointer<igItemBase> item = igMetaObject_CreateInstanceDefaultRef(itemType);
        if (item == 0) {
            continue;
        }
        igMetaObject *interfaced = item->getInterfacedType();
        bool recursive = item->getRecursiveInterface();
        bool registered = item->getRegisterInterface();
        igStringRef name = item->getInterfaceName();
        if (!registered) {
            continue;
        }
        if (recursive) {
            appendInterfaceForTypes(name, interfaced, itemType);
        } else {
            appendInterfaceForType(name, interfaced, itemType);
        }
    }
}

igSmartPointer<igItemBase> igItemInterface::createItemBase(igMetaObject *itemType, igMetaObject *meta)
{
    return createItemBase((const char *)itemType->_name, meta);
}

/* The item class registered under `itemName` for the class `interfaced`, null when there is none. */
igMetaObject *igItemInterface::getRegisteredItemBase(igStringRef itemName, igMetaObject *interfaced)
{
    updateItemList();
    int typeIndex = ((MetaObjectList *)_metaList.p)->sortedFind(interfaced);
    if (typeIndex == -1) {
        return 0;
    }
    StringRefList *names = ((StringRefListList *)_itemNameList.p)->get(typeIndex);
    int index = names->sortedFind(itemName);
    if (index == -1) {
        return 0;
    }
    return ((MetaObjectListList *)_itemList.p)->get(typeIndex)->get(index);
}

igSmartPointer<igItemBase> igItemInterface::createItemBase(igStringRef itemName, igMetaObject *meta)
{
    igMetaObject *itemType = getRegisteredItemBase(itemName, meta);
    if (itemType == 0) {
        return igSmartPointer<igItemBase>((igItemBase *)0, kRetainReference);
    }
    igSmartPointer<igItemBase> item = igMetaObject_CreateInstanceDefaultRef(itemType);
    if (item != 0) {
        setupInterfaced(item);
    }
    return item;
}

/* Registers the item class `item` for the class `interfaced` under `interfaceName`, in place of the one there. */
void igItemInterface::appendInterfaceForType(igStringRef interfaceName, igMetaObject *interfaced, igMetaObject *item)
{
    int typeIndex = ((MetaObjectList *)_metaList.p)->sortedFind(interfaced);
    if (typeIndex == -1) {
        typeIndex = ((MetaObjectList *)_metaList.p)->sortedAdd(interfaced);
        igSmartPointer<MetaObjectList> newItems = instantiateMetaObjectList();
        ((MetaObjectListList *)_itemList.p)->insert(typeIndex, newItems);
        igSmartPointer<StringRefList> newNames = instantiateStringRefList();
        ((StringRefListList *)_itemNameList.p)->insert(typeIndex, newNames);
    }
    StringRefList *names = ((StringRefListList *)_itemNameList.p)->get(typeIndex);
    int index = names->sortedFind(interfaceName);
    MetaObjectList *items = ((MetaObjectListList *)_itemList.p)->get(typeIndex);
    if (index == -1) {
        index = names->sortedAdd(interfaceName);
        items->insert(index, item);
    } else {
        items->set(index, item);
    }
}

/* The same for `interfaced` and every class derived from it. */
void igItemInterface::appendInterfaceForTypes(igStringRef interfaceName, igMetaObject *interfaced, igMetaObject *item)
{
    igSmartPointer<igIterateDerived> iterator = igIterateDerived::_instantiateRef();
    iterator->begin(interfaced);
    while (igMetaObject *derived = iterator->getCurrent()) {
        appendInterfaceForType(interfaceName, derived, item);
        iterator->next();
    }
}

igMetaObject *igIterateDerived::begin(igMetaObject *meta) {
    _iterated = meta;
    _current = 0;
    return getCurrent();
}

igMetaObject *igIterateDerived::getCurrent() {
    if (_current >= igMetaObject_CountTree(_iterated) || _current < 0) {
        return 0;
    }
    return (igMetaObject *)igMetaObject_GetTreeNode(_iterated, _current);
}

bool igIterateDerived::next() {
    return getNext() != 0;
}

igMetaObject *igIterateDerived::getNext() {
    _current++;
    return getCurrent();
}

igMetaField *igIterateField::begin(igMetaObject *meta) {
    _iterated = meta;
    _current = 0;
    return getCurrent();
}

igMetaField *igIterateField::getCurrent() {
    Gap::Core::__internalNonRefCountedObjectList *fields = (Gap::Core::__internalNonRefCountedObjectList *)_iterated->_metaFields;
    if (_current >= fields->getCount() || _current < 0) {
        return 0;
    }
    return (igMetaField *)fields->get(_current);
}

igMetaField *igIterateField::getNext() {
    _current++;
    return getCurrent();
}

Gap::Sg::igNode *igIterateGraph::begin(Gap::Sg::igNode *node) {
    _currentPath->setCount(0);
    _currentPath->append(node);
    _currentIndices->setCount(0);
    return node;
}

Gap::Sg::igNode *igIterateGraph::beginOfType(Gap::Sg::igNode *node, igMetaObject *meta) {
    Gap::Sg::igNode *first = begin(node);
    Gap::Sg::igNode *found;

    if (first->isOfType(meta) != 0) {
        found = first;
    } else {
        first = getNextOfType(meta);
        found = first;
    }
    return found;
}

Gap::Sg::igNode *igIterateGraph::getCurrent() {
    int count = _currentPath->getCount();

    if (count == 0) {
        return 0;
    }
    return _currentPath->get(count - 1);
}

bool igIterateGraph::next() {
    return getNext() != 0;
}

bool igIterateGraph::isNotLast() {
    return _currentPath->getCount() > 0;
}

Gap::Sg::igNode *igIterateGraph::getNextOfType(igMetaObject *meta) {
    Gap::Sg::igNode *node = getNext();

    while (isNotLast()) {
        if (node != 0 && node->isOfType(meta) != 0) {
            return node;
        }
        node = getNext();
    }
    return 0;
}

/* A group's first child comes next, then its other children in turn, each with everything below it. With
 * _actorSkinIterationState set, an actor that is a first child gives its place to the first child of its skin's
 * graph. */
Gap::Sg::igNode *igIterateGraph::getNext() {
    int entering = 1;
    int index = -1;
    for (;;) {
        int depth = _currentPath->getCount() - 1;
        Gap::Sg::igNode *node = _currentPath->get(depth);
        if (entering == 1) {
            if (node->isOfType(Gap::Sg::igGroup::getClassMeta()) && ((Gap::Sg::igGroup *)node)->getChildCount() != 0) {
                Gap::Sg::igNode *child = ((Gap::Sg::igGroup *)node)->getChild(0);
                if (child->isOfType(Gap::Sg::igActor::getClassMeta()) && _actorSkinIterationState) {
                    Gap::Sg::igNode *skin = ((Gap::Sg::igActor *)child)->_appearance->_skin->_skinnedGraph;
                    if (skin->isOfType(Gap::Sg::igGroup::getClassMeta()) && ((Gap::Sg::igGroup *)skin)->getChildCount() != 0) {
                        Gap::Sg::igNode *first = ((Gap::Sg::igGroup *)skin)->getChild(0);
                        _currentPath->append(first);
                        _currentIndices->append(0);
                        return first;
                    }
                } else {
                    _currentPath->append(child);
                    _currentIndices->append(0);
                }
                return child;
            }
            _currentPath->removeLast();
            if (depth == 0) {
                return 0;
            }
            index = _currentIndices->getLast();
            _currentIndices->removeLast();
            entering = 0;
        } else {
            int count = ((Gap::Sg::igGroup *)node)->getChildCount();
            int next = index + 1;
            if (next == count) {
                _currentPath->removeLast();
                if (depth == 0) {
                    return 0;
                }
                index = _currentIndices->getLast();
                _currentIndices->removeLast();
            } else {
                Gap::Sg::igNode *child = ((Gap::Sg::igGroup *)node)->getChild(next);
                _currentPath->append(child);
                _currentIndices->append(next);
                return child;
            }
        }
    }
}
}
}

void igIterateGraph_EvaluateModelViewMatrix(float *result, Gap::Opt::igIterateGraph *self) {
    float matrix[16];
    igMatrix44f_SetIdentity(matrix);
    unsigned int count = self->_currentPath->getCount();
    for (unsigned int i = 0; i < count; i++) {
        Gap::Sg::igNode *node = self->_currentPath->get(i);
        if (node->isOfType(Gap::Sg::igTransform::getClassMeta()) != 0) {
            igMatrix44f_Multiply(matrix, ((Gap::Sg::igTransform *)node)->_m.m, matrix);
        }
    }
    igMatrix44f_Copy(result, matrix);
}

namespace Gap {
namespace Opt {

void igListenerInterface::resetFields(int flags) {
    igObject::resetFields(flags);
    _listenerInterface = this;
}

igMetaObject *igListenerBase::getListenedType()
{
    return 0;
}

igObject *igListenerBase::getListenedInstance()
{
    return 0;
}

/* Whether any lock class locks the object. */
bool igLockInterface::isLocked(igObject *instance)
{
    igSmartPointer<igIterateDerived> iterator = igIterateDerived::_instantiateRef();
    igMetaObject *lockBase = igLockBase::getClassTypeSafe();
    iterator->begin(lockBase);
    while (igMetaObject *lockType = iterator->getCurrent()) {
        iterator->getNext();
        igSmartPointer<igLockBase> lock = igMetaObject_CreateInstanceDefaultRef(lockType);
        if (lock == 0) {
            continue;
        }
        setupInterfaced(lock);
        if (lock->isLocked(instance)) {
            return true;
        }
    }
    return false;
}

bool igLogInterface::fflush(void *stream)
{
    return ::fflush((FILE *)stream) == 0;
}

int igLogInterface::vprintf(const char *format, va_list args)
{
    int result = -1;

    if (_verbose) {
        result = ::vprintf(format, args);
    }
    return result;
}
}
}

igMetaObject *igInfo_GetMeta(void) {
    return Gap::Core::igInfo::getClassMeta();
}

namespace Gap {
namespace Opt {

void igMessageInterface::resetFields(int flags) {
    igObject::resetFields(flags);
    _messageInterface = this;
}

bool igOptBase::autoConfigure(int sectionHandle)
{
    return igOptBase_ConfigureFields(this, _registry, _optInterface, sectionHandle);
}

/* Whether the optimization can work on the graph under `root`: it handles neither segments nor nodes flagged
 * IS_DYNAMIC. Only the root is ever tested, as the walk does not fetch its next node. */
int igOptBase::checkGraph(igNode *root)
{
    igSmartPointer<igIterateGraph> iterator = igIterateGraph::_instantiateRef();
    iterator->begin(root);
    igNode *node = iterator->getCurrent();
    for (; iterator->isNotLast(); iterator->next()) {
        if (node->isOfType(Gap::Sg::igSegment::getClassTypeSafe())) {
            printf("The optimization doesn't support igSegment\n");
            return 0;
        }
        if (node->_flags & 0x40) {
            printf("The optimization doesn't support the IS_DYNAMIC flag\n");
            return 0;
        }
    }
    return 1;
}

int igOptBase::canOptimize(igNode *root)
{
    return checkGraph(root);
}

/* Optimizes the infos of the interface's file, apart from the disabled ones and those the optimization cannot handle.
 * Returns whether every one succeeded. */
bool igOptBase::applyToInfos()
{
    igOptInterface *optInterface = _optInterface;
    igFileInfo *file = optInterface->_file;
    igSmartPointer<igInfoList> infos = igInfoList::_instantiateRef();
    for (int i = 0, count = file->_infoList->getCount(); i < count; i++) {
        infos->append(file->_infoList->get(i));
    }
    bool result = true;
    const int count = infos->getCount();
    for (int i = 0; i < count; i++) {
        igInfo *info = infos->get(i);
        if (optInterface->_disabledInfos->find(info, 0) < 0 && canOptimize(info)) {
            printf("%s named \"%s\":\n", info->getMeta()->_name, info->getName());
            bool applied = applyInfo(info);
            result = result && applied;
        }
    }
    return result;
}

bool igOptBase::applyInfo(igInfo *info)
{
    if (info->isOfType(Gap::Sg::igSceneInfo::getClassMeta())) {
        return defaultApplySceneInfo((igSceneInfo *)info, this);
    }
    if (info->isOfType(Gap::Sg::igAnimationDatabase::getClassMeta())) {
        return defaultApplyAnimationDatabase((igAnimationDatabase *)info, this);
    }
    return false;
}

int igOptBase::canOptimize(igInfo *info)
{
    if (info->isOfType(Gap::Sg::igSceneInfo::getClassMeta())) {
        return canOptimize(((igSceneInfo *)info)->_sceneGraph);
    }
    return info->isOfType(Gap::Sg::igAnimationDatabase::getClassMeta());
}

/* Applies the optimization to the graph of each skin of the database. */
bool defaultApplyAnimationDatabase(igAnimationDatabase *animDB, igOptBase *opt)
{
    bool result = true;
    igSkinList *skins = animDB->_skinList;
    const int count = skins->getCount();
    for (int i = 0; i < count; i++) {
        igSmartPointer<igNode> node;
        node = skins->get(i)->getSkinnedGraph();
        if (opt->canOptimize(node)) {
            bool applied = opt->apply(node);
            skins->get(i)->setSkinnedGraph(node);
            result = result || applied;
        }
    }
    return result;
}

bool defaultApplySceneInfo(igSceneInfo *sceneInfo, igOptBase *opt)
{
    igSmartPointer<igNode> node = sceneInfo->_sceneGraph;
    if (opt->canOptimize(node)) {
        bool applied = opt->apply(node);
        sceneInfo->setSceneGraph(node);
        return applied;
    }
    return false;
}

void igOptInterface::initDefaults()
{
    igObject::initDefaults();
}

void igOptInterface::resetFields(int flags) {
    igObject::resetFields(flags);
    _optInterface = this;
}
}
}

igMetaObject *igMetaObject_GetMeta(void) {
    return g_igMetaObject_metaObject;
}

igResult igInterfaced_CopyField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest) {
    if (igInterfaced_CopyBoolField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyCharField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyDoubleField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyEnumField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyFloatField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyIntField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyLongField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyMemoryRefField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyObjectRefField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyRawRefField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyShortField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyStringField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyUnsignedCharField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyUnsignedIntField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyUnsignedLongField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyUnsignedShortField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyMatrix44dField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyMatrix44fField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyVec2dField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyVec2fField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyVec3dField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyVec3fField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyVec3ucField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyVec4dField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyVec4fField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    if (igInterfaced_CopyVec4ucField(sourceField, source, destField, dest, 0) != 0) {
        return g_resultSuccess;
    }
    return g_resultFailure;
}

static inline const char *stringObjText(const igStringObj &string) {
    if (string._buffer == 0) {
        return g_stringObjEmptyText;
    }
    return (const char *)string._buffer;
}

bool igOptBase_ConfigureField(Gap::Core::igRegistry *registry, Gap::Opt::igInterfaced *log, igStringObj *key, int section, Gap::Core::igMetaField *field,
                  Gap::Core::igObject *object) {
    if (field->isOfType(Gap::Core::igIntMetaField::getClassMeta())) {
        int value;
        if (registry->getValue(section, stringObjText(*key), value, 0, 0)) {
            *(int *)((char *)object + field->_offset) = value;
            log->printf("(%s:%d) ", stringObjText(*key), value);
            return true;
        }
    }
    if (field->isOfType(Gap::Core::igEnumMetaField::getClassMeta())) {
        int value;
        if (registry->getValue(section, stringObjText(*key), value, 0, 0)) {
            *(int *)((char *)object + field->_offset) = value;
            log->printf("(%s:%d) ", stringObjText(*key), value);
            return true;
        }
    }
    if (field->isOfType(Gap::Core::igUnsignedIntMetaField::getClassMeta())) {
        int value;
        if (registry->getValue(section, stringObjText(*key), value, 0, 0)) {
            if (value < 0) {
                printf("(%s:%d skipped: not >0!) ", stringObjText(*key), value);
            }
            *(int *)((char *)object + field->_offset) = value;
            log->printf("(%s:%d) ", stringObjText(*key), value);
            return true;
        }
    }
    if (field->isOfType(Gap::Core::igFloatMetaField::getClassMeta())) {
        float value;
        if (registry->getValue(section, stringObjText(*key), value, 0.0f, 0)) {
            *(float *)((char *)object + field->_offset) = value;
            log->printf("(%s:%f) ", stringObjText(*key), value);
            return true;
        }
    }
    if (field->isOfType(Gap::Core::igBoolMetaField::getClassMeta())) {
        bool value;
        if (registry->getValue(section, stringObjText(*key), *(unsigned char *)&value, 0, 0)) {
            *(bool *)((char *)object + field->_offset) = value;
            log->printf("(%s:%s) ", stringObjText(*key), value ? "true" : "false");
            return true;
        }
    }
    if (field->isOfType(Gap::Core::igStringMetaField::getClassMeta())) {
        igSmartPointer<igStringObj> value(instantiateStringObj());
        if (registry->getValue(section, stringObjText(*key), value, "", 0)) {
            ((Gap::Core::igStringMetaField *)field)->set(object, stringObjText(*value));
            log->printf("(%s:%s) ", stringObjText(*key), stringObjText(*value));
            return true;
        }
    }
    if (field->isOfType(Gap::Core::igObjectRefMetaField::getClassMeta())) {
        if ((igMetaObject *)((Gap::Core::igObjectRefMetaField *)field)->_metaObject == g_igMetaObject_metaObject) {
            igSmartPointer<igStringObj> value(instantiateStringObj());
            if (registry->getValue(section, stringObjText(*key), value, "", 0)) {
                igMetaObject *meta = (igMetaObject *)igObjectSystem_FindMetaByNameDefault(stringObjText(*value));
                if (meta != 0) {
                    ((Gap::Core::igObjectRefMetaField *)field)->set(object, (Gap::Core::igObject *)meta);
                    log->printf("(%s:%s) ", stringObjText(*key), stringObjText(*value));
                } else {
                    log->printf("(%s:%s not found) ", stringObjText(*key), stringObjText(*value));
                }
                return true;
            }
        }
    }
    return false;
}

bool igOptBase_ConfigureFields(Gap::Core::igObject *object, Gap::Core::igRegistry *registry, Gap::Opt::igInterfaced *log, int section) {
    igSmartPointer<igStringObj> key = instantiateStringObj();
    Gap::Core::__internalNonRefCountedObjectList *fields = (Gap::Core::__internalNonRefCountedObjectList *)object->getMeta()->_metaFields;
    bool found = false;
    const unsigned int count = fields->getCount();
    for (unsigned int i = 0; i < count; i++) {
        Gap::Core::igMetaField *field = (Gap::Core::igMetaField *)fields->get(i);
        const char *name = field->_fieldName;
        igStringObj_Set(key, name);
        if (igOptBase_ConfigureField(registry, log, key, section, field, object)) {
            found = true;
        } else if (*name == '_') {
            igStringObj_Set(key, field->_fieldName + 1);
            if (igOptBase_ConfigureField(registry, log, key, section, field, object)) {
                found = true;
            }
        }
    }
    if (found) {
        log->printf("\n");
    }
    return true;
}

namespace Gap {
namespace Opt {

void igOptInterface::setOptStatus(int current, int total)
{

}

void igOptInterface::getOptStatus(int &current, int &total)
{

}

void igOptInterface::setOptCancelState(bool cancel)
{

}

void igOptInterface::setOptStatusTitle(const char *title)
{

}

igStringRef igOptInterface::getOptStatusTitle()
{
    return igStringRef();
}

void igOptInterface::releaseDefaults()
{
    igObject::releaseDefaults();
}

void igListenerBase::dispatch(igMessageBase *message)
{

}
}
}

bool igInterfaced_CopyVec4ucField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Math::igVec4ucMetaField *from = Gap::Math::igVec4ucMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Math::igVec4ucMetaField *to = Gap::Math::igVec4ucMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(igVec4uc *)(dest + to->_offset) = *(const igVec4uc *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyVec4fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Math::igVec4fMetaField *from = Gap::Math::igVec4fMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Math::igVec4fMetaField *to = Gap::Math::igVec4fMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(igVec4f *)(dest + to->_offset) = *(const igVec4f *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyVec4dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Math::igVec4dMetaField *from = Gap::Math::igVec4dMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Math::igVec4dMetaField *to = Gap::Math::igVec4dMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(igVec4d *)(dest + to->_offset) = *(const igVec4d *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyVec3ucField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Math::igVec3ucMetaField *from = Gap::Math::igVec3ucMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Math::igVec3ucMetaField *to = Gap::Math::igVec3ucMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(igVec3uc *)(dest + to->_offset) = *(const igVec3uc *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyVec3fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Math::igVec3fMetaField *from = Gap::Math::igVec3fMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Math::igVec3fMetaField *to = Gap::Math::igVec3fMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(igVec3f *)(dest + to->_offset) = *(const igVec3f *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyVec3dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Math::igVec3dMetaField *from = Gap::Math::igVec3dMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Math::igVec3dMetaField *to = Gap::Math::igVec3dMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(igVec3d *)(dest + to->_offset) = *(const igVec3d *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyVec2fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Math::igVec2fMetaField *from = Gap::Math::igVec2fMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Math::igVec2fMetaField *to = Gap::Math::igVec2fMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(igVec2f *)(dest + to->_offset) = *(const igVec2f *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyVec2dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Math::igVec2dMetaField *from = Gap::Math::igVec2dMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Math::igVec2dMetaField *to = Gap::Math::igVec2dMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(igVec2d *)(dest + to->_offset) = *(const igVec2d *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyMatrix44fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Math::igMatrix44fMetaField *from = Gap::Math::igMatrix44fMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Math::igMatrix44fMetaField *to = Gap::Math::igMatrix44fMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        igMatrix44f_Copy((float *)(dest + to->_offset), (const float *)(source + from->_offset));
        return true;
    }
    return false;
}

bool igInterfaced_CopyMatrix44dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Math::igMatrix44dMetaField *from = Gap::Math::igMatrix44dMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Math::igMatrix44dMetaField *to = Gap::Math::igMatrix44dMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(igMatrix44d *)(dest + to->_offset) = *(const igMatrix44d *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyUnsignedShortField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igUnsignedShortMetaField *from = Gap::Core::igUnsignedShortMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igUnsignedShortMetaField *to = Gap::Core::igUnsignedShortMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(unsigned short *)(dest + to->_offset) = *(const unsigned short *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyUnsignedLongField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igUnsignedLongMetaField *from = Gap::Core::igUnsignedLongMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igUnsignedLongMetaField *to = Gap::Core::igUnsignedLongMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(unsigned long long *)(dest + to->_offset) = *(const unsigned long long *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyUnsignedIntField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igUnsignedIntMetaField *from = Gap::Core::igUnsignedIntMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igUnsignedIntMetaField *to = Gap::Core::igUnsignedIntMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(unsigned int *)(dest + to->_offset) = *(const unsigned int *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyUnsignedCharField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igUnsignedCharMetaField *from = Gap::Core::igUnsignedCharMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igUnsignedCharMetaField *to = Gap::Core::igUnsignedCharMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(unsigned char *)(dest + to->_offset) = *(const unsigned char *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyStringField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igStringMetaField *from = Gap::Core::igStringMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igStringMetaField *to = Gap::Core::igStringMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        to->set((Gap::Core::igObject *)dest, *(const igStringRef *)(source + from->_offset));
        return true;
    }
    return false;
}

bool igInterfaced_CopyShortField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igShortMetaField *from = Gap::Core::igShortMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igShortMetaField *to = Gap::Core::igShortMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(short *)(dest + to->_offset) = *(const short *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyRawRefField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igRawRefMetaField *from = Gap::Core::igRawRefMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igRawRefMetaField *to = Gap::Core::igRawRefMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(void **)(dest + to->_offset) = *(void *const *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyObjectRefField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igObjectRefMetaField *from = Gap::Core::igObjectRefMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igObjectRefMetaField *to = Gap::Core::igObjectRefMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        to->set((Gap::Core::igObject *)dest, *(Gap::Core::igObject **)(source + from->_offset));
        return true;
    }
    return false;
}

bool igInterfaced_CopyMemoryRefField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igMemoryRefMetaField *from = Gap::Core::igMemoryRefMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igMemoryRefMetaField *to = Gap::Core::igMemoryRefMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(void **)(dest + to->_offset) = *(void *const *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyLongField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igLongMetaField *from = Gap::Core::igLongMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igLongMetaField *to = Gap::Core::igLongMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(long long *)(dest + to->_offset) = *(const long long *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyIntField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igIntMetaField *from = Gap::Core::igIntMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igIntMetaField *to = Gap::Core::igIntMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(int *)(dest + to->_offset) = *(const int *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyFloatField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igFloatMetaField *from = Gap::Core::igFloatMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igFloatMetaField *to = Gap::Core::igFloatMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(float *)(dest + to->_offset) = *(const float *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyEnumField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igEnumMetaField *from = Gap::Core::igEnumMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igEnumMetaField *to = Gap::Core::igEnumMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(int *)(dest + to->_offset) = *(const int *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyDoubleField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igDoubleMetaField *from = Gap::Core::igDoubleMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igDoubleMetaField *to = Gap::Core::igDoubleMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(double *)(dest + to->_offset) = *(const double *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyCharField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igCharMetaField *from = Gap::Core::igCharMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igCharMetaField *to = Gap::Core::igCharMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(char *)(dest + to->_offset) = *(const char *)(source + from->_offset);
        return true;
    }
    return false;
}

bool igInterfaced_CopyBoolField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    Gap::Core::igBoolMetaField *from = Gap::Core::igBoolMetaField::dynamicCast((Gap::Core::igObject *)sourceField);
    Gap::Core::igBoolMetaField *to = Gap::Core::igBoolMetaField::dynamicCast((Gap::Core::igObject *)destField);

    if (from != 0 && to != 0) {
        *(bool *)(dest + to->_offset) = *(const bool *)(source + from->_offset);
        return true;
    }
    return false;
}
