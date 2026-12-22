namespace Gap {
namespace Opt {

bool igOptInterface::getOptCancelState()
{
    return false;
}
}
}

void **FUN_00229460(void **arg0, short arg1) {
    int *o;

    if (arg0 != 0) {
        o = (int *)*arg0;
        if (o != 0) {
            o[1] = o[1] - 1;
            if ((o[1] & 0x7FFFFF) == 0) {
                igObject_Destroy((igObject *)o);
            }
        }
        if (arg1 > 0) {
            operator delete(arg0);
        }
    }
    return arg0;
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

void igInterfaced::printf(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    _logInterface->vprintf(format, args);
    va_end(args);
}

void igInterfaced::setVerbose()
{
    _logInterface->_verbose = true;
}

int igInterfaced::fflush(void *stream)
{
    return _logInterface->fflush(stream);
}

void igInterfaced::setSilent()
{
    _logInterface->_verbose = false;
}
}
}

static inline Iterator *createFieldIterator() {
    Tag tag = Tag();
    return (Iterator *)Gap::Opt::igIterateField::_instantiateFromPool(0);
}

class igMetaTyped {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual igMetaObject *getMetaObject();
};

namespace Gap {
namespace Opt {

/* Walk self's object-ref fields; each one typed as an igInterface that `other` can fill is bound via igInterfaced_CopyField. */
void igInterfaced::setupInterfaced(igInterfaced *interfaced)
{
    igSmartPointer<Iterator> it(createFieldIterator());
    FUN_0022a9e0((S0 *)it.get(), (S1 *)getMeta());
    for (;;) {
        void *field = (void *)FUN_0022aa60((B *)it.p);
        if (((field != 0) ^ 1) != 0) break;
        FUN_0022aab0((S_4 *)it.p);
        field = cast0_6(field);
        if (field == 0) continue;
        void *type = *(void **)((char *)field + 56);
        if (type != 0 && igMetaObject_IsOfType((igMetaObject *)type, igInterface::getClassMeta()) != 0
            && FUN_002fdef0((int)interfaced->getMeta(), (int)field) != 0) {
            int result;
            igInterfaced_CopyField(&result, (::igMetaField *)field, (const char *)this, (::igMetaField *)field, (char *)interfaced);
        }
    }
}
}
}

int FUN_00229700(int a0, int a1)
{
    return a1;
}

S_2 *FUN_00229710(S_2 *arg0) {
    R_2 *p;

    arg0->a = 0;
    arg0->b = 0;
    arg0->c = 0;
    p = arg0->a;
    if (p != 0) {
        p->refs = p->refs - 1;
        if (((unsigned long long)((long long)p->refs << 0x29) >> 0x29) == 0) {
            igObject_Destroy((igObject *)p);
        }
    }
    arg0->a = 0;
    p = arg0->b;
    if (p != 0) {
        p->refs = p->refs - 1;
        if (((unsigned long long)((long long)p->refs << 0x29) >> 0x29) == 0) {
            igObject_Destroy((igObject *)p);
        }
    }
    arg0->b = 0;
    p = arg0->c;
    if (p != 0) {
        p->refs = p->refs - 1;
        if (((unsigned long long)((long long)p->refs << 0x29) >> 0x29) == 0) {
            igObject_Destroy((igObject *)p);
        }
    }
    arg0->c = 0;
    return arg0;
}

S_3 *FUN_002297f0(S_3 *s, short flag) {
    if (s != 0) {
        s->a = 0; s->b = 0; s->c = 0;
        s->c.~igSmartPointer_2();
        s->b.~igSmartPointer_2();
        s->a.~igSmartPointer_2();
    }
    return s;
}

void FUN_00229980(void) {

}

namespace Gap {
namespace Opt {

void igItemInterface::resetFields(int flags) {
    igObject::resetFields(flags);
    _itemInterface = this;
}

/* Rebuilds the item registry when the igItemBase meta-object tree has grown: every concrete
 * igItemBase type is instantiated once and, when its slot-31 flag is set, registered by name and
 * kind through slot 28 or slot 27 by its slot-30 flag. */
void igItemInterface::updateItemList()
{
    ::ItemRegistry *self = (::ItemRegistry *)this;
    int count = igMetaObject_CountTree(Gap::Opt::igItemBase::getClassTypeSafe());
    if (count == self->typeCount) {
        return;
    }
    self->typeCount = count;
    igSmartPointer<Rc> iterator(createIterator());
    FUN_0022a8d0((S0 *)iterator.p, (S1 *)Gap::Opt::igItemBase::getClassMeta());
    for (;;) {
        int meta = FUN_0022a950((S22 *)iterator.p);
        if (((meta != 0) ^ 1) != 0) {
            break;
        }
        FUN_0022a9b0((S22a9d0 *)iterator.p);
        igSmartPointer<igItemBaseDispatchView> item(igMetaObject_CreateInstanceDefaultRef((igMetaObject *)meta));
        if (item.get() == 0) {
            continue;
        }
        int kind = item->vfunc_29();
        int flag30 = item->vfunc_30();
        int flag31 = item->vfunc_31();
        StringRef_2 name = item->vfunc_32();
        if (flag31 == 0) {
            continue;
        }
        if (flag30 != 0) {
            ((ItemInterface *)self)->vfunc_28(StringRef_2(name), kind, meta);
        } else {
            ((ItemInterface *)self)->vX(StringRef_2(name), kind, meta);
        }
    }
}

igSmartPointer<igItemBase> igItemInterface::createItemBase(igMetaObject *itemType, igMetaObject *meta)
{
    return createItemBase(igStringRef((const char *)itemType->_name), meta);
}
}
}

int FUN_00229e20(struct L *arg0, int *arg1) {
    int h;
    int lo, hi, mid, base, res;
    igStringRef_Construct((igStringRef *)&h);
    lo = 0;
    hi = arg0->n - 1;
    while (lo < hi) {
        mid = (lo + hi) >> 1;
        base = FUN_0022a030((int *)arg0);
        igStringRef_Assign((igStringRef *)&h, *(igStringRef *)(base + mid * 4));
        if (FUN_00229f90(&h, arg1) != 0) { lo = mid + 1; continue; }
        if (FUN_00229f70(&h, arg1) != 0) { hi = mid - 1; continue; }
        igStringRef_Destruct((igStringRef *)&h, -1);
        res = mid;
        goto done;
    }
    if (arg0->n == 0) {
        igStringRef_Destruct((igStringRef *)&h, -1);
        res = -1;
    } else {
        base = FUN_0022a030((int *)arg0);
        igStringRef_Assign((igStringRef *)&h, *(igStringRef *)(base + lo * 4));
        if (FUN_00229f90(arg1, &h) != 0 || FUN_00229f70(arg1, &h) != 0) {
            igStringRef_Destruct((igStringRef *)&h, -1);
            res = -1;
        } else {
            igStringRef_Destruct((igStringRef *)&h, -1);
            res = lo;
        }
    }
done:
    return res;
}

/* The comparison is written `(*arg0 - 8) > (*arg1 - 8)` so *arg0 is loaded before *arg1. */
int FUN_00229f70(int *arg0, int *arg1) {
    return (unsigned int) (*arg0 - 8) > (unsigned int) (*arg1 - 8);
}

int FUN_00229f90(int *arg0, int *arg1) {
    return (unsigned int) (*arg0 - 8) < (unsigned int) (*arg1 - 8);
}

igStringRef *igStringRef_Assign(igStringRef *self, const igStringRef &other) {
    retainString(other.p);
    releaseString(self->p);
    self->p = other.p;
    return self;
}

int FUN_0022a030(int *p)
{
    return *(int *)((char *)p + 16);
}

/* The item type registered under (kind, name), or 0. */
extern "C" int FUN_0022a040(ItemRegistry *self, StringRef name, igMetaObject *kind) {
    int slot;
    ((Gap::Opt::igItemInterface *)self)->updateItemList();
    igTDataList<igMetaObject *> *kinds = (igTDataList<igMetaObject *> *)self->kinds;
    int index = kinds->sortedIndex(kind);
    if (index == -1) {
        return 0;
    }
    L *names = self->names->data[index];
    {
        StringRef copy(name);
        slot = FUN_00229e20(names, (int *)&copy);
    }
    if (slot == -1) {
        return 0;
    }
    return self->items->data[index]->data[slot];
}

namespace Gap {
namespace Opt {

igSmartPointer<igItemBase> igItemInterface::createItemBase(const igStringRef &itemName, igMetaObject *meta)
{
    int key = FUN_0022a040((::ItemRegistry *)this, (const StringRef &)itemName, meta);
    if (key == 0) {
        return igSmartPointer<igItemBase>((igItemBase *)0, kRetainReference);
    }
    igSmartPointer<igItemBase> item(igMetaObject_CreateInstanceDefaultRef((igMetaObject *)key));
    if (item.get() != 0) {
        setupInterfaced((igInterfaced *)item.get());
    }
    return item;
}
}
}

/* Inserts word at index of list, which takes its own reference (HeldWord, igSmartPointer.h). */
static inline void insertHeld(void *list, int index, const HeldWord &word) {
    word.retain();
    List_InsertWords((igDataList *)list, index, 1, &word);
}

/* The empty Tag temporary is the byte retail stores to the stack beside the create call; as an
 * inline's local it takes the last stack slots. */
static inline igObject *createMetaObjectList() {
    Tag tag = Tag();
    return (igObject *)igMetaObjectList_Create(0);
}

static inline igObject *createStringRefList() {
    Tag tag = Tag();
    return (igObject *)igStringRefList_Create(0);
}

template <class T> static inline int insertObjectSorted(void *list, T *object) {
    RetainedWord<T> word(object);
    int index = FUN_00142bb0((igObjectList *)list, (igObject *const *)&word);
    List_InsertWords((igDataList *)list, index, 1, &word);
    return index;
}

/* Registers item under (kind, name): a new kind gets its sorted slot in the kind list with empty
 * item and name lists; a new name is inserted in sorted order, a known one has its item replaced. */
namespace Gap {
namespace Opt {

void igItemInterface::appendInterfaceForType(const igStringRef &interfaceName, igMetaObject *kind, igMetaObject *itemType)
{
    ::ItemRegistry *self = (::ItemRegistry *)this;
    const StringRef &name = (const StringRef &)interfaceName;
    ::igObject *item = (::igObject *)itemType;
    int index = ((igTDataList<igMetaObject *> *)self->kinds)->sortedIndex(kind);
    if (index == -1) {
        index = insertObjectSorted(self->kinds, kind);
        igSmartPointer< ::igObject> items(createMetaObjectList());
        insertHeld(self->items, index, HeldWord(items));
        igSmartPointer< ::igObject> names(createStringRefList());
        insertHeld(self->names, index, HeldWord(names));
    }
    int slot;
    L *names = self->names->data[index];
    {
        StringRef copy(name);
        slot = FUN_00229e20(names, (int *)&copy);
    }
    ::igTDataList< ::igObject *> *items = (::igTDataList< ::igObject *> *)self->items->data[index];
    if (slot == -1) {
        {
            StringRef copy(name);
            slot = FUN_0022a740((int)names, (void **)&copy);
        }
        insertHeld(items, slot, HeldWord(item));
    } else {
        if (item != 0) item->_refCount = item->_refCount + 1;
        ::igObject *old = items->_data[slot];
        ::igObject::release(old);
        if (items->_count != 0 && slot >= 0 && slot < items->_count) {
            items->_data[slot] = item;
        }
    }
}
}
}

int FUN_0022a740(int arg0, void **arg1) {
    int temp_v0;
    void *temp_v1;

    temp_v1 = *arg1;
    if (temp_v1 != 0) {
        *(int *)((char *)(temp_v1) - 4) = (int) (*(int *)((char *)(temp_v1) - 4) + 1);
    }
    temp_v0 = FUN_0022cb80((List *)arg0, (int **)arg1);
    List_InsertWords((igDataList *)arg0, temp_v0, 1, arg1);
    return temp_v0;
}

namespace Gap {
namespace Opt {

void igItemInterface::appendInterfaceForTypes(const igStringRef &interfaceName, igMetaObject *interfaced, igMetaObject *item)
{
    ::ItemInterface *self = (::ItemInterface *)this;
    const StringRef_2 &name = (const StringRef_2 &)interfaceName;
    int a2 = (int)interfaced;
    int a3 = (int)item;
    igSmartPointer<Iterator> it(makeIterator(IteratorType()));
    FUN_0022a8d0((S0 *)it.p, (S1 *)a2);
    for (;;) {
        int v = FUN_0022a950((S22 *)it.p);
        if (((v != 0) ^ 1) != 0) break;
        { StringRef_2 copy(name); self->vX(copy, v, a3); }
        FUN_0022a9b0((S22a9d0 *)it.p);
    }
}
}
}

void FUN_0022a8d0(S0 *arg0, S1 *arg1) {
    S_temp_a0 *temp_a0;
    if (arg1 != 0) {
        arg1->f4 = (int)((int) (arg1->f4 + 1));
    }
    temp_a0 = (S_temp_a0 *)(arg0->f8);
    if (temp_a0 != 0) {
        temp_a0->f4 = (int)((int) (temp_a0->f4 - 1));
        if (((unsigned long long) ((long long) temp_a0->f4 << 0x29) >> 0x29) == 0) {
            igObject_Destroy((igObject *)temp_a0);
        }
    }
    arg0->f8 = (int)(arg1);
    arg0->fC = 0;
    FUN_0022a950((S22 *)arg0);
}

int FUN_0022a950(struct S22 *arg0) {
    int temp_s0;
    temp_s0 = arg0->c;
    if ((temp_s0 >= igMetaObject_CountTree((igMetaObject *)arg0->b)) || (temp_s0 < 0)) {
        return 0;
    }
    return (int)igMetaObject_GetTreeNode((igMetaObject *)arg0->b, temp_s0);
}

int FUN_0022a9b0(struct S22a9d0 *arg0) {
    return FUN_0022a9d0(arg0) != 0;
}

int FUN_0022a9d0(struct S22a9d0 *arg0) {
    arg0->f += 1;
    return FUN_0022a950((S22 *)arg0);
}

void FUN_0022a9e0(S0 *arg0, S1 *arg1) {
    S_temp_a0 *temp_a0;
    if (arg1 != 0) {
        arg1->f4 = (int)((int) (arg1->f4 + 1));
    }
    temp_a0 = (S_temp_a0 *)(arg0->f8);
    if (temp_a0 != 0) {
        temp_a0->f4 = (int)((int) (temp_a0->f4 - 1));
        if (((unsigned long long) ((long long) temp_a0->f4 << 0x29) >> 0x29) == 0) {
            igObject_Destroy((igObject *)temp_a0);
        }
    }
    arg0->f8 = (int)(arg1);
    arg0->fC = 0;
    FUN_0022aa60((B *)arg0);
}

int FUN_0022aa60(struct B *arg0) {
    struct A *a;
    int i;
    a = *(struct A **)((char *)arg0->p + 40);
    i = arg0->idx;
    if ((i >= a->cnt) || (i < 0)) {
        return 0;
    }
    return a->arr[i];
}

void FUN_0022aab0(struct S_4 *arg0) {
    arg0->x++;
    FUN_0022aa60((B *)arg0);
}

namespace Gap {
namespace Opt {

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

int igIterateGraph::next() {
    return getNext() != 0;
}

int igIterateGraph::isNotLast() {
    return _currentPath->getCount() > 0;
}

Gap::Sg::igNode *igIterateGraph::getNextOfType(igMetaObject *meta) {
    Gap::Sg::igNode *node = getNext();

    while (isNotLast() != 0) {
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

int igLockInterface::isLocked(igObject *instance)
{
    Lock *found;
    igSmartPointer<Rc> iterator(createIterator());
    FUN_0022a8d0((S0 *)iterator.p, (S1 *)igLockBase::getClassTypeSafe());
    for (;;) {
        found = (Lock *)FUN_0022a950((S22 *)iterator.p);
        if (((found != 0) ^ 1) != 0) {
            break;
        }
        FUN_0022a9d0((S22a9d0 *)iterator.p);
        LockRef lock;
        lock.attach((Lock *)igMetaObject_CreateInstanceDefaultRef((igMetaObject *)found).get());
        if (lock.get() == 0) {
            continue;
        }
        setupInterfaced((igInterfaced *)lock.get());
        if (lock.get()->tryLock((int)instance) != 0) {
            return 1;
        }
    }
    return 0;
}

int igLogInterface::fflush(void *stream)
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

/* IgMessageInterface slot 13: run the base-class hook (Gap::Core::igObject::vfunc_11, a bare
 * return), then point _messageInterface at the object itself: the message interface is its own
 * message-interface member. */

namespace Gap {
namespace Opt {

void igMessageInterface::resetFields(int flags) {
    igObject::resetFields(flags);
    _messageInterface = this;
}
}
}

void FUN_0022b470(int arg0, int arg1) {
    igOptBase_ConfigureFields((A_2 *)arg0, *(int *)((char *)(arg0) + 32), (B_2 *)*(int *)((char *)(arg0) + 8), arg1);
}

static inline Iterator *createGraphIterator() {
    Tag tag = Tag();
    return (Iterator *)Gap::Opt::igIterateGraph::_instantiateFromPool(0);
}

/* Reject a graph the optimizer cannot handle: an igSegment or an IS_DYNAMIC (flag 0x40) object.
 * The walk never re-reads the current node after advancing, so only the root is tested. */
extern "C" int igOptimizer_CheckGraph(B_2 *log, int root) {
    igSmartPointer<Iterator> it(createGraphIterator());
    ((Gap::Opt::igIterateGraph *)it.get())->begin((Gap::Sg::igNode *)root);
    Gap::Sg::igNode *node = ((Gap::Opt::igIterateGraph *)it.get())->getCurrent();
    for (; ((Gap::Opt::igIterateGraph *)it.get())->isNotLast() != 0; ((Gap::Opt::igIterateGraph *)it.get())->next()) {
        if (node->isOfType(Gap::Sg::igSegment::getClassTypeSafe()) != 0) {
            log->put("The optimization doesn't support igSegment\n");
            return 0;
        }
        if (node->_flags & 0x40) {
            log->put("The optimization doesn't support the IS_DYNAMIC flag\n");
            return 0;
        }
    }
    return 1;
}

void FUN_0022b610(B_2 *log, int root) {
    igOptimizer_CheckGraph(log, root);
}

class NamedObject : public igMetaTyped {
public:
    unsigned int _refCount;
    char *_name;
};
typedef igTDataList<NamedObject *> NamedObjectList;
struct OptObjectSource { char pad[16]; NamedObjectList *objects; };
struct OptContext { char pad[40]; OptObjectSource *source; NamedObjectList *skipped; };
class OptPass {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20();
    virtual void log(const char *format, ...);
    virtual void d22(); virtual void d23(); virtual void d24();
    virtual bool applyTo(NamedObject *object);
    virtual void d26();
    virtual bool accepts(NamedObject *object);
    unsigned int _refCount;
    OptContext *_context;
};

static inline Rc *createObjectList(Tag) {
    return (Rc *)Gap::Core::igInfoList::_instantiateFromPool(0);
}

/* Run the pass over a snapshot of the context's objects, skipping the excluded ones;
 * logs `<type> named "<name>":` before each and returns whether every application succeeded. */
extern "C" bool igOptPass_ApplyToObjects(OptPass *self) {
    OptContext *context = self->_context;
    OptObjectSource *source = context->source;
    igSmartPointer<Rc> objects(createObjectList(Tag()));
    for (int i = 0, n = source->objects->count(); i < n; i++) {
        ((Gap::Core::igObjectList *)objects.p)->append((Gap::Core::igObject *)source->objects->_data[i]);
    }
    bool ok = true;
    int count = ((NamedObjectList *)objects.p)->count();
    for (int j = 0; j < count; j++) {
        NamedObjectList *skipped = context->skipped;
        NamedObject *object = ((NamedObjectList *)objects.p)->_data[j];
        if (skipped->find(object) < 0 && self->accepts(object)) {
            char *name = object->_name ? object->_name : emptyString;
            self->log("%s named \"%s\":\n", ((igMetaObject *)object->getMetaObject())->_name, name);
            bool applied = self->applyTo(object);
            ok = ok && applied;
        }
    }
    return ok;
}

bool FUN_0022b820(int arg0, int arg1) {
    if (((Gap::Core::igObject *)arg1)->isOfType(Gap::Sg::igSceneInfo::getClassMeta()) != 0) {
        return FUN_0022bac0((void *)arg1, (void *)arg0);
    }
    if (((Gap::Core::igObject *)arg1)->isOfType(Gap::Sg::igAnimationDatabase::getClassMeta()) != 0) {
        return FUN_0022b910((Own *)arg1, (V *)arg0);
    }
    return 0;
}

void FUN_0022b8a0(void **arg0, void *arg1) {
    if (((Gap::Core::igObject *)arg1)->isOfType(Gap::Sg::igSceneInfo::getClassMeta()) != 0) {
        ((DW4VC_132_1 *)(arg0))->vX((int)(*(int *)((char *)(arg1) + 20)));
        return;
    }
    ((Gap::Core::igObject *)arg1)->isOfType(Gap::Sg::igAnimationDatabase::getClassMeta());
}

extern "C" bool FUN_0022b910(Own *arg0, V *arg1) {
    bool r;
    bool ok;
    Lst *l;
    int n;
    int i;
    T_5 *t;
    ok = true;
    l = arg0->f28;
    n = l->count;
    for (i = 0; i < n; i++) {
        igSmartPointer<T_5> held;
        t = l->data[i]->held;
        held = t;
        if (arg1->v31(held.p)) {
            r = arg1->v26(held);
            storeHeld(l, i, held);
            ok = ok || r;
        }
    }
    return ok;
}

bool FUN_0022bac0(void *arg0, void *arg1) {
    RT *r = ((Arg0 *)arg0)->ref;
    bool res;
    if (r) ++r->references;
    if (((C132 *)arg1)->vX(r) != 0) {
        res = ((C112 *)arg1)->vX(&r);
        ((Gap::Sg::igSceneInfo *)arg0)->setSceneGraph((Gap::Sg::igNode *)r);
        RT::rel(r);
        return res;
    }
    RT::rel(r);
    return 0;
}

namespace Gap {
namespace Opt {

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

void igInterfaced_CopyField(int *result, igMetaField *sourceField, const char *source, igMetaField *destField, char *dest) {
    if (igInterfaced_CopyBoolField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyCharField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyDoubleField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyEnumField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyFloatField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyIntField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyLongField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyMemoryRefField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyObjectRefField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyRawRefField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyShortField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyStringField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyUnsignedCharField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyUnsignedIntField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyUnsignedLongField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyUnsignedShortField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyMatrix44dField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyMatrix44fField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyVec2dField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyVec2fField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyVec3dField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyVec3fField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyVec3ucField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyVec4dField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyVec4fField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else if (igInterfaced_CopyVec4ucField(sourceField, source, destField, dest, 0) & 0xFF) {
        *result = g_resultSuccess.v;
    } else {
        *result = ((const int *)&g_resultSuccess)[2];
    }
}

static inline const char *stringObjText(const igStringObj &string) {
    if (string._buffer == 0) {
        return g_stringObjEmptyText;
    }
    return (const char *)string._buffer;
}

static inline igStringObj *createStringObj() {
    Tag tag = Tag();
    return (igStringObj *)igStringObj_Create(0);
}

static inline void *internString(const char *text) {
    if (text == 0) {
        return 0;
    }
    if (g_stringPool == 0) {
        StringPool *pool = (StringPool *)StringPool_Allocate(0x10);
        if (pool != 0) {
            pool = StringPool_Construct(pool);
        }
        g_stringPool = pool;
    }
    return StringPool_Intern(g_stringPool, text);
}

/* Reads one field of object from the registry entry key in section, by the field's type (int, enum,
 * unsigned int, float, bool, string, or a reference to a meta-object by name), and logs the value
 * read. Returns whether the field was set. */
static inline void assignToken(igMetaField *field, void *object, const RecoveryString &token) {
    igStringMetaField_AssignRetainedToken((igStringMetaField *)field, object, (char **)&token);
}

extern "C" int igOptBase_ConfigureField(igRegistry *registry, B_2 *log, igStringObj *key, int section, igMetaField *field, void *object) {
    if (((Gap::Core::igObject *)field)->isOfType(Gap::Core::igIntMetaField::getClassMeta()) != 0) {
        int value;
        if (((Gap::Core::igRegistry *)registry)->getValue(section, stringObjText(*key), value, 0, 0)) {
            *(int *)((char *)object + field->_offset) = value;
            log->put("(%s:%d) ", stringObjText(*key), value);
            return true;
        }
    }
    if (((Gap::Core::igObject *)field)->isOfType(Gap::Core::igEnumMetaField::getClassMeta()) != 0) {
        int value;
        if (((Gap::Core::igRegistry *)registry)->getValue(section, stringObjText(*key), value, 0, 0)) {
            *(int *)((char *)object + field->_offset) = value;
            log->put("(%s:%d) ", stringObjText(*key), value);
            return true;
        }
    }
    if (((Gap::Core::igObject *)field)->isOfType(Gap::Core::igUnsignedIntMetaField::getClassMeta()) != 0) {
        int value;
        if (((Gap::Core::igRegistry *)registry)->getValue(section, stringObjText(*key), value, 0, 0)) {
            if (value < 0) {
                printf("(%s:%d skipped: not >0!) ", stringObjText(*key), value);
            }
            *(int *)((char *)object + field->_offset) = value;
            log->put("(%s:%d) ", stringObjText(*key), value);
            return true;
        }
    }
    if (((Gap::Core::igObject *)field)->isOfType(Gap::Core::igFloatMetaField::getClassMeta()) != 0) {
        float value;
        if (((Gap::Core::igRegistry *)registry)->getValue(section, stringObjText(*key), value, 0.0f, 0)) {
            *(float *)((char *)object + field->_offset) = value;
            log->put("(%s:%f) ", stringObjText(*key), value);
            return true;
        }
    }
    if (((Gap::Core::igObject *)field)->isOfType(Gap::Core::igBoolMetaField::getClassMeta()) != 0) {
        bool value;
        if (((Gap::Core::igRegistry *)registry)->getValue(section, stringObjText(*key), *(unsigned char *)&value, 0, 0)) {
            *(bool *)((char *)object + field->_offset) = value;
            log->put("(%s:%s) ", stringObjText(*key), value ? "true" : "false");
            return true;
        }
    }
    if (((Gap::Core::igObject *)field)->isOfType(Gap::Core::igStringMetaField::getClassMeta()) != 0) {
        igSmartPointer<igStringObj> value(createStringObj());
        if (((Gap::Core::igRegistry *)registry)->getValue(section, stringObjText(*key), value, "", 0)) {
            assignToken(field, object, RecoveryString(internString(stringObjText(*value))));
            log->put("(%s:%s) ", stringObjText(*key), stringObjText(*value));
            return true;
        }
    }
    if (((Gap::Core::igObject *)field)->isOfType(Gap::Core::igObjectRefMetaField::getClassMeta()) != 0) {
        if ((igMetaObject *)((igObjectRefMetaField *)field)->_metaObject == g_igMetaObject_metaObject) {
            igSmartPointer<igStringObj> value(createStringObj());
            if (((Gap::Core::igRegistry *)registry)->getValue(section, stringObjText(*key), value, "", 0)) {
                igMetaObject *meta = (igMetaObject *)igObjectSystem_FindMetaByNameDefault(stringObjText(*value));
                if (meta != 0) {
                    ((Gap::Core::igObjectRefMetaField *)field)->set((Gap::Core::igObject *)object, (Gap::Core::igObject *)meta);
                    log->put("(%s:%s) ", stringObjText(*key), stringObjText(*value));
                } else {
                    log->put("(%s:%s not found) ", stringObjText(*key), stringObjText(*value));
                }
                return true;
            }
        }
    }
    return false;
}

extern "C" int igOptBase_ConfigureFields(A_2 *arg0, int arg1, B_2 *arg2, int arg3) {
    bool found;
    Lst_2 *l;
    unsigned int n;
    unsigned int i;
    char *nm;
    Ent *e;
    igSmartPointer<Rc_2> buffer((Rc_2 *)igStringObj_Create(0), AdoptReference());
    l = arg0->getObj()->lst;
    found = 0;
    i = 0;
    n = l->count;
    for (; i < n; i++) {
        e = l->arr[i];
        nm = e->name;
        igStringObj_Set((igStringObj *)buffer.p, nm);
        if (igOptBase_ConfigureField((igRegistry *)arg1, arg2, (igStringObj *)buffer.p, arg3, (igMetaField *)e, arg0) != 0) {
            found = 1;
        } else if (*nm == 0x5f) {
            igStringObj_Set((igStringObj *)buffer.p, e->name + 1);
            if (0 != igOptBase_ConfigureField((igRegistry *)arg1, arg2, (igStringObj *)buffer.p, arg3, (igMetaField *)e, arg0)) found = 1;
        }
    }
    if (found) arg2->put("\n");
    return 1;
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
}
}

igMetaObject *FUN_0022ca10(void) {
    return Gap::Opt::igOptBase::getClassMeta();
}

namespace Gap {
namespace Opt {

void igListenerBase::dispatch(igMessageBase *message)
{

}
}
}

extern "C" int FUN_0022cb80(List *arg0, int **arg1) {
    int *x;
    RecoveryString_2 h;
    int lo = 0;
    int hi = arg0->count - 1;
    int mid;
    int **s0;
    while (lo < hi) {
        mid = (lo + hi) >> 1;
        s0 = &arg0->data[mid];
        x = *s0;
        if (x) *(int *)((char *)x - 4) = *(int *)((char *)x - 4) + 1;
        {
            int *q = h.p;
            if (q) {
                int *t = (int *)((char *)q - 8);
                int v = t[1] - 1;
                t[1] = v;
                if (0 == v) StringChunk_ReleaseHeader((StringChunk *)*t, (StringTokenHeader *)t);
            }
        }
        h.p = *s0;
        unsigned a = (unsigned)((char *)*arg1 - (char *)8);
        unsigned b = (unsigned)((char *)h.p - (char *)8);
        if (b < a) {
            lo = mid + 1;
        } else if (a < b) {
            hi = mid - 1;
        } else {
            return mid;
        }
    }
    if (arg0->count == 0) return 0;
    if ((unsigned)((char *)arg0->data[lo] - (char *)8) < (unsigned)((char *)*arg1 - (char *)8)) return 1 + lo;
    return lo;
}

/* The field when it is of the metafield class, else 0. */
template <class Field> static inline igMetaField *castField(igMetaField *field) {
    if (field != 0 && ((Gap::Core::igObject *)field)->isOfType(Field::getClassMeta()) != 0) {
        return field;
    }
    return 0;
}

/* The same for a metafield class that has no declaration yet, by its metaobject's handle. */
static inline igMetaField *castField(igMetaField *field, igMetaObject *const *meta) {
    if (field != 0 && ((Gap::Core::igObject *)field)->isOfType(*meta) != 0) {
        return field;
    }
    return 0;
}

int igInterfaced_CopyVec4ucField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Math::igVec4ucMetaField>(sourceField);
    igMetaField *to = castField<Gap::Math::igVec4ucMetaField>(destField);

    if (from != 0 && to != 0) {
        unsigned char *output;
        const unsigned char *input;

        input = (const unsigned char *)(source + from->_offset);
        output = (unsigned char *)(dest + to->_offset);
        output[0] = input[0];
        output[1] = input[1];
        output[2] = input[2];
        output[3] = input[3];
        return 1;
    }
    return 0;
}

int igInterfaced_CopyVec4fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Math::igVec4fMetaField>(sourceField);
    igMetaField *to = castField<Gap::Math::igVec4fMetaField>(destField);

    if (from != 0 && to != 0) {
        float *output;
        const float *input;

        input = (const float *)(source + from->_offset);
        output = (float *)(dest + to->_offset);
        output[0] = input[0];
        output[1] = input[1];
        output[2] = input[2];
        output[3] = input[3];
        return 1;
    }
    return 0;
}

int igInterfaced_CopyVec4dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField(sourceField, (igMetaObject *const *)DAT_00560f60);
    igMetaField *to = castField(destField, (igMetaObject *const *)DAT_00560f60);

    if (from != 0 && to != 0) {
        long long *output;
        const long long *input;

        input = (const long long *)(source + from->_offset);
        output = (long long *)(dest + to->_offset);
        output[0] = input[0];
        output[1] = input[1];
        output[2] = input[2];
        output[3] = input[3];
        return 1;
    }
    return 0;
}

int igInterfaced_CopyVec3ucField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField(sourceField, (igMetaObject *const *)DAT_00560f68);
    igMetaField *to = castField(destField, (igMetaObject *const *)DAT_00560f68);

    if (from != 0 && to != 0) {
        unsigned char *output;
        const unsigned char *input;

        input = (const unsigned char *)(source + from->_offset);
        output = (unsigned char *)(dest + to->_offset);
        output[0] = input[0];
        output[1] = input[1];
        output[2] = input[2];
        return 1;
    }
    return 0;
}

int igInterfaced_CopyVec3fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Math::igVec3fMetaField>(sourceField);
    igMetaField *to = castField<Gap::Math::igVec3fMetaField>(destField);

    if (from != 0 && to != 0) {
        float *output;
        const float *input;

        input = (const float *)(source + from->_offset);
        output = (float *)(dest + to->_offset);
        output[0] = input[0];
        output[1] = input[1];
        output[2] = input[2];
        return 1;
    }
    return 0;
}

int igInterfaced_CopyVec3dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField(sourceField, (igMetaObject *const *)DAT_00560f80);
    igMetaField *to = castField(destField, (igMetaObject *const *)DAT_00560f80);

    if (from != 0 && to != 0) {
        long long *output;
        const long long *input;

        input = (const long long *)(source + from->_offset);
        output = (long long *)(dest + to->_offset);
        output[0] = input[0];
        output[1] = input[1];
        output[2] = input[2];
        return 1;
    }
    return 0;
}

int igInterfaced_CopyVec2fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Math::igVec2fMetaField>(sourceField);
    igMetaField *to = castField<Gap::Math::igVec2fMetaField>(destField);

    if (from != 0 && to != 0) {
        float *output;
        const float *input;

        input = (const float *)(source + from->_offset);
        output = (float *)(dest + to->_offset);
        output[0] = input[0];
        output[1] = input[1];
        return 1;
    }
    return 0;
}

int igInterfaced_CopyVec2dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField(sourceField, (igMetaObject *const *)DAT_00560f98);
    igMetaField *to = castField(destField, (igMetaObject *const *)DAT_00560f98);

    if (from != 0 && to != 0) {
        long long *output;
        const long long *input;

        input = (const long long *)(source + from->_offset);
        output = (long long *)(dest + to->_offset);
        output[0] = input[0];
        output[1] = input[1];
        return 1;
    }
    return 0;
}

extern "C" int igInterfaced_CopyMatrix44fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Math::igMatrix44fMetaField>(sourceField);
    igMetaField *to = castField<Gap::Math::igMatrix44fMetaField>(destField);

    if (from != 0 && to != 0) {
        igMatrix44f_Copy((float *)(dest + to->_offset), (const float *)(source + from->_offset));
        return 1;
    }
    return 0;
}

int igInterfaced_CopyMatrix44dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField(sourceField, (igMetaObject *const *)DAT_00561010);
    igMetaField *to = castField(destField, (igMetaObject *const *)DAT_00561010);

    if (from != 0 && to != 0) {
        FUN_00190330((igMatrix44d *)(dest + to->_offset), (const igMatrix44d *)(source + from->_offset));
        return 1;
    }
    return 0;
}

int igInterfaced_CopyUnsignedShortField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igUnsignedShortMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igUnsignedShortMetaField>(destField);

    if (from != 0 && to != 0) {
        *(unsigned short *)(dest + to->_offset) = *(const unsigned short *)(source + from->_offset);
        return 1;
    }
    return 0;
}

int igInterfaced_CopyUnsignedLongField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igUnsignedLongMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igUnsignedLongMetaField>(destField);

    if (from != 0 && to != 0) {
        *(long long *)(dest + to->_offset) = *(const long long *)(source + from->_offset);
        return 1;
    }
    return 0;
}

int igInterfaced_CopyUnsignedIntField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igUnsignedIntMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igUnsignedIntMetaField>(destField);

    if (from != 0 && to != 0) {
        *(int *)(dest + to->_offset) = *(const int *)(source + from->_offset);
        return 1;
    }
    return 0;
}

int igInterfaced_CopyUnsignedCharField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igUnsignedCharMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igUnsignedCharMetaField>(destField);

    if (from != 0 && to != 0) {
        *(unsigned char *)(dest + to->_offset) = *(const unsigned char *)(source + from->_offset);
        return 1;
    }
    return 0;
}

int igInterfaced_CopyStringField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igStringMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igStringMetaField>(destField);

    if (from != 0 && to != 0) {
        igStringRef text(*(const igStringRef *)(source + from->_offset));
        igStringMetaField_AssignRetainedToken((igStringMetaField *)to, dest, &text.p);
        return 1;
    }
    return 0;
}

int igInterfaced_CopyShortField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igShortMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igShortMetaField>(destField);

    if (from != 0 && to != 0) {
        *(short *)(dest + to->_offset) = *(const short *)(source + from->_offset);
        return 1;
    }
    return 0;
}

int igInterfaced_CopyRawRefField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igRawRefMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igRawRefMetaField>(destField);

    if (from != 0 && to != 0) {
        *(int *)(dest + to->_offset) = *(const int *)(source + from->_offset);
        return 1;
    }
    return 0;
}

int igInterfaced_CopyObjectRefField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igObjectRefMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igObjectRefMetaField>(destField);

    if (from != 0 && to != 0) {
        ((Gap::Core::igObjectRefMetaField *)to)->set((Gap::Core::igObject *)dest, *(Gap::Core::igObject **)(source + from->_offset));
        return 1;
    }
    return 0;
}

int igInterfaced_CopyMemoryRefField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igMemoryRefMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igMemoryRefMetaField>(destField);

    if (from != 0 && to != 0) {
        *(int *)(dest + to->_offset) = *(const int *)(source + from->_offset);
        return 1;
    }
    return 0;
}

int igInterfaced_CopyLongField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igLongMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igLongMetaField>(destField);

    if (from != 0 && to != 0) {
        *(long long *)(dest + to->_offset) = *(const long long *)(source + from->_offset);
        return 1;
    }
    return 0;
}

int igInterfaced_CopyIntField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igIntMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igIntMetaField>(destField);

    if (from != 0 && to != 0) {
        *(int *)(dest + to->_offset) = *(const int *)(source + from->_offset);
        return 1;
    }
    return 0;
}

int igInterfaced_CopyFloatField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igFloatMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igFloatMetaField>(destField);

    if (from != 0 && to != 0) {
        *(float *)(dest + to->_offset) = *(const float *)(source + from->_offset);
        return 1;
    }
    return 0;
}

int igInterfaced_CopyEnumField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igEnumMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igEnumMetaField>(destField);

    if (from != 0 && to != 0) {
        *(int *)(dest + to->_offset) = *(const int *)(source + from->_offset);
        return 1;
    }
    return 0;
}

extern "C" int igInterfaced_CopyDoubleField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igDoubleMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igDoubleMetaField>(destField);

    if (from != 0 && to != 0) {
        *(long long *)(dest + to->_offset) = *(const long long *)(source + from->_offset);
        return 1;
    }
    return 0;
}

int igInterfaced_CopyCharField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igCharMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igCharMetaField>(destField);

    if (from != 0 && to != 0) {
        *(char *)(dest + to->_offset) = *(const char *)(source + from->_offset);
        return 1;
    }
    return 0;
}

int igInterfaced_CopyBoolField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int) {
    igMetaField *from = castField<Gap::Core::igBoolMetaField>(sourceField);
    igMetaField *to = castField<Gap::Core::igBoolMetaField>(destField);

    if (from != 0 && to != 0) {
        *(unsigned char *)(dest + to->_offset) = *(const unsigned char *)(source + from->_offset);
        return 1;
    }
    return 0;
}

namespace Gap {
namespace Opt {

void igItemDataBaseList::trimCapacity() {
    int count = _count;

    if (count < _capacity) {
        if (count != 0) {
            _data = (unsigned char *)realloc(_data, count * 0xC);
            _capacity = count;
            return;
        }
        free(_data);
        _data = 0;
        _capacity = _count;
    }
}

void igItemDataBaseList::destructFields() {
    int n;
    int q;
    int neg;
    int cap;
    unsigned int p;
    unsigned int e;
    unsigned int q2;
    int r;
    S_6 *list = (S_6 *)this;

    n = list->f8;
    if (!(0 > list->fC)) {
        list->f8 = 0;
    } else {
        int c = f8_of(list);
        neg = -c;
        if (c == 0) {
            cap = 0x400;
        } else {
            q = neg >> 0xA;
            if (neg < 0) {
                q = (neg + 0x3FF) >> 0xA;
            }
            cap = (q != 0) ? c + ((q + 1) << 0xA) : c * 2;
        }
        list->f10 = (unsigned int)((Gap::Core::igObject *)this)->realloc((void *)list->f10, cap * 0xC);
        list->fC = cap;
        list->f8 = 0;
    }
    p = list->f10;
    e = p + (n * 0xC);
    q2 = e;
    while (q2 < p) {
        r = FUN_00229700(0xC, q2);
        if (r != 0) {
            FUN_00229710((S_2 *)r);
        }
        q2 += 0xC;
    }
    while (p < e) {
        FUN_002297f0((S_3 *)p, -1);
        p += 0xC;
    }
    igObject::destructFields();
}
}
}

