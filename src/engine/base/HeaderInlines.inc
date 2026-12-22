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
            copyField(field, (const char *)this, field, (char *)interfaced);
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
    int typeIndex = _metaList->sortedFind(interfaced);
    if (typeIndex == -1) {
        return 0;
    }
    igStringRefList *names = _itemNameList->get(typeIndex);
    int index = names->sortedFind(itemName);
    if (index == -1) {
        return 0;
    }
    return _itemList->get(typeIndex)->get(index);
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
    int typeIndex = _metaList->sortedFind(interfaced);
    if (typeIndex == -1) {
        typeIndex = _metaList->sortedAdd(interfaced);
        igSmartPointer<igMetaObjectList> newItems = igMetaObjectList::_instantiateRef();
        _itemList->insert(typeIndex, newItems);
        igSmartPointer<igStringRefList> newNames = igStringRefList::_instantiateRef();
        _itemNameList->insert(typeIndex, newNames);
    }
    igStringRefList *names = _itemNameList->get(typeIndex);
    int index = names->sortedFind(interfaceName);
    igMetaObjectList *items = _itemList->get(typeIndex);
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

/* The product of the igTransform matrices on the path to the current node. */
igMatrix44f igIterateGraph::evaluateModelViewMatrix()
{
    igMatrix44f matrix;
    unsigned int count = _currentPath->getCount();
    for (unsigned int i = 0; i < count; i++) {
        Gap::Sg::igNode *node = _currentPath->get(i);
        if (node->isOfType(Gap::Sg::igTransform::getClassMeta()))
            matrix.multiply(((Gap::Sg::igTransform *)node)->_m, matrix);
    }
    return matrix;
}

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

namespace Gap {
namespace Opt {

void igMessageInterface::resetFields(int flags) {
    igObject::resetFields(flags);
    _messageInterface = this;
}

bool igOptBase::autoConfigure(int sectionHandle)
{
    return configureFields(this, _registry, _optInterface, sectionHandle);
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

namespace Gap {
namespace Opt {

/* Copies the field `sourceField` of `source` into `destField` of `dest` when both are of the metafield class the
 * last argument names. */
template <class FieldType>
bool copyFieldOfType(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, FieldType *) {
    FieldType *from = FieldType::dynamicCast(sourceField);
    FieldType *to = FieldType::dynamicCast(destField);

    if (from != 0 && to != 0) {
        to->set((igObject *)dest, from->get((igObject *)source));
        return true;
    }
    return false;
}

/* Copies a field of any of the types a metafield class describes. */
igResult copyField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest) {
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igBoolMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igCharMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igDoubleMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igEnumMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igFloatMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igIntMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igLongMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igMemoryRefMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igObjectRefMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igRawRefMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igShortMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igStringMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igUnsignedCharMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igUnsignedIntMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igUnsignedLongMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Core::igUnsignedShortMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Math::igMatrix44dMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Math::igMatrix44fMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Math::igVec2dMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Math::igVec2fMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Math::igVec3dMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Math::igVec3fMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Math::igVec3ucMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Math::igVec4dMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Math::igVec4fMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Math::igVec4ucMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    return g_resultFailure;
}
}
}

namespace Gap {
namespace Opt {

bool configureField(igRegistry *registry, igInterfaced *log, igStringObj *key, int section, igMetaField *field, igObject *object) {
    if (field->isOfType(Gap::Core::igIntMetaField::getClassMeta())) {
        int value;
        if (registry->getValue(section, key->getBuffer(), value, 0, 0)) {
            *(int *)((char *)object + field->_offset) = value;
            log->printf("(%s:%d) ", key->getBuffer(), value);
            return true;
        }
    }
    if (field->isOfType(Gap::Core::igEnumMetaField::getClassMeta())) {
        int value;
        if (registry->getValue(section, key->getBuffer(), value, 0, 0)) {
            *(int *)((char *)object + field->_offset) = value;
            log->printf("(%s:%d) ", key->getBuffer(), value);
            return true;
        }
    }
    if (field->isOfType(Gap::Core::igUnsignedIntMetaField::getClassMeta())) {
        int value;
        if (registry->getValue(section, key->getBuffer(), value, 0, 0)) {
            if (value < 0) {
                printf("(%s:%d skipped: not >0!) ", key->getBuffer(), value);
            }
            *(int *)((char *)object + field->_offset) = value;
            log->printf("(%s:%d) ", key->getBuffer(), value);
            return true;
        }
    }
    if (field->isOfType(Gap::Core::igFloatMetaField::getClassMeta())) {
        float value;
        if (registry->getValue(section, key->getBuffer(), value, 0.0f, 0)) {
            *(float *)((char *)object + field->_offset) = value;
            log->printf("(%s:%f) ", key->getBuffer(), value);
            return true;
        }
    }
    if (field->isOfType(Gap::Core::igBoolMetaField::getClassMeta())) {
        bool value;
        if (registry->getValue(section, key->getBuffer(), *(unsigned char *)&value, 0, 0)) {
            *(bool *)((char *)object + field->_offset) = value;
            log->printf("(%s:%s) ", key->getBuffer(), value ? "true" : "false");
            return true;
        }
    }
    if (field->isOfType(Gap::Core::igStringMetaField::getClassMeta())) {
        igSmartPointer<Gap::Core::igStringObj> value(instantiateStringObj());
        if (registry->getValue(section, key->getBuffer(), value, "", 0)) {
            ((Gap::Core::igStringMetaField *)field)->set(object, value->getBuffer());
            log->printf("(%s:%s) ", key->getBuffer(), value->getBuffer());
            return true;
        }
    }
    if (field->isOfType(Gap::Core::igObjectRefMetaField::getClassMeta())) {
        if ((igMetaObject *)((Gap::Core::igObjectRefMetaField *)field)->_metaObject == g_igMetaObject_metaObject) {
            igSmartPointer<Gap::Core::igStringObj> value(instantiateStringObj());
            if (registry->getValue(section, key->getBuffer(), value, "", 0)) {
                igMetaObject *meta = (igMetaObject *)igObjectSystem_FindMetaByNameDefault(value->getBuffer());
                if (meta != 0) {
                    ((Gap::Core::igObjectRefMetaField *)field)->set(object, (Gap::Core::igObject *)meta);
                    log->printf("(%s:%s) ", key->getBuffer(), value->getBuffer());
                } else {
                    log->printf("(%s:%s not found) ", key->getBuffer(), value->getBuffer());
                }
                return true;
            }
        }
    }
    return false;
}

bool configureFields(igObject *object, igRegistry *registry, igInterfaced *log, int section) {
    igSmartPointer<igStringObj> key = instantiateStringObj();
    Gap::Core::__internalNonRefCountedObjectList *fields = (Gap::Core::__internalNonRefCountedObjectList *)object->getMeta()->_metaFields;
    bool found = false;
    const unsigned int count = fields->getCount();
    for (unsigned int i = 0; i < count; i++) {
        Gap::Core::igMetaField *field = (Gap::Core::igMetaField *)fields->get(i);
        const char *name = field->_fieldName;
        key->set(name);
        if (configureField(registry, log, key, section, field, object)) {
            found = true;
        } else if (*name == '_') {
            key->set(field->_fieldName + 1);
            if (configureField(registry, log, key, section, field, object)) {
                found = true;
            }
        }
    }
    if (found) {
        log->printf("\n");
    }
    return true;
}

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

