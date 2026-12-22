namespace Gap {
namespace Attrs {

/* The pool's shared copy of an attribute: the first one alike in the list of its type, or a clone added to that list.
 * A bug of the original: the search for a non-sharable type is tested against 0 instead of -1, so the attribute comes back
 * unshared unless its type is the first of the non-sharable ones.
 * matching construct: sortedIndex and insertHeld in the place of sortedFind and insert, which change six registers each. */
igSmartPointer<igAttr> igAttrPool::getSharedAttr(igSmartPointer<igAttr> attribute)
{
    if (attribute == 0) {
        return 0;
    }
    igMetaObject *type = attribute.get()->getMeta();
    ::igTDataList<igMetaObject *> *nonSharable = (::igTDataList<igMetaObject *> *)_nonSharableMetaList.p;
    if (nonSharable->sortedIndex(type)) {
        return attribute;
    }
    igMetaObject *meta = attribute.get()->getMeta();
    igMetaObjectList *metaList = _metaList;
    int index = metaList->sortedFind(meta);
    igSmartPointer<igAttrList> list(0);
    if (index == -1) {
        list = igAttrList::_instantiateRefFromPool(getMemoryPool());
        int at = _metaList->sortedAdd(meta);
        insertHeld(_attributeList, at, HeldWord(list.get()));
    } else {
        list = _attributeList->get(index);
    }
    unsigned int count = list->getCount();
    for (unsigned int i = 0; i < count; i++) {
        igSmartPointer<igAttr> item(list->get(i));
        if (item.get()->isAlikeShallow(attribute.get())) {
            return item;
        }
    }
    igSmartPointer<igObject> cloned = attribute->createCopyRef(kShallowCopy);
    igSmartPointer<igAttr> shared = cloned;
    list->append(shared);
    return shared;
}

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

void igAttrPool::userResetFields(bool resetPersistent)
{
    igMetaObject *metas[4];

    igObject::userResetFields(resetPersistent);
    clearBytes((char *)metas, sizeof(metas));
    metas[0] = igTextureBindAttr::getClassTypeSafe();
    metas[1] = igTextureAttr::getClassTypeSafe();
    metas[2] = igLightAttr::getClassTypeSafe();
    metas[3] = igLightStateAttr::getClassTypeSafe();
    for (int i = 0; i < 4; i++) {
        addNonSharableType(metas[i]);
    }
}
}
}
