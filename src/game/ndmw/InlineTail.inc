namespace Gap {
namespace Bec {

void beNDMWDegiData::userConstruct(int flag) {
    igObject::userConstruct(flag);
    getMeta()->getInstanceCount(true);
    if (!(flag & 0xFF)) {
        _dataSize = 0x2000;
        void *pool = getMemoryPool();
        pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleUser1);
        _data = (int)Gap::Core::igMemory::igMallocFromPool(0x2000, (igMemoryPool *)pool);
    }
}

void beNDMWDegiData::userDestruct() {
    if (_data != 0) {
        void *pool = getMemoryPool();
        pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleUser1);
        Gap::Core::igMemory::igFreeToPool((void *)_data, (igMemoryPool *)pool);
    }
    _data = 0;
    getMeta()->getInstanceCount(true);
    igObject::userDestruct();
}

void beNDMWLoadSlotPlayer::userConstruct(int flag) {
    igObject::userConstruct(flag);
    getMeta()->getInstanceCount(true);
}

void beNDMWLoadSlotPlayer::userDestruct() {
    if (_saveDataList->getCount() > 0) {
        _saveDataList->removeAll();
    }
    if (_accessPlList->getCount() > 0) {
        _accessPlList->removeAll();
    }
    getMeta()->getInstanceCount(true);
    igObject::userDestruct();
}
}
}

namespace Gap {
namespace Bec {

void beNDMWMcUtilCtrl::userConstruct(int flag) {
    igObject::userConstruct(flag);
    getMeta()->getInstanceCount(true);
    _svData->allocateData(0x8000);
}

void beNDMWMcUtilCtrl::userDestruct() {
    _svData->freeData();
    getMeta()->getInstanceCount(true);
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
        beNDMWPanelWazaInfoWork_igStringRefList_SetAll((igDataList *)getTextSetList(), (char **)&empty);
    }
    beNDMWPanelWazaInfoWork_igIntList_SetAll(getTextColorList(), &g_beNDMWPanelWazaInfoWork_textColorNoneReset);
    _panelWaza->trimCapacity();
    _panelItem->trimCapacity();
    _panelStat->trimCapacity();
}

void beNDMWPanelObjectStat::trimCapacity() {
    _playerDataList = 0;
    _playerWork = 0;
    _listFolder->removeAll();
    _listColor->removeAll();
}

void beNDMWPanelObjectItem::trimCapacity() {
    _playerDataList = 0;
    _listFolder->removeAll();
    _listColor->removeAll();
}

void beNDMWPanelObjectWaza::trimCapacity() {
    _playerDataList = 0;
    _listFolder->removeAll();
    _listColor->removeAll();
}
}
}

void beNDMWPanelWazaInfoWork_igIntList_SetAll(igIntList *list, int *value) {
    int n = list->_count;
    int *d = (int *)list->_data;
    int i;
    for (i = 0; i < n; i++) {
        d[i] = *value;
    }
}

namespace Gap {
namespace Bec {

igIntList *beNDMWPanelWazaInfoWork::getTextColorList()
{
    return _textColorList;
}
}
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
                    ((Gap::Core::igStringPoolContainer *)*header)->internalRelease((Gap::Core::igStringPoolItem *)header);
                }
            }
            i += 1;
            *slot = *token;
            slot += 1;
        } while (i < count);
    }
}

namespace Gap {
namespace Bec {

/* +40 is _textSetList, a 4-byte arena/object handle. */
igStringRefList *beNDMWPanelWazaInfoWork::getTextSetList()
{
    return _textSetList;
}
}
}

int *beNDMWPanelWazaInfoWork_igStringRef_ConstructFromText(int *ref, int text) {
    int token;
    int pool;

    if (text == 0) {
        token = 0;
    } else {
        token = ((int)Gap::Core::igInternalStringPool::getDefault()->setString((const char *)text));
    }
    *ref = token;
    return ref;
}


namespace Gap {
namespace Bec {

bool beNDMWItemBase::use(beNDMWGameRam *gameRam, int playerNo)
{
    return 0;
}

int beNDMWItemBase::pack()
{
    return 0;
}

void beNDMWItemBase::unpack(int packed)
{
}
}
}
