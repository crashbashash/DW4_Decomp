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

igMemoryPool *igOptConfiguration::getCreationMemoryPool(const igOptBase *opt) const
{
    return igMemoryPool::getDefaultMemoryPool();
}
}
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

/* Hands the interfaces of `this` on: copies its interface fields into the same fields of `interfaced`. */
void igInterfaced::setupInterfaced(igInterfaced *interfaced)
{
    igSmartPointer<igIterateField> iterator = igIterateField::_instantiateRef();
    iterator->begin(getMeta());
    while (igMetaField *current = iterator->getCurrent()) {
        iterator->getNext();
        igObjectRefMetaField *field = igObjectRefMetaField::dynamicCast(current);
        if (field && field->_metaObject != 0
            && field->_metaObject->isOfType(igInterface::getClassMeta())
            && interfaced->getMeta()->getMetaField(field)) {
            copyField(field, this, field, interfaced);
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

void igItemInterface::userResetFields(bool resetPersistent) {
    igObject::userResetFields(resetPersistent);
    _itemInterface = this;
}

/* Registers the interface of every item class again when classes have been added since the last call. */
void igItemInterface::updateItemList()
{
    const unsigned int count = igItemBase::getClassTypeSafe()->getDerivedTypeCount();
    if (count == _currentKnownItem) {
        return;
    }
    _currentKnownItem = count;
    igSmartPointer<igIterateDerived> iterator = igIterateDerived::_instantiateRef();
    iterator->begin(igItemBase::getClassMeta());
    while (igMetaObject *itemType = iterator->getCurrent()) {
        iterator->next();
        igSmartPointer<igItemBase> item = itemType->createInstanceRef();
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

/* Not in this game's program: the original's linker left it out. Its body was read from the game's GameCube version, its name is
 * the kit's. It puts `newItem` in the place of the item class registered under `itemName` for the class `interfaced`, when there
 * is one. The list functions behind it stand here because it is the first to need them. */
void igItemInterface::setRegisteredItemBase(igStringRef itemName, igMetaObject *interfaced, igMetaObject *newItem)
{
    int typeIndex = _metaList->sortedFind(interfaced);
    if (typeIndex != -1) {
        igStringRefList *names = _itemNameList->get(typeIndex);
        int index = names->sortedFind(itemName);
        if (index != -1) {
            _itemList->get(typeIndex)->set(index, newItem);
        }
    }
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
        return 0;
    }
    igSmartPointer<igItemBase> item = itemType->createInstanceRef();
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
    if (_current >= _iterated->getDerivedTypeCount() || _current < 0) {
        return 0;
    }
    return _iterated->getDerivedType(_current);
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
    __internalNonRefCountedObjectList *fields = _iterated->_metaFields;
    if (_current >= fields->getCount() || _current < 0) {
        return 0;
    }
    return (igMetaField *)fields->get(_current);
}

igMetaField *igIterateField::getNext() {
    _current++;
    return getCurrent();
}

igNode *igIterateGraph::begin(igNode *node) {
    _currentPath->setCount(0);
    _currentPath->append(node);
    _currentIndices->setCount(0);
    return node;
}

igNode *igIterateGraph::beginOfType(igNode *node, igMetaObject *meta) {
    igNode *first = begin(node);
    igNode *found;

    if (first->isOfType(meta) != 0) {
        found = first;
    } else {
        first = getNextOfType(meta);
        found = first;
    }
    return found;
}

igNode *igIterateGraph::getCurrent() {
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

igNode *igIterateGraph::getNextOfType(igMetaObject *meta) {
    igNode *node = getNext();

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
igNode *igIterateGraph::getNext() {
    int entering = 1;
    int index = -1;
    for (;;) {
        int depth = _currentPath->getCount() - 1;
        igNode *node = _currentPath->get(depth);
        if (entering == 1) {
            if (node->isOfType(igGroup::getClassMeta()) && ((igGroup *)node)->getChildCount() != 0) {
                igNode *child = ((igGroup *)node)->getChild(0);
                if (child->isOfType(igActor::getClassMeta()) && _actorSkinIterationState) {
                    igNode *skin = ((igActor *)child)->_appearance->_skin->_skinnedGraph;
                    if (skin->isOfType(igGroup::getClassMeta()) && ((igGroup *)skin)->getChildCount() != 0) {
                        igNode *first = ((igGroup *)skin)->getChild(0);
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
            igGroup *group = (igGroup *)node;
            int count = group->getChildCount();
            int next = index + 1;
            if (next == count) {
                _currentPath->removeLast();
                if (depth == 0) {
                    return 0;
                }
                index = _currentIndices->getLast();
                _currentIndices->removeLast();
            } else {
                igNode *child = group->getChild(next);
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
        igNode *node = _currentPath->get(i);
        if (node->isOfType(igTransform::getClassMeta()))
            matrix.multiply(((igTransform *)node)->_m, matrix);
    }
    return matrix;
}

void igListenerInterface::userResetFields(bool resetPersistent) {
    igObject::userResetFields(resetPersistent);
    _listenerInterface = this;
}

/* Whether any lock class locks the object. */
bool igLockInterface::isLocked(igObject *instance)
{
    igSmartPointer<igIterateDerived> iterator = igIterateDerived::_instantiateRef();
    igMetaObject *lockBase = igLockBase::getClassTypeSafe();
    iterator->begin(lockBase);
    while (igMetaObject *lockType = iterator->getCurrent()) {
        iterator->getNext();
        igSmartPointer<igLockBase> lock = lockType->createInstanceRef();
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

void igMessageInterface::userResetFields(bool resetPersistent) {
    igObject::userResetFields(resetPersistent);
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
        if (node->isOfType(igSegment::getClassTypeSafe())) {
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
            printf("%s named \"%s\":\n", info->getMeta()->getName(), info->getName());
            bool applied = applyInfo(info);
            result = result && applied;
        }
    }
    return result;
}

bool igOptBase::applyInfo(igInfo *info)
{
    if (info->isOfType(igSceneInfo::getClassMeta())) {
        return defaultApplySceneInfo((igSceneInfo *)info, this);
    }
    if (info->isOfType(igAnimationDatabase::getClassMeta())) {
        return defaultApplyAnimationDatabase((igAnimationDatabase *)info, this);
    }
    return false;
}

int igOptBase::canOptimize(igInfo *info)
{
    if (info->isOfType(igSceneInfo::getClassMeta())) {
        return canOptimize(((igSceneInfo *)info)->_sceneGraph);
    }
    return info->isOfType(igAnimationDatabase::getClassMeta());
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

void igOptInterface::userResetFields(bool resetPersistent) {
    igObject::userResetFields(resetPersistent);
    _optInterface = this;
}
}
}

namespace Gap {
namespace Opt {

/* Copies the field `sourceField` of `source` into `destField` of `dest` when both are of the metafield class the
 * last argument, a null pointer, names; retail passes it, the caller is 208 bytes shorter without. */
template <class FieldType>
bool copyFieldOfType(igMetaField *sourceField, igObject *source, igMetaField *destField, igObject *dest, FieldType *) {
    FieldType *from = FieldType::dynamicCast(sourceField);
    FieldType *to = FieldType::dynamicCast(destField);

    if (from != 0 && to != 0) {
        to->set(dest, from->get(source));
        return true;
    }
    return false;
}

/* Copies a field of any of the types a metafield class describes. */
igResult copyField(igMetaField *sourceField, igObject *source, igMetaField *destField, igObject *dest) {
    if (copyFieldOfType(sourceField, source, destField, dest, (igBoolMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igCharMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igDoubleMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igEnumMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igFloatMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igIntMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igLongMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igMemoryRefMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igObjectRefMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igRawRefMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igShortMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igStringMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igUnsignedCharMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igUnsignedIntMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igUnsignedLongMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igUnsignedShortMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Math::igMatrix44dMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igMatrix44fMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Math::igVec2dMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igVec2fMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Math::igVec3dMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igVec3fMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Math::igVec3ucMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (Gap::Math::igVec4dMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igVec4fMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    if (copyFieldOfType(sourceField, source, destField, dest, (igVec4ucMetaField *)0) != 0) {
        return g_resultSuccess;
    }
    return g_resultFailure;
}
}
}

namespace Gap {
namespace Opt {

bool configureField(igRegistry *registry, igInterfaced *log, igStringObj *key, int section, igMetaField *field, igObject *object) {
    if (field->isOfType(igIntMetaField::getClassMeta())) {
        int value;
        if (registry->getValue(section, key->getBuffer(), value, 0, 0)) {
            ((igIntMetaField *)field)->set(object, value);
            log->printf("(%s:%d) ", key->getBuffer(), value);
            return true;
        }
    }
    if (field->isOfType(igEnumMetaField::getClassMeta())) {
        int value;
        if (registry->getValue(section, key->getBuffer(), value, 0, 0)) {
            ((igEnumMetaField *)field)->set(object, value);
            log->printf("(%s:%d) ", key->getBuffer(), value);
            return true;
        }
    }
    if (field->isOfType(igUnsignedIntMetaField::getClassMeta())) {
        int value;
        if (registry->getValue(section, key->getBuffer(), value, 0, 0)) {
            if (value < 0) {
                printf("(%s:%d skipped: not >0!) ", key->getBuffer(), value);
            }
            ((igUnsignedIntMetaField *)field)->set(object, value);
            log->printf("(%s:%d) ", key->getBuffer(), value);
            return true;
        }
    }
    if (field->isOfType(igFloatMetaField::getClassMeta())) {
        float value;
        if (registry->getValue(section, key->getBuffer(), value, 0.0f, 0)) {
            ((igFloatMetaField *)field)->set(object, value);
            log->printf("(%s:%f) ", key->getBuffer(), value);
            return true;
        }
    }
    if (field->isOfType(igBoolMetaField::getClassMeta())) {
        bool value;
        if (registry->getValue(section, key->getBuffer(), value, false, false)) {
            ((igBoolMetaField *)field)->set(object, value);
            log->printf("(%s:%s) ", key->getBuffer(), value ? "true" : "false");
            return true;
        }
    }
    if (field->isOfType(igStringMetaField::getClassMeta())) {
        igSmartPointer<igStringObj> value = igStringObj::_instantiateRef();
        if (registry->getValue(section, key->getBuffer(), value, "", 0)) {
            ((igStringMetaField *)field)->set(object, value->getBuffer());
            log->printf("(%s:%s) ", key->getBuffer(), value->getBuffer());
            return true;
        }
    }
    if (field->isOfType(igObjectRefMetaField::getClassMeta())) {
        if (((igObjectRefMetaField *)field)->_metaObject == igMetaObject::getClassMeta()) {
            igSmartPointer<igStringObj> value = igStringObj::_instantiateRef();
            if (registry->getValue(section, key->getBuffer(), value, "", 0)) {
                igMetaObject *meta = igMetaObject::findType(value->getBuffer());
                if (meta != 0) {
                    ((igObjectRefMetaField *)field)->set(object, meta);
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
    igSmartPointer<igStringObj> key = igStringObj::_instantiateRef();
    __internalNonRefCountedObjectList *fields = object->getMeta()->_metaFields;
    bool found = false;
    const unsigned int count = fields->getCount();
    for (unsigned int i = 0; i < count; i++) {
        igMetaField *field = (igMetaField *)fields->get(i);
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

}
}

