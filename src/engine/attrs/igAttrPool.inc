namespace Gap {
namespace Attrs {

/* The pool's shared copy of attr: the first attribute alike to it in its type's list, or a clone
 * added to that list (a new type gets its sorted slot in the meta list with an empty attribute
 * list). The non-sharable test compares the search result with 0, not -1, so attr comes back
 * unshared unless its type is the first entry of the non-sharable list.
 * matching construct: each list pointer is a named local, as searching the list in one expression loads it to another
 * register at both searches. The search for a non-sharable type goes through the list template's own sortedIndex and the
 * new list through insertHeld: sortedFind and insert each change six registers. */
igSmartPointer<igAttr> igAttrPool::getSharedAttr(igSmartPointer<igAttr> attribute)
{
    if (attribute == 0) {
        return igSmartPointer<igAttr>(0, kRetainReference);
    }
    igMetaObject *type = attribute.get()->getMeta();
    ::igTDataList<igMetaObject *> *nonSharable = (::igTDataList<igMetaObject *> *)_nonSharableMetaList.p;
    if (nonSharable->sortedIndex(type)) {
        return attribute;
    }
    igMetaObject *meta = attribute.get()->getMeta();
    igMetaObjectList *metaList = _metaList;
    int index = metaList->sortedFind(meta);
    igSmartPointer<igAttrList> list(0, kRetainReference);
    if (index == -1) {
        list = igAttrList::_instantiateRefFromPool(getMemoryPool());
        int at = _metaList->sortedAdd(meta);
        insertHeld((void *)_attributeList, at, HeldWord((igObject *)(void *)list.get()));
    } else {
        list = _attributeList->get(index);
    }
    unsigned int count = list->getCount();
    for (unsigned int i = 0; i < count; i++) {
        igSmartPointer<igAttr> item(list->get(i), kRetainReference);
        if (item.get()->isAlikeShallow(attribute.get())) {
            return item;
        }
    }
    igSmartPointer<igObject> cloned = attribute->createCopyRef(0);
    igSmartPointer<igAttr> shared = cloned;
    list->append(shared);
    return shared;
}
}
}

namespace Gap {
namespace Attrs {

igAttrPool *igAttrPool::getStaticAttrPool()
{
    if (g_igAttrPool_instance == 0) {
        igMemoryPool *pool;
        if (g_useOwnerAllocator) {
            igMemoryPool *current = igGetMemoryPool(kIGMemoryPoolHandleCurrent);
            pool = current;
        } else {
            igMemoryPool *attribute = igGetMemoryPool(kIGMemoryPoolHandleAttribute);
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
    _nonSharableMetaList->appendUnique(meta);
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
    metas[0] = igTextureBindAttr::getClassTypeSafe();
    metas[1] = igTextureAttr::getClassTypeSafe();
    metas[2] = igLightAttr::getClassTypeSafe();
    metas[3] = igLightStateAttr::getClassTypeSafe();
    for (i = 0; i < 4; i++) {
        addNonSharableType(metas[i]);
    }
}
}
}
