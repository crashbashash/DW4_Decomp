/* Inserts object into the sorted list at its place and returns that index. */
template <class T> static inline int insertObjectSorted(void *list, T *object) {
    RetainedWord<T> word(object);
    int index = igObjectList_BinaryInsert((igObjectList *)list, (igObject *const *)&word);
    List_InsertWords((igDataList *)list, index, 1, &word);
    return index;
}

namespace Gap {
namespace Attrs {

/* The pool's shared copy of attr: the first attribute alike to it in its type's list, or a clone
 * added to that list (a new type gets its sorted slot in the meta list with an empty attribute
 * list). The non-sharable test compares the search result with 0, not -1, so attr comes back
 * unshared unless its type is the first entry of the non-sharable list.
 * matching construct: each list pointer is a named local; searching the list in one expression loads it to another
 * register at both searches. */
igSmartPointer<igAttr> igAttrPool::getSharedAttr(igSmartPointer<igAttr> attribute)
{
    if (attribute == 0) {
        return igSmartPointer<igAttr>(0, kRetainReference);
    }
    igMetaObject *type = ((igAttr *)attribute.get())->getMeta();
    ::igTDataList<igMetaObject *> *nonSharable = (::igTDataList<igMetaObject *> *)(::igMetaObjectList *)_nonSharableMetaList.p;
    if (nonSharable->sortedIndex(type)) {
        return attribute;
    }
    igMetaObject *meta = ((igAttr *)attribute.get())->getMeta();
    ::igTDataList<igMetaObject *> *metaList = (::igTDataList<igMetaObject *> *)(::igMetaObjectList *)_metaList.p;
    int index = metaList->sortedIndex(meta);
    igSmartPointer<igAttrList> list(0, kRetainReference);
    if (index == -1) {
        list = igAttrList::_instantiateRefFromPool(getMemoryPool());
        int at = insertObjectSorted((void *)(::igMetaObjectList *)_metaList.p, meta);
        insertHeld((void *)(::igAttrListList *)_attributeList, at, HeldWord((::igObject *)(void *)list.get()));
    } else {
        list = (igAttrList *)(void *)((igAttrListList *)(::igAttrListList *)_attributeList)->get(index);
    }
    unsigned int count = list->_count;
    for (unsigned int i = 0; i < count; i++) {
        igSmartPointer<igAttr> item(((igAttr **)list->_data)[i], kRetainReference);
        if (((igObject *)item.get())->isAlikeShallow((igObject *)attribute.get())) {
            return item;
        }
    }
    igObjectPointer cloned = igObject_Clone((igObjectDispatchView *)attribute.get(), 0);
    igSmartPointer<igAttr> shared = cloned;
    ((igObjectList *)list.get())->append((igObject *)shared.get());
    return shared;
}
}
}

namespace Gap {
namespace Attrs {

igAttrPool *igAttrPool::getStaticAttrPool()
{
    if (g_igAttrPool_instance == 0) {
        igMemoryPoolView *pool;
        if (g_useOwnerAllocator) {
            igMemoryPoolView *current = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleCurrent);
            pool = current;
        } else {
            igMemoryPoolView *attribute = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleAttribute);
            pool = attribute;
        }
        g_igAttrPool_instance = igAttrPool::_instantiateRefFromPool(pool);
    }
    return g_igAttrPool_instance;
}

void igAttrPool::userUnregister()
{
    g_igAttrPool_instance.clear();
}

void igAttrPool::userRegister()
{

}

void igAttrPool::addNonSharableType(igMetaObject *meta)
{
    ((igObjectList *)(::igMetaObjectList *)_nonSharableMetaList.p)->appendUnique((igObject *)meta);
}
}
}

static inline void clearBytes(char *p, unsigned int n) {
    if (p != 0) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != 0);
    }
}

namespace Gap {
namespace Attrs {

void igAttrPool::resetFields(int flag)
{
    igMetaObject *metas[4];
    int i;

    igObject::resetFields(flag);
    clearBytes((char *)metas, sizeof(metas));
    metas[0] = Gap::Attrs::igTextureBindAttr::getClassTypeSafe();
    metas[1] = Gap::Attrs::igTextureAttr::getClassTypeSafe();
    metas[2] = Gap::Attrs::igLightAttr::getClassTypeSafe();
    metas[3] = Gap::Attrs::igLightStateAttr::getClassTypeSafe();
    for (i = 0; i < 4; i++) {
        addNonSharableType(metas[i]);
    }
}
}
}
