igMetaObject *beNDMWItemBaseList_GetMeta(void)
{
    return g_beNDMWItemBaseList_metaObject;
}

int beNDMWItemBase_Use(void) {
    return 0;
}

int beNDMWItemBase_Pack(void) {
    return 0;
}

void beNDMWItemBase_Unpack(void)
{
}

namespace Gap {
namespace Bec {

void beNDMWDegiData::userConstruct(int flag) {
    igObject::userConstruct(flag);
    igMetaObject_CountInstances(getMeta(), 1);
    if (!(flag & 0xFF)) {
        _dataSize = 0x2000;
        void *pool = getMemoryPool();
        pool = g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
        _data = (int)Memory_AllocateBufferDirect(0x2000, (igMemoryPoolView *)pool);
    }
}

void beNDMWDegiData::userDestruct() {
    if (_data != 0) {
        void *pool = getMemoryPool();
        pool = g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
        Memory_FreeBufferWithAllocator((void *)_data, (igMemoryPoolView *)pool);
    }
    _data = 0;
    igMetaObject_CountInstances(getMeta(), 1);
    igObject::userDestruct();
}

void beNDMWLoadSlotPlayer::userConstruct(int flag) {
    igObject::userConstruct(flag);
    igMetaObject_CountInstances(getMeta(), 1);
}

void beNDMWLoadSlotPlayer::userDestruct() {
    if (_saveDataList->getCount() > 0) {
        _saveDataList->removeAll();
    }
    if (_accessPlList->getCount() > 0) {
        _accessPlList->removeAll();
    }
    igMetaObject_CountInstances(getMeta(), 1);
    igObject::userDestruct();
}
}
}

igMetaObject *beNDMWMcSlotPS2_GetMeta(void)
{
    return g_beNDMWMcSlotPS2_metaObject;
}

igMetaObject *beNDMWMcSlotGC_GetMeta(void)
{
    return g_beNDMWMcSlotGC_metaObject;
}

igMetaObject *beNDMWMcSlotXbox_GetMeta(void)
{
    return g_beNDMWMcSlotXbox_metaObject;
}

igMetaObject *beNDMWMcSlotList_GetMeta(void)
{
    return g_beNDMWMcSlotList_metaObject;
}

namespace Gap {
namespace Bec {

void beNDMWMcUtilCtrl::userConstruct(int flag) {
    igObject::userConstruct(flag);
    igMetaObject_CountInstances(getMeta(), 1);
    beSaveDataDeliver_AllocateData((::beSaveDataDeliver *)_svData.p, 0x8000);
}

void beNDMWMcUtilCtrl::userDestruct() {
    beSaveDataDeliver_FreeData((::beSaveDataDeliver *)_svData.p);
    igMetaObject_CountInstances(getMeta(), 1);
    igObject::userDestruct();
}

void beNDMWLoadCtrl2CommonIntf::userDestruct() {
    if (_gameUseData->getCount() > 0) {
        _gameUseData->removeAll();
    }
    if (_flagWork->getCount() > 0) {
        _flagWork->removeAll();
    }
    igObject::userDestruct();
}
}
}

igMetaObject *beNDMWMdlEnemyInfoWork_GetMeta(void)
{
    return g_beNDMWMdlEnemyInfoWork_metaObject;
}

igMetaObject *beNDMWMdlItemInfoWork_GetMeta(void)
{
    return g_beNDMWMdlItemInfoWork_metaObject;
}

igMetaObject *beNDMWMdlPlayerInfoWork_GetMeta(void)
{
    return g_beNDMWMdlPlayerInfoWork_metaObject;
}

igMetaObject *beNDMWMdlPlayer2InfoWork_GetMeta(void)
{
    return g_beNDMWMdlPlayer2InfoWork_metaObject;
}

igMetaObject *beNDMWPanelObject_GetMeta(void) {
    return g_beNDMWPanelObject_metaObject;
}

namespace Gap {
namespace Bec {

void beNDMWPanelWazaInfoWork::userConstruct(int flag) {
    igObject::userConstruct(flag);
    _textSetList->setCapacity(0x30);
    _textSetList->setCount(0x30);
    _textSetList->setAll(igStringRef());
    _textColorList->setCapacity(0x30);
    _textColorList->setCount(0x30);
    _textColorList->setAll(-1);
}

void beNDMWPanelWazaInfoWork::trimCapacity() {
    _retIsFire = 0;
    _retWazaLabel = (const char *)0;
    _playerWork = 0;
    {
        InternedStringRef empty(0);
        beNDMWPanelWazaInfoWork_igStringRefList_SetAll((::igDataList *)beNDMWPanelWazaInfoWork_GetTextSetList((::beNDMWPanelWazaInfoWork *)this), (char **)&empty);
    }
    beNDMWPanelWazaInfoWork_igIntList_SetAll((::igIntList *)beNDMWPanelWazaInfoWork_GetTextColorList((::beNDMWPanelWazaInfoWork *)this), &g_beNDMWPanelWazaInfoWork_textColorNoneReset);
    ((igObjectDispatchView *)_panelWaza.p)->TrimCapacity();
    ((igObjectDispatchView *)_panelItem.p)->TrimCapacity();
    ((igObjectDispatchView *)_panelStat.p)->TrimCapacity();
}
}
}

void beNDMWPanelObjectStat_TrimCapacity(beNDMWPanelObjectStat *self) {
/* matching construct: locals zero-initialised and declared in the order that reproduces retail register assignment */
    igDataList *l = 0;
    int n = 0;
    int i = 0;
    const char *held = 0;
    const char **slot = 0;
    const char *tok = 0;
    int off = 0;
    igObject::release((igObject *)self->_playerDataList);
    self->_playerDataList = 0;
    igObject::release((igObject *)self->_playerWork);
    self->_playerWork = 0;
    l = (igDataList *)self->_listFolder;
    n = l->_count;
    i = 0;
    if (0 < n) {
        off = 0;
        do {
            slot = (const char **)((char *)l->_data + off);
            if (g_stringPool == 0) {
                StringPool *pool = (StringPool *)StringPool_Allocate(0x10);
                if (pool != 0) pool = StringPool_Construct(pool);
                g_stringPool = pool;
            }
            tok = ((const char *)StringPool_Intern((StringPool *)g_stringPool, 0));
            held = *slot;
            if (held != 0) {
                int *hd = (int *)held - 2;
                int cnt = ((int *)held)[-1] - 1;
                ((int *)held)[-1] = cnt;
                if (cnt == 0) StringChunk_ReleaseHeader((StringChunk *)*hd, (StringTokenHeader *)hd);
            }
            i++;
            *slot = tok;
            off += 4;
        } while (i < n);
    }
    l->_count = 0;
    ((igDataList *)self->_listColor)->_count = 0;
}

void beNDMWPanelObjectItem_TrimCapacity(beNDMWPanelObjectItem *self) {
    igObjectList *l;
    igObject::release((igObject *)self->_playerDataList);
    self->_playerDataList = 0;
    l = (igObjectList *)self->_listFolder;
    int n = l->_count;
    int i = 0;
    int off;
    int j;
    if (0 < n) {
        off = 0;
        do {
            igObject::release(*(igObject **)((char *)l->_data + off));
            i++;
            off += 4;
        } while (i < n);
    }
    int n2 = l->_count;
    int v = 0;
    if (0 < n2) {
        int lim;
        int off3;
        int off4;
        /* matching construct: hand-unrolled by 8 like the retail zero loop */
        if (n2 > 8) {
            lim = n2 - 8;
            off3 = 0;
            do {
                v += 8;
                *(int *)((char *)l->_data + off3) = 0;
                *(int *)((char *)l->_data + off3 + 4) = 0;
                *(int *)((char *)l->_data + off3 + 8) = 0;
                *(int *)((char *)l->_data + off3 + 12) = 0;
                *(int *)((char *)l->_data + off3 + 16) = 0;
                *(int *)((char *)l->_data + off3 + 20) = 0;
                *(int *)((char *)l->_data + off3 + 24) = 0;
                *(int *)((char *)l->_data + off3 + 28) = 0;
                off3 += 32;
            } while (v < lim);
        }
        off4 = v * 4;
        if (v < n2) {
            do {
                v++;
                *(int *)((char *)l->_data + off4) = 0;
                off4 += 4;
            } while (v < n2);
        }
    }
    l->_count = 0;
    ((igDataList *)self->_listColor)->_count = 0;
}

void beNDMWPanelObjectWaza_TrimCapacity(beNDMWPanelObjectWaza *self) {
    igObjectList *l;
    igObject::release((igObject *)self->_playerDataList);
    self->_playerDataList = 0;
    l = (igObjectList *)self->_listFolder;
    int n = l->_count;
    int i = 0;
    int off;
    int j;
    if (0 < n) {
        off = 0;
        do {
            igObject::release(*(igObject **)((char *)l->_data + off));
            i++;
            off += 4;
        } while (i < n);
    }
    int n2 = l->_count;
    int v = 0;
    if (0 < n2) {
        int lim;
        int off3;
        int off4;
        if (n2 > 8) {
            lim = n2 - 8;
            off3 = 0;
            do {
                v += 8;
                *(int *)((char *)l->_data + off3) = 0;
                *(int *)((char *)l->_data + off3 + 4) = 0;
                *(int *)((char *)l->_data + off3 + 8) = 0;
                *(int *)((char *)l->_data + off3 + 12) = 0;
                *(int *)((char *)l->_data + off3 + 16) = 0;
                *(int *)((char *)l->_data + off3 + 20) = 0;
                *(int *)((char *)l->_data + off3 + 24) = 0;
                *(int *)((char *)l->_data + off3 + 28) = 0;
                off3 += 32;
            } while (v < lim);
        }
        off4 = v * 4;
        if (v < n2) {
            do {
                v++;
                *(int *)((char *)l->_data + off4) = 0;
                off4 += 4;
            } while (v < n2);
        }
    }
    l->_count = 0;
    ((igObjectList *)self->_listColor)->_count = 0;
}

void beNDMWPanelWazaInfoWork_igIntList_SetAll(igIntList *list, int *value) {
    int n = list->_count;
    int *d = (int *)list->_data;
    int i;
    for (i = 0; i < n; i++) {
        d[i] = *value;
    }
}

int beNDMWPanelWazaInfoWork_GetTextColorList(beNDMWPanelWazaInfoWork *p)
{
    return p->_textColorList;
}

void beNDMWPanelWazaInfoWork_igStringRefList_SetAll(igDataList *list, char **token) {
    int *header;
    int count;
    int refCount;
    char **slot;
    int i;
    char *shared;
    char *held;

    count = list->_count;
    slot = (char **)list->_data;
    i = 0;
    if (0 < count) {
        do {
            shared = *token;
            if (shared != 0) {
                *(int *)(shared - 4) = *(int *)(shared - 4) + 1;
            }
            held = *slot;
            if (held != 0) {
                header = (int *)(held - 8);
                refCount = *(int *)(held - 4) - 1;
                *(int *)(held - 4) = refCount;
                if (refCount == 0) {
                    StringChunk_ReleaseHeader((StringChunk *)*header, (StringTokenHeader *)header);
                }
            }
            i += 1;
            *slot = *token;
            slot += 1;
        } while (i < count);
    }
}

/* +40 is _textSetList, a 4-byte arena/object handle. */
int beNDMWPanelWazaInfoWork_GetTextSetList(beNDMWPanelWazaInfoWork *p)
{
    return p->_textSetList;
}

int *beNDMWPanelWazaInfoWork_igStringRef_ConstructFromText(int *ref, int text) {
    int token;
    int pool;

    if (text == 0) {
        token = 0;
    } else {
        if (g_stringPool == 0) {
            pool = (int)StringPool_Allocate(0x10);
            if (pool != 0) {
                pool = (int)StringPool_Construct((StringPool *)pool);
            }
            g_stringPool = (StringPool *)pool;
        }
        token = ((int)StringPool_Intern(g_stringPool, (const char *)text));
    }
    *ref = token;
    return ref;
}

igMetaObject *beNDMWWindowCtrl_GetMeta(void)
{
    return g_beNDMWWindowCtrl_metaObject;
}

igMetaObject *beNDMWWindow_GetMeta(void)
{
    return g_beNDMWWindow_metaObject;
}

igMetaObject *beNDMWWindowList_GetMeta(void)
{
    return g_beNDMWWindowList_metaObject;
}

igMetaObject *beNDMWItemBaseList_GetElementMeta(void)
{
    return g_beNDMWItemBase_metaObject;
}

igMetaObject *beNDMWMcSlotList_GetElementMeta(void)
{
    return g_beNDMWMcSlot_metaObject;
}

igMetaObject *beNDMWWindowList_GetElementMeta(void)
{
    return g_beNDMWWindow_metaObject;
}

