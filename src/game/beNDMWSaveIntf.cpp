#include "dw4/support/reflected.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/beInfoData.h"
#include "dw4/game/beDBManager.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/ndmw/beNDMWDegiData.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2CommonIntf.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2ComMdlCtrl.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2DataSelIntf.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2DegiState.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2DegiStateCtrl.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2MesWin.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2SelSlot.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2TextOrder.h"
#include "dw4/game/ndmw/beNDMWLoadSavePlWork.h"
#include "dw4/game/ndmw/beNDMWLoadSlotPlayer.h"
#include "dw4/game/ndmw/beNDMWSaveIntf.h"
#include "dw4/game/ndmw/beNDMWSaveIntfCtrlData.h"
#include "dw4/game/ndmw/beNDMWSaveIntfInfo.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/beSystem.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"

/* The values of the save interface's Message enum (beNDMWSaveIntf_GetMessageEnum). */
enum SaveMessage {
    MSG_GENERATE = 0,
    MSG_LINKCOMMON = 1,
    MSG_ISENTRY = 2,
    MSG_ISRDY = 3,
    MSG_ONCTRL = 4,
    MSG_OFFCTRL = 5,
    MSG_SETSELECT_DATA = 6
};
struct ModelPlacement { float x, y, z; };
extern "C" {
ModelPlacement g_saveModelPlacement[4] = {
    {-315.0f, 240.0f, 0.0f}, {-5.0f, 240.0f, 0.0f}, {-315.0f, 20.0f, 0.0f}, {-5.0f, 20.0f, 0.0f}
};
}
struct AllocatorValue { int allocator; AllocatorValue(const AllocatorValue &o) : allocator(o.allocator) {} };
struct AccessList {
    int vtable;
    int refCount;
    int count;
    int capacity;
    int getCount() const { return count; }
};
struct ModelPos {
    float x, y, z, w;
    ModelPos(const ModelPos &o);
};
class NewDataListRef {
public:
    void *value;
    NewDataListRef(const AllocatorValue &source) : value(beBaseInfoDataList_Create(source.allocator)) {}
    ~NewDataListRef();
};
struct FreshDataList {
    static int *Assign(void *slot, int allocator) {
        NewDataListRef created(beNDMWLoadIntf2_beBaseInfoDataList_MakeAllocatorValue(beNDMWLoadIntf2_Memory_SelectAllocator(&kIGMemoryPoolHandleUser1, allocator)));
        return (int *)beNDMWLoadIntf2_igSmartPointer_beBaseInfoDataList_Assign((ObjectRefTarget **)slot, (ObjectRefTarget **)&created);
    }
};
/* bePadData::_trigger bits the save dialogue reads. */
enum PadButton {
    PAD_START = 0x0008,
    PAD_CIRCLE = 0x2000
};
/* beNDMWSaveIntfCtrlData::_st0: where one player's save dialogue stands. */
enum SaveStep {
    SAVE_OPEN = 0,
    SAVE_OPEN_WINDOW = 1,
    SAVE_ASK = 2,
    SAVE_SELECT_CARD = 4,
    SAVE_PREPARE_DATA = 5,
    SAVE_SELECT_DATA = 6,
    SAVE_ASK_CONTINUE = 7,
    SAVE_WAIT_PLAYERS = 8,
    SAVE_DONE = 9
};
/* beNDMWLoadSavePlWork::_sysStat0: what a player's work record is doing. */
enum PlayerStage {
    STAGE_DIALOGUE = 0,
    STAGE_WAIT_UTIL = 1,
    STAGE_CLOSE = 2,
    STAGE_SAVE_DATA = 3,
    STAGE_CARD_ACCESS = 4,
    STAGE_UTIL_ERROR = 6,
    STAGE_UTIL_DONE = 7,
    STAGE_RESUME = 8
};
static inline void EnterState(beNDMWSaveIntfCtrlData *c, int state) { c->_st0 = state; c->_st3 = 0; c->_st2 = 0; c->_st1 = 0; }
static inline void NextStep(beNDMWSaveIntfCtrlData *c) { c->_st1 = c->_st1 + 1; c->_st3 = 0; c->_st2 = 0; }
static inline void SetStep(beNDMWSaveIntfCtrlData *c, int step) { c->_st1 = step; c->_st3 = 0; c->_st2 = 0; }
static inline void NextSubstep(beNDMWSaveIntfCtrlData *c) { c->_st2 = c->_st2 + 1; c->_st3 = 0; }
static inline void SetSubstep(beNDMWSaveIntfCtrlData *c, int substep) { c->_st2 = substep; c->_st3 = 0; }
static inline void NextTick(beNDMWSaveIntfCtrlData *c) { c->_st3 = c->_st3 + 1; }
static inline void EnterSlotState(beNDMWLoadIntf2SelSlot *c, int state) { c->_st0 = state; c->_st3 = 0; c->_st2 = 0; c->_st1 = 0; }
static inline void EnterStage(beNDMWLoadSavePlWork *w, int stage) { w->_sysStat0 = stage; w->_sysStat3 = 0; w->_sysStat2 = 0; w->_sysStat1 = 0; }
static inline void NextStageStep(beNDMWLoadSavePlWork *w) { w->_sysStat1 = w->_sysStat1 + 1; w->_sysStat3 = 0; w->_sysStat2 = 0; }
static inline void SetStageStep(beNDMWLoadSavePlWork *w, int step) { w->_sysStat1 = step; w->_sysStat3 = 0; w->_sysStat2 = 0; }
static inline void NextStageSubstep(beNDMWLoadSavePlWork *w) { w->_sysStat2 = w->_sysStat2 + 1; w->_sysStat3 = 0; }
static inline void SetStageSubstep(beNDMWLoadSavePlWork *w, int substep) { w->_sysStat2 = substep; w->_sysStat3 = 0; }
static inline void NextStageTick(beNDMWLoadSavePlWork *w) { w->_sysStat3 = w->_sysStat3 + 1; }
static inline int TextId(const Gap::Bec::beBaseInfoRam *host, int token) { return (host->_ramNo << 0x10) | token; }
static inline int PlayerTextId(int player, int token) { return (player << 0x10) | token; }

static inline int AllEntriesReady(void *works) {
    int entryCount = 0;
    int readyCount = 0;
    int index;
    for (index = 0; index < igDataList_GetCount((igDataList *)works); index++) {
        if (beNDMWLoadSavePlWork__GetIsEntry((beNDMWLoadSavePlWork *)beNDMWLoadIntf2_beNDMWLoadSavePlWorkList_Get((igDataList *)works, index)) == 1) {
            entryCount += 1;
        }
        if (beNDMWLoadSavePlWork__GetIsRdy((beNDMWLoadSavePlWork *)beNDMWLoadIntf2_beNDMWLoadSavePlWorkList_Get((igDataList *)works, index)) == 1) {
            readyCount += 1;
        }
    }
    return entryCount == readyCount;
}
static inline void EndInterface(beNDMWLoadCtrl2CommonIntf *common) {
    int index = 0;
    common->_intfStat = 3;
    void *works = (void *)(common->_flagWork);
    for (index = 0; index < igDataList_GetCount((igDataList *)works); index++) {
        beNDMWLoadSavePlWork__SetIsCtrl((beNDMWLoadSavePlWork *)beNDMWLoadIntf2_beNDMWLoadSavePlWorkList_Get((igDataList *)works, index), 0);
    }
}

namespace Gap {
namespace Bec {

void beNDMWSaveIntf::prepare() {
    if (_padManager == 0) {
        _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
    }
}

void beNDMWSaveIntf::updateRam(beBaseInfoRam *ram) {
    ::beNDMWSaveIntfCtrlData *ctrl;
    ::beNDMWLoadIntf2ComMdlCtrl *comMdl;
    ::beNDMWLoadIntf2MesWin *mesWin;
    ::beNDMWLoadIntf2SelSlot *selSlot;
    ::beNDMWLoadCtrl2CommonIntf *common;
    ::beNDMWLoadIntf2DegiStateCtrl *degiStates;
    ::beNDMWLoadIntf2DataSelIntf *dataSel;
    int padTrigger;
    unsigned char countdownDone;
    int accessCount;
    int accessPlayer;
    int newAccessCount;
    int newAccessPlayer;
    int remaining;
    int player;
    unsigned char otherEntry;
    int index;
    int ramNo;
    int degiNo;
    ::beNDMWLoadSavePlWork *work;
    int result;
    void *playerData;
    AccessList *accessList;
    int degiIndex;
    int textId;
    int noticeText;
    int questionText;
    int slot;
    void *statusWin;
    ::beNDMWMcUtilCtrl *mcUtil;
    ::beNDMWLoadSavePlWork *errorWork;
    int cardResult;
    ::beNDMWLoadSavePlWork *selectWork;
    ::beNDMWLoadSavePlWork *cardWork;
    ::beNDMWLoadSavePlWork *waitWork;
    void *slotPlayer;

    int tref;
    if (ram->_dataList != 0) {
        tref = beNDMWLoadIntf2_igSmartPointer_beBaseInfoDataList_Get((int *)&ram->_dataList);
        if (tref == 0) {
            FreshDataList::Assign(&ram->_dataList, (int)((Gap::Core::igObject *)ram)->getMemoryPool());
        }
        ctrl = (::beNDMWSaveIntfCtrlData *)(beNDMWLoadIntf2_beBaseInfoDataList_FindProperty(beNDMWLoadIntf2_igSmartPointer_beBaseInfoDataList_Deref((int *)&ram->_dataList), (int)Gap::Core::igNamedObject::k_name, "CTRL"));
        tref = beNDMWLoadIntf2_igSmartPointer_beBaseInfoDataList_Get((int *)&ram->_dataList);
        if (tref == 0) {
            FreshDataList::Assign(&ram->_dataList, (int)((Gap::Core::igObject *)ram)->getMemoryPool());
        }
        comMdl = (::beNDMWLoadIntf2ComMdlCtrl *)(beNDMWLoadIntf2_beBaseInfoDataList_FindProperty(beNDMWLoadIntf2_igSmartPointer_beBaseInfoDataList_Deref((int *)&ram->_dataList), (int)Gap::Core::igNamedObject::k_name, "COMMDLCTRL"));
        tref = beNDMWLoadIntf2_igSmartPointer_beBaseInfoDataList_Get((int *)&ram->_dataList);
        if (tref == 0) {
            FreshDataList::Assign(&ram->_dataList, (int)((Gap::Core::igObject *)ram)->getMemoryPool());
        }
        mesWin = (::beNDMWLoadIntf2MesWin *)(beNDMWLoadIntf2_beBaseInfoDataList_FindProperty(beNDMWLoadIntf2_igSmartPointer_beBaseInfoDataList_Deref((int *)&ram->_dataList), (int)Gap::Core::igNamedObject::k_name, "MESWIN"));
        tref = beNDMWLoadIntf2_igSmartPointer_beBaseInfoDataList_Get((int *)&ram->_dataList);
        if (tref == 0) {
            FreshDataList::Assign(&ram->_dataList, (int)((Gap::Core::igObject *)ram)->getMemoryPool());
        }
        selSlot = (::beNDMWLoadIntf2SelSlot *)(beNDMWLoadIntf2_beBaseInfoDataList_FindProperty(beNDMWLoadIntf2_igSmartPointer_beBaseInfoDataList_Deref((int *)&ram->_dataList), (int)Gap::Core::igNamedObject::k_name, "SELSLOT"));
        tref = beNDMWLoadIntf2_igSmartPointer_beBaseInfoDataList_Get((int *)&ram->_dataList);
        if (tref == 0) {
            FreshDataList::Assign(&ram->_dataList, (int)((Gap::Core::igObject *)ram)->getMemoryPool());
        }
        common = (::beNDMWLoadCtrl2CommonIntf *)(beNDMWLoadIntf2_beBaseInfoDataList_FindProperty(beNDMWLoadIntf2_igSmartPointer_beBaseInfoDataList_Deref((int *)&ram->_dataList), (int)Gap::Core::igNamedObject::k_name, "COMMONINTF"));
        tref = beNDMWLoadIntf2_igSmartPointer_beBaseInfoDataList_Get((int *)&ram->_dataList);
        if (tref == 0) {
            FreshDataList::Assign(&ram->_dataList, (int)((Gap::Core::igObject *)ram)->getMemoryPool());
        }
        degiStates = (::beNDMWLoadIntf2DegiStateCtrl *)(beNDMWLoadIntf2_beBaseInfoDataList_FindProperty(beNDMWLoadIntf2_igSmartPointer_beBaseInfoDataList_Deref((int *)&ram->_dataList), (int)Gap::Core::igNamedObject::k_name, "DEGISTATECTRL"));
        tref = beNDMWLoadIntf2_igSmartPointer_beBaseInfoDataList_Get((int *)&ram->_dataList);
        if (tref == 0) {
            FreshDataList::Assign(&ram->_dataList, (int)((Gap::Core::igObject *)ram)->getMemoryPool());
        }
        dataSel = (::beNDMWLoadIntf2DataSelIntf *)(beNDMWLoadIntf2_beBaseInfoDataList_FindProperty(beNDMWLoadIntf2_igSmartPointer_beBaseInfoDataList_Deref((int *)&ram->_dataList), (int)Gap::Core::igNamedObject::k_name, "DATASELINTF"));
        beNDMWLoadIntf2ComMdlCtrl__Poll(comMdl);
        beNDMWLoadIntf2MesWin__Update(mesWin);
        padTrigger = 0;
        if (((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo)))->_isCtrl == 1) {
            padTrigger = ((::bePadData *)(_padManager->getPadForPlayer(ram->_ramNo)))->_trigger;
        }
        switch (((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo)))->_sysStat0) {
        case STAGE_WAIT_UTIL:
            countdownDone = 0;
            switch ((((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo)))->_sysStat1)) {
            case 0:
                beNDMWLoadIntf2MesWin__RequestSystemMessage(mesWin, TextId(ram, 0x51C));
                SetStageStep(((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_beNDMWLoadSavePlWorkList_Get((::igDataList *)common->_flagWork, ram->_ramNo))), 1);
                break;
            case 1:
                waitWork = (::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo));
                remaining = waitWork->_sysCount0 - 1;
                waitWork->_sysCount0 = remaining;
                if (remaining <= 0) {
                    { ::beNDMWLoadSavePlWork *work = (::beNDMWLoadSavePlWork *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo); work->_sysCount0 = 0; }
                    countdownDone = 1;
                }
                break;
            }
            if (countdownDone != 1) {
            case STAGE_DIALOGUE:
                switch (ctrl->_st0) {
                case SAVE_OPEN:
                    switch (ctrl->_st1) {
                    default: {
                        ModelPos openPos(*(ModelPos *)comMdl->_pos.vec);
                        beNDMWLoadIntf2ComMdlCtrl__StartAt(comMdl, ram->_ramNo, "j_chrselbase", "SQ_OPEN", (float *)&openPos, 1);
                        NextStep(ctrl);
                        return;
                    }
                    case 1:
                        if (beNDMWLoadIntf2ComMdlCtrl__IsOpenQueueEmpty(comMdl) == 1) {
                            NextStep(ctrl);
                            return;
                        }
                        break;
                    case 2:
                        _messenger->selectGroup("GAMERAM");
                        _messenger->appendInt(ram->_ramNo);
                        _messenger->dispatchSelected("GETPLAYER");
                        playerData = _messenger->getObject(0);
                        if (*(unsigned char *)((char *)(igProperty_GetRecordByte((::igObject *)playerData, "ISUSE")) + 12) == 1) {
                            _messenger->selectGroup("GAMERAM");
                            _messenger->appendInt(ram->_ramNo);
                            _messenger->dispatchSelected("CURRENT2BASE");
                            beNDMWDegiData__LoadFromProperties((::beNDMWDegiData *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_gameUseData, ram->_ramNo), (int)playerData);
                            EnterState(ctrl, SAVE_OPEN_WINDOW);
                            { ::beNDMWLoadSavePlWork *work = (::beNDMWLoadSavePlWork *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo); work->_isRdy = 0; }
                            { ::beNDMWLoadSavePlWork *work = (::beNDMWLoadSavePlWork *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo); work->_isEntry = 1; }
                            return;
                        }
                        if (ram->_ramNo == 0) {
                            _messenger->selectGroup("GAMERAM");
                            _messenger->appendInt(ram->_ramNo);
                            _messenger->appendString(g_playerModelRow[0].model);
                            _messenger->appendString("\202\305\202\316\202\301\202\255\202\361");
                            _messenger->dispatchSelected("GAMESTART");
                            _messenger->selectGroup("GAMERAM");
                            _messenger->appendInt(ram->_ramNo);
                            _messenger->dispatchSelected("GETPLAYER");
                            playerData = _messenger->getObject(0);
                            beNDMWDegiData__LoadFromProperties((::beNDMWDegiData *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_gameUseData, ram->_ramNo), (int)playerData);
                            return;
                        }
                        { ::beNDMWLoadSavePlWork *work = (::beNDMWLoadSavePlWork *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo); work->_isEntry = 0; }
                        EnterState(ctrl, SAVE_DONE);
                        return;
                        break;
                    }
                    break;
                case SAVE_OPEN_WINDOW:
                    switch (ctrl->_st1) {
                    case 0: {
                        ModelPos winPos(*(ModelPos *)comMdl->_pos.vec);
                        beNDMWLoadIntf2ComMdlCtrl__StartAt(comMdl, ram->_ramNo, "j_chrselmesswin", "SQ_OPEN", (float *)&winPos, 1);
                        beNDMWLoadIntf2MesWin__RequestOpen(mesWin);
                        NextStep(ctrl);
                        return;
                    }
                    case 1:
                        if (beNDMWLoadIntf2ComMdlCtrl__IsOpenQueueEmpty(comMdl) == 1) {
                            beNDMWLoadIntf2MesWin__RequestMesErase(mesWin);
                            EnterState(ctrl, SAVE_ASK);
                            return;
                        }
                        break;
                    }
                    break;
                case SAVE_ASK:
                    switch (ctrl->_st1) {
                    default:
                        beNDMWLoadIntf2MesWin__RequestQuestion(mesWin, TextId(ram, 0x502), 0);
                        NextStep(ctrl);
                        return;
                    case 1:
                        if (beNDMWLoadIntf2MesWin__GetIsCtrl(mesWin) == 0) {
                            switch (beNDMWLoadIntf2MesWin__GetCurPoint(mesWin)) {
                            case 0:
                                EnterState(ctrl, SAVE_SELECT_CARD);
                                return;
                            case 1:
                                NextStep(ctrl);
                                return;
                            }
                        }
                        break;
                    case 2:
                        switch (ctrl->_st2) {
                        case 0:
                            degiNo = ram->_ramNo;
                            statusWin = (void *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)degiStates->_statDataList, 0);
                            beNDMWLoadIntf2DegiState__RequestOpen((::beNDMWLoadIntf2DegiState *)statusWin, 1, degiNo);
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (beNDMWLoadIntf2DegiState__Update((::beNDMWLoadIntf2DegiState *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)degiStates->_statDataList, 0)) == 1) {
                                if (ram->_ramNo == 0) {
                                    player = 1;
                                    otherEntry = 0;
                                    do {
                                        if (((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, player)))->_isEntry == 1) {
                                            otherEntry = 1;
                        break;
                                        }
                                        player += 1;
                                    } while (player < 4);
                                    if ((otherEntry & 0xFF) == 1) {
                                        EnterState(ctrl, SAVE_WAIT_PLAYERS);
                                        return;
                                    }
                                    EnterState(ctrl, SAVE_ASK_CONTINUE);
                                    return;
                                }
                                EnterState(ctrl, SAVE_ASK_CONTINUE);
                                return;
                            }
                            break;
                        }
                        break;
                    }
                    break;
                case SAVE_SELECT_CARD:
                    switch (ctrl->_st1) {
                    case 0:
                        switch (ctrl->_st2) {
                        case 0:
                            beNDMWLoadCtrl2CommonIntf__RemoveAccessPlayer(common, ram->_ramNo);
                            beNDMWLoadIntf2SelSlot__Init(selSlot);
                            EnterSlotState(selSlot, 0);
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (beNDMWLoadIntf2SelSlot__Open(selSlot, -1) == 1) {
                                textId = -1;
                                switch (common->_kindHard) {
                                case 0:
                                    textId = TextId(ram, 0x1024);
                                    break;
                                case 1:
                                    textId = TextId(ram, 0x2024);
                                    break;
                                case 2:
                                    textId = TextId(ram, 0x3024);
                                    break;
                                }
                                beNDMWLoadIntf2MesWin__RequestMessage(mesWin, textId);
                                EnterSlotState(selSlot, 1);
                                NextStep(ctrl);
                                return;
                            }
                            break;
                        }
                        break;
                    case 1:
                        switch (ctrl->_st2) {
                        case 0:
                            if (beNDMWLoadIntf2SelSlot__UpdateSelection(selSlot, ((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo)))->_isCtrl, 1) == 1) {
                                if (selSlot->_isReOpenReq == 1) {
                                    NextStep(ctrl);
                                    return;
                                }
                                if (selSlot->_isCansel == 1) {
                                    NextStep(ctrl);
                                    return;
                                }
                                NextSubstep(ctrl);
                                return;
                            }
                            break;
                        case 1:
                            switch (ctrl->_st3) {
                            case 0:
                                textId = -1;
                                switch (common->_kindHard) {
                                case 0:
                                    textId = TextId(ram, 0x1004);
                                    break;
                                case 1:
                                    textId = TextId(ram, 0x2004);
                                    break;
                                case 2:
                                    textId = TextId(ram, 0x3004);
                                    break;
                                }
                                beNDMWLoadIntf2MesWin__RequestMessage(mesWin, textId);
                                beNDMWLoadCtrl2CommonIntf__StartUtilFor(common, ram->_ramNo, STAGE_CARD_ACCESS);
                                NextTick(ctrl);
                                return;
                            case 1:
                                switch (((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo)))->_utilReturn) {
                                case 0:
                                    NextStep(ctrl);
                                    return;
                                case 1:
                                case 2:
                                    textId = -1;
                                    switch (common->_kindHard) {
                                    case 0:
                                        textId = TextId(ram, 0x1024);
                                        break;
                                    case 1:
                                        textId = TextId(ram, 0x2024);
                                        break;
                                    case 2:
                                        textId = TextId(ram, 0x3024);
                                        break;
                                    }
                                    beNDMWLoadIntf2MesWin__RequestMessage(mesWin, textId);
                                    beNDMWLoadIntf2SelSlot__PublishCursor(selSlot);
                                    SetStep(ctrl, 1);
                                    return;
                                case 4:
                                    textId = -1;
                                    switch (common->_kindHard) {
                                    case 0:
                                        textId = TextId(ram, 0x1024);
                                        break;
                                    case 1:
                                        textId = TextId(ram, 0x2024);
                                        break;
                                    case 2:
                                        textId = TextId(ram, 0x3024);
                                        break;
                                    }
                                    beNDMWLoadIntf2MesWin__RequestMessage(mesWin, textId);
                                    beNDMWLoadIntf2SelSlot__PublishCursor(selSlot);
                                    SetStep(ctrl, 1);
                                    return;
                                }
                                break;
                            }
                            break;
                        }
                        break;
                    case 2:
                        switch (ctrl->_st2) {
                        case 0:
                            EnterSlotState(selSlot, 2);
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (beNDMWLoadIntf2SelSlot__Close(selSlot) == 1) {
                                if (selSlot->_isReOpenReq == 1) {
                                    EnterState(ctrl, SAVE_SELECT_CARD);
                                    return;
                                }
                                if (selSlot->_isCansel == 1) {
                                    EnterState(ctrl, SAVE_ASK);
                                    return;
                                }
                                EnterState(ctrl, SAVE_PREPARE_DATA);
                                return;
                            }
                            break;
                        }
                        break;
                    }
                    break;
                case SAVE_PREPARE_DATA:
                    switch (ctrl->_st1) {
                    case 0:
                        beNDMWLoadIntf2DataSelIntf__Init(dataSel, ram->_ramNo, 1);
                        NextStep(ctrl);
                        return;
                    case 1:
                        switch (ctrl->_st2) {
                        case 0:
                            beNDMWLoadIntf2DataSelIntf__ClearStatesFrom(dataSel, 0);
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (beNDMWLoadIntf2DataSelIntf__OpenSaveArea(dataSel, 0) == 1) {
                                EnterState(ctrl, SAVE_SELECT_DATA);
                                return;
                            }
                            break;
                        }
                        break;
                    }
                    break;
                case SAVE_SELECT_DATA:
                    switch (ctrl->_st1) {
                    case 0x0:
                        if (((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo)))->_isCutConnect == 1) {
                            SetStep(ctrl, 0x64);
                            return;
                        }
                        switch (ctrl->_st2) {
                        case 0:
                            beNDMWLoadIntf2DataSelIntf__ClearStatesFrom(dataSel, 0);
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (beNDMWLoadIntf2DataSelIntf__UpdateSelection(dataSel, 0) == 1) {
                                if (dataSel->_isCancel != 0) {
                                    NextSubstep(ctrl);
                                    return;
                                }
                                NextStep(ctrl);
                                return;
                            }
                            break;
                        case 2:
                            beNDMWLoadIntf2DataSelIntf__ClearStatesFrom(dataSel, 0);
                            NextSubstep(ctrl);
                            return;
                        case 3:
                            if (beNDMWLoadIntf2DataSelIntf__CloseAll(dataSel, 0) == 1) {
                                EnterState(ctrl, SAVE_SELECT_CARD);
                                return;
                            }
                            break;
                        }
                        break;
                    case 0x1:
                        switch (ctrl->_st2) {
                        case 0x0:
                            beNDMWLoadCtrl2CommonIntf__StartUtilFor(common, ram->_ramNo, STAGE_SAVE_DATA);
                            NextSubstep(ctrl);
                            return;
                        case 0x1:
                            switch (((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo)))->_utilReturn) {
                            case 0:
                                ctrl->_isOneSave = 1;
                                NextStep(ctrl);
                                return;
                            case 1:
                                SetSubstep(ctrl, 0x32);
                                return;
                            case 3:
                                selSlot->_isSelect = 0;
                                SetStep(ctrl, 0);
                                return;
                            case 2:
                                SetSubstep(ctrl, 0x32);
                                return;
                            }
                            break;
                        case 0x32:
                            EnterSlotState(selSlot, 2);
                            NextSubstep(ctrl);
                            return;
                        case 0x33:
                            if (beNDMWLoadIntf2SelSlot__Close(selSlot) == 1) {
                                SetStep(ctrl, 0x64);
                                return;
                            }
                            break;
                        }
                        break;
                    case 0x2:
                        if (((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo)))->_isCutConnect == 1) {
                            SetStep(ctrl, 0x64);
                            return;
                        }
                        switch (ctrl->_st2) {
                        default:
                        case 0:
                            beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, TextId(ram, 0x50B));
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (beNDMWLoadIntf2MesWin__GetIsCtrl(mesWin) == 0) {
                                NextSubstep(ctrl);
                                return;
                            }
                            break;
                        case 2:
                            beNDMWLoadIntf2MesWin__RequestQuestion(mesWin, TextId(ram, 0x50D), 0);
                            NextSubstep(ctrl);
                            return;
                        case 3:
                            if (beNDMWLoadIntf2MesWin__GetIsCtrl(mesWin) == 0) {
                                switch (beNDMWLoadIntf2MesWin__GetCurPoint(mesWin)) {
                                case 0:
                                    SetSubstep(ctrl, 5);
                                    return;
                                case 1:
                                    SetSubstep(ctrl, 4);
                                    return;
                                }
                            }
                            break;
                        case 4:
                            switch (ctrl->_st3) {
                            case 0:
                                beNDMWLoadIntf2DataSelIntf__ClearStatesFrom(dataSel, 0);
                                NextTick(ctrl);
                                return;
                            case 1:
                                if (beNDMWLoadIntf2DataSelIntf__OpenAreaCursor(dataSel, 0) == 1) {
                                    EnterState(ctrl, SAVE_SELECT_DATA);
                                    return;
                                }
                                break;
                            }
                            break;
                        case 5:
                            switch (ctrl->_st3) {
                            case 0:
                                beNDMWLoadCtrl2CommonIntf__RemoveAccessPlayer(common, ram->_ramNo);
                                beNDMWLoadIntf2DataSelIntf__ClearStatesFrom(dataSel, 0);
                                NextTick(ctrl);
                                return;
                            case 1:
                                if (beNDMWLoadIntf2DataSelIntf__CloseSaveArea(dataSel, 0) == 1) {
                                    if (ram->_ramNo == 0) {
                                        player = 1;
                                        otherEntry = 0;
                                        do {
                                            if (((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, player)))->_isEntry == 1) {
                                                otherEntry = 1;
                                                break;
                                            }
                                            player += 1;
                                        } while (player < 4);
                                        if ((otherEntry & 0xFF) == 1) {
                                            EnterState(ctrl, SAVE_WAIT_PLAYERS);
                                            return;
                                        }
                                        EnterState(ctrl, SAVE_ASK_CONTINUE);
                                        return;
                                    }
                                    EnterState(ctrl, SAVE_ASK_CONTINUE);
                                    return;
                                }
                                break;
                            }
                            break;
                        }
                        break;
                    case 0x64:
                        switch (ctrl->_st2) {
                        case 0:
                            beNDMWLoadIntf2MesWin__Cancel(mesWin);
                            beNDMWLoadIntf2DataSelIntf__ClearStatesFrom(dataSel, 0);
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (beNDMWLoadIntf2DataSelIntf__CloseAll(dataSel, 0) == 1) {
                                EnterState(ctrl, SAVE_SELECT_CARD);
                                return;
                            }
                            break;
                        }
                        break;
                    }
                    break;
                case SAVE_ASK_CONTINUE:
                    switch (ctrl->_st1) {
                    case 0:
                    default:
                        switch (ctrl->_st2) {
                        case 0:
                            beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, TextId(ram, 0x50E));
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (beNDMWLoadIntf2MesWin__GetIsCtrl(mesWin) == 0) {
                                NextSubstep(ctrl);
                                return;
                            }
                            break;
                        case 2:
                            beNDMWLoadIntf2MesWin__RequestQuestion(mesWin, TextId(ram, 0x510), 0);
                            NextSubstep(ctrl);
                            return;
                        case 3:
                            if (beNDMWLoadIntf2MesWin__GetIsCtrl(mesWin) == 0) {
                                switch (beNDMWLoadIntf2MesWin__GetCurPoint(mesWin)) {
                                case 0:
                                    EnterState(ctrl, SAVE_WAIT_PLAYERS);
                                    return;
                                case 1:
                                    NextStep(ctrl);
                                    return;
                                }
                            }
                            break;
                        }
                    break;
                    case 1:
                        switch (ctrl->_st2) {
                        case 0:
                            if (ctrl->_isOneSave == 1) {
                                SetSubstep(ctrl, 4);
                                return;
                            }
                            beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, TextId(ram, 0x527));
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (beNDMWLoadIntf2MesWin__GetIsCtrl(mesWin) == 0) {
                                NextSubstep(ctrl);
                                return;
                            }
                            break;
                        case 2:
                            beNDMWLoadIntf2MesWin__RequestQuestion(mesWin, TextId(ram, 0x529), 1);
                            NextSubstep(ctrl);
                            return;
                        case 3:
                            if (beNDMWLoadIntf2MesWin__GetIsCtrl(mesWin) == 0) {
                                switch (beNDMWLoadIntf2MesWin__GetCurPoint(mesWin)) {
                                case 0:
                                    SetSubstep(ctrl, 4);
                                    return;
                                case 1:
                                    SetSubstep(ctrl, 5);
                                    return;
                                }
                            }
                            break;
                        case 4:
                            switch (ctrl->_st3) {
                            case 0:
                                beNDMWLoadIntf2DegiState__RequestClose((::beNDMWLoadIntf2DegiState *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)degiStates->_statDataList, 0), 1);
                                beNDMWLoadIntf2ComMdlCtrl__Close(comMdl, ram->_ramNo, "j_chrselmesswin", "SQ_CLOSE", 1);
                                beNDMWLoadIntf2MesWin__RequestClose(mesWin);
                                NextTick(ctrl);
                                return;
                            case 1:
                                if ((beNDMWLoadIntf2DegiState__Update((::beNDMWLoadIntf2DegiState *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)degiStates->_statDataList, 0)) == 1) && (beNDMWLoadIntf2ComMdlCtrl__IsCloseQueueEmpty(comMdl) == 1)) {
                                    EnterState(ctrl, SAVE_DONE);
                                    { ::beNDMWLoadSavePlWork *work = (::beNDMWLoadSavePlWork *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo); work->_isEntry = 0; }
                                    { ::beNDMWLoadSavePlWork *work = (::beNDMWLoadSavePlWork *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo); work->_isRdy = 0; }
                                    return;
                                }
                                break;
                            }
                            break;
                        case 5:
                            switch (ctrl->_st3) {
                            case 0:
                                beNDMWLoadIntf2DegiState__RequestClose((::beNDMWLoadIntf2DegiState *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)degiStates->_statDataList, 0), 0);
                                NextTick(ctrl);
                                return;
                            case 1:
                                if (beNDMWLoadIntf2DegiState__Update((::beNDMWLoadIntf2DegiState *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)degiStates->_statDataList, 0)) == 1) {
                                    EnterState(ctrl, SAVE_ASK);
                                    return;
                                }
                                break;
                            }
                            break;
                        }
                    break;
                    }
                    break;
                case SAVE_WAIT_PLAYERS:
                    switch (ctrl->_st1) {
                    case 0:
                        { ::beNDMWLoadSavePlWork *work = (::beNDMWLoadSavePlWork *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo); work->_isRdy = 1; }
                        ramNo = ram->_ramNo;
                        if (ramNo == 0) {
                            if (AllEntriesReady((void *)common->_flagWork) == 1) {
                                beNDMWLoadIntf2MesWin__RequestMessage(mesWin, TextId(ram, 0x51D));
                                SetStep(ctrl, 3);
                                return;
                            }
                            beNDMWLoadIntf2MesWin__RequestMessage(mesWin, TextId(ram, 0x530));
                            NextStep(ctrl);
                            return;
                        }
                        beNDMWLoadIntf2MesWin__RequestMessage(mesWin, PlayerTextId(ramNo, 0x530));
                        NextStep(ctrl);
                        return;
                    case 1:
                        switch (ctrl->_st3) {
                        case 0:
                            if (ram->_ramNo == 0) {
                                if (AllEntriesReady((void *)common->_flagWork) == 1) {
                                    SetStep(ctrl, 3);
                                    return;
                                }
                                if (padTrigger & PAD_CIRCLE) {
                                    { ::beNDMWLoadSavePlWork *work = (::beNDMWLoadSavePlWork *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo); work->_isRdy = 0; }
                                    NextStep(ctrl);
                                    return;
                                }
                            } else {
                                if (AllEntriesReady((void *)common->_flagWork) == 1) {
                                    beNDMWLoadIntf2MesWin__RequestMessage(mesWin, TextId(ram, 0x51F));
                                    NextTick(ctrl);
                                    return;
                                }
                                if (padTrigger & PAD_CIRCLE) {
                                    { ::beNDMWLoadSavePlWork *work = (::beNDMWLoadSavePlWork *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo); work->_isRdy = 0; }
                                    NextStep(ctrl);
                                    return;
                                }
                            }
                            break;
                        case 1:
                            if (AllEntriesReady((void *)common->_flagWork) == 0) {
                                beNDMWLoadIntf2MesWin__RequestMessage(mesWin, TextId(ram, 0x530));
                                ctrl->_st3 = 0;
                                return;
                            }
                            if (padTrigger & PAD_CIRCLE) {
                                { ::beNDMWLoadSavePlWork *work = (::beNDMWLoadSavePlWork *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo); work->_isRdy = 0; }
                                NextStep(ctrl);
                                return;
                            }
                            break;
                        }
                        break;
                    case 2:
                        switch (ctrl->_st2) {
                        case 0:
                            beNDMWLoadIntf2DegiState__RequestClose((::beNDMWLoadIntf2DegiState *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)degiStates->_statDataList, 0), 2);
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (beNDMWLoadIntf2DegiState__Update((::beNDMWLoadIntf2DegiState *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)degiStates->_statDataList, 0)) == 1) {
                                EnterState(ctrl, SAVE_ASK);
                                return;
                            }
                            break;
                        }
                        break;
                    case 3:
                        switch (ctrl->_st2) {
                        case 0:
                            beNDMWLoadIntf2MesWin__RequestMessage(mesWin, TextId(ram, 0x51D));
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (padTrigger & PAD_CIRCLE) {
                                { ::beNDMWLoadSavePlWork *work = (::beNDMWLoadSavePlWork *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo); work->_isRdy = 0; }
                                SetStep(ctrl, 2);
                                return;
                            }
                            if (AllEntriesReady((void *)common->_flagWork) == 1) {
                                if (padTrigger & PAD_START) {
                                    EndInterface(common);
                                    NextSubstep(ctrl);
                                    return;
                                }
                            } else {
                                beNDMWLoadIntf2MesWin__RequestMessage(mesWin, TextId(ram, 0x530));
                                SetStep(ctrl, 1);
                                return;
                            }
                            break;
                        }
                        break;
                    }
                    break;
                case SAVE_DONE:
                    switch (ctrl->_st1) {
                    case 0:
                        ramNo = ram->_ramNo;
                        if (ramNo == 0) {
                            beNDMWLoadIntf2MesWin__RequestMessage(mesWin, PlayerTextId(ramNo, 0x51F));
                            EndInterface(common);
                        }
                        NextStep(ctrl);
                        return;
                    case 1:
                        break;
                    }
                    break;
                }
            }
            break;
        case STAGE_CLOSE:
            switch (((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo)))->_sysStat1) {
            case 0:
                switch (ctrl->_st0) {
                case SAVE_DONE:
                default:
                    SetStageStep(((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_beNDMWLoadSavePlWorkList_Get((::igDataList *)common->_flagWork, ram->_ramNo))), 1);
                    break;
                case SAVE_WAIT_PLAYERS:
                    beNDMWLoadIntf2ComMdlCtrl__Close(comMdl, ram->_ramNo, "j_chrselmesswin", "SQ_CLOSE", 1);
                    beNDMWLoadIntf2MesWin__RequestClose(mesWin);
                    beNDMWLoadIntf2DegiState__RequestConfirmClose((::beNDMWLoadIntf2DegiState *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)degiStates->_statDataList, 0));
                    SetStageStep(((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_beNDMWLoadSavePlWorkList_Get((::igDataList *)common->_flagWork, ram->_ramNo))), 2);
                    break;
                }
                beNDMWLoadIntf2ComMdlCtrl__Close(comMdl, ram->_ramNo, "j_chrselbase", "SQ_CLOSE", 1);
                return;
            case 1:
                if (beNDMWLoadIntf2ComMdlCtrl__IsCloseQueueEmpty(comMdl) == 1) {
                    { ::beNDMWLoadSavePlWork *work = (::beNDMWLoadSavePlWork *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo); work->_isClose = 1; }
                    SetStageStep(((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_beNDMWLoadSavePlWorkList_Get((::igDataList *)common->_flagWork, ram->_ramNo))), 3);
                    return;
                }
                break;
            case 2:
                if ((beNDMWLoadIntf2DegiState__Update((::beNDMWLoadIntf2DegiState *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)degiStates->_statDataList, 0)) == 1) && (beNDMWLoadIntf2ComMdlCtrl__IsCloseQueueEmpty(comMdl) == 1)) {
                    { ::beNDMWLoadSavePlWork *work = (::beNDMWLoadSavePlWork *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo); work->_isClose = 1; }
                    SetStageStep(((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_beNDMWLoadSavePlWorkList_Get((::igDataList *)common->_flagWork, ram->_ramNo))), 3);
                    return;
                }
                break;
            case 3:
                break;
            }
            break;
        case STAGE_SAVE_DATA:
            selectWork = (::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo));
            switch (selectWork->_sysStat1) {
            case 0x0:
                switch (selectWork->_sysStat2) {
                case 0:
                    beNDMWLoadIntf2DataSelIntf__ClearStatesFrom(dataSel, 0);
                    NextStageSubstep(selectWork);
                    return;
                case 1:
                    if (beNDMWLoadIntf2DataSelIntf__ShowSelectedStatus(dataSel, 0) == 1) {
                        NextStageStep(selectWork);
                        return;
                    }
                    break;
                }
                break;
            case 0x1:
                switch (selectWork->_sysStat2) {
                default:
                    if (((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo)))->_isCutConnect == 1) {
                        SetStageStep(selectWork, 0x64);
                        return;
                    }
                    switch (selectWork->_sysStat3) {
                    case 0:
                        if (((::beNDMWDegiData *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)((::beNDMWLoadSlotPlayer *)(selectWork->_haveSaveData))->_saveDataList, dataSel->_svDataSelPoint)))->_isUse == 0) {
                            beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, TextId(ram, 0x508));
                        } else {
                            beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, TextId(ram, 0x505));
                        }
                        NextStageTick(selectWork);
                        return;
                    case 1:
                        if (beNDMWLoadIntf2MesWin__GetIsCtrl(mesWin) == 0) {
                            NextStageTick(selectWork);
                            return;
                        }
                        break;
                    case 2:
                        if (((::beNDMWDegiData *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)((::beNDMWLoadSlotPlayer *)(selectWork->_haveSaveData))->_saveDataList, dataSel->_svDataSelPoint)))->_isUse == 1) {
                            beNDMWLoadIntf2MesWin__RequestQuestion(mesWin, TextId(ram, 0x50A), 0);
                        } else {
                            beNDMWLoadIntf2MesWin__RequestQuestion(mesWin, TextId(ram, 0x507), 0);
                        }
                        NextStageTick(selectWork);
                        return;
                    case 3:
                        if (beNDMWLoadIntf2MesWin__GetIsCtrl(mesWin) == 0) {
                            NextStageSubstep(selectWork);
                            return;
                        }
                        break;
                    }
                    break;
                case 1:
                    switch (selectWork->_sysStat3) {
                    case 0:
                        beNDMWLoadIntf2DataSelIntf__ClearStatesFrom(dataSel, 0);
                        NextStageTick(selectWork);
                        return;
                    case 1:
                        if (beNDMWLoadIntf2MesWin__GetCurPoint(mesWin) == 0) {
                            if (beNDMWLoadIntf2DataSelIntf__CloseStatusWindows(dataSel, 0) == 1) {
                                NextStageSubstep(selectWork);
                                return;
                            }
                        } else if (beNDMWLoadIntf2DataSelIntf__RestoreSaveArea(dataSel, 0) == 1) {
                            NextStageSubstep(selectWork);
                            return;
                        }
                        break;
                    }
                    break;
                case 2:
                    switch (beNDMWLoadIntf2MesWin__GetCurPoint(mesWin)) {
                    case 0:
                        NextStageStep(selectWork);
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x100B);
                            break;
                        case 1:
                            textId = TextId(ram, 0x200B);
                            break;
                        case 2:
                            textId = TextId(ram, 0x300B);
                            break;
                        }
                        beNDMWLoadIntf2MesWin__RequestMessage(mesWin, textId);
                        return;
                    case 1:
                        NextStageSubstep(selectWork);
                        return;
                    }
                    break;
                case 3:
                    switch (selectWork->_sysStat3) {
                    case 0:
                        beNDMWLoadIntf2DataSelIntf__ClearStatesFrom(dataSel, 0);
                        NextStageTick(selectWork);
                        return;
                    case 1:
                        if (beNDMWLoadIntf2DataSelIntf__OpenAreaCursor(dataSel, 0) == 1) {
                            EnterStage(selectWork, STAGE_UTIL_DONE);
                            selectWork->_utilReturn = 3;
                            return;
                        }
                        break;
                    }
                    break;
                }
                break;
            case 0x2:
                switch (selectWork->_sysStat2) {
                case 0:
                    switch (selectWork->_sysStat3) {
                    case 0:
                        _system_->_isResetEnable = 0;
                        beNDMWLoadIntf2SelSlot__Reset(selSlot);
                        EnterSlotState(selSlot, 0);
                        NextStageTick(selectWork);
                        return;
                    case 1:
                        if (((::beNDMWMcSlot *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)((::beNDMWMcUtilCtrl *)(common->_mcUtilCtrl))->_slot, selSlot->_mcSelPoint)))->_isConnect != 1) {
                            NextStageTick(selectWork);
                            return;
                        }
                        if (beNDMWLoadIntf2SelSlot__Open(selSlot, -1) == 1) {
                            NextStageSubstep(selectWork);
                            return;
                        }
                        break;
                    case 2:
                        if (beNDMWLoadIntf2SelSlot__Open(selSlot, -1) == 1) {
                            ((::beNDMWMcUtilCtrl *)(common->_mcUtilCtrl))->_result = 0xC;
                            _system_->_isResetEnable = 1;
                            EnterStage(selectWork, STAGE_UTIL_ERROR);
                            return;
                        }
                        break;
                    }
                    break;
                case 1:
                    switch (beNDMWLoadCtrl2CommonIntf__StepCheckMemoryCard(common, ram->_ramNo, mesWin, selSlot->_mcSelPoint, 3)) {
                    case 0:
                        break;
                    case 1:
                        NextStageSubstep(selectWork);
                        return;
                    case 2:
                        switch (((::beNDMWMcUtilCtrl *)(common->_mcUtilCtrl))->_result) {
                        case 0xC:
                        _system_->_isResetEnable = 1;
                        EnterStage(selectWork, STAGE_UTIL_ERROR);
                        return;
                        default:
                            _system_->_isResetEnable = 1;
                            EnterStage(selectWork, STAGE_UTIL_ERROR);
                            return;
                        }
                    }
                    break;
                case 2:
                    switch (beNDMWLoadCtrl2CommonIntf__StepWriteSaveData(common, ram->_ramNo, mesWin, selSlot->_mcSelPoint, dataSel->_svDataSelPoint, 3)) {
                    case 0:
                        break;
                    case 1:
                        NextStageStep(selectWork);
                        return;
                    case 2:
                        switch (((::beNDMWMcUtilCtrl *)(common->_mcUtilCtrl))->_result) {
                        case 0xC:
                        _system_->_isResetEnable = 1;
                        EnterStage(selectWork, STAGE_UTIL_ERROR);
                        return;
                        default:
                            _system_->_isResetEnable = 1;
                            EnterStage(selectWork, STAGE_UTIL_ERROR);
                            return;
                        }
                    }
                    break;
                }
                break;
            case 0x3:
                if ((selectWork->_sysStat3 == 0) && (((::beNDMWMcSlot *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)((::beNDMWMcUtilCtrl *)(common->_mcUtilCtrl))->_slot, selSlot->_mcSelPoint)))->_isConnect != 1)) {
                    selectWork->_sysStat3 = 1;
                }
                switch (selectWork->_sysStat2) {
                case 0:
                    _system_->_isResetEnable = 1;
                    EnterSlotState(selSlot, 2);
                    NextStageSubstep(selectWork);
                    return;
                case 1:
                    if (beNDMWLoadIntf2SelSlot__Close(selSlot) == 1) {
                        NextStageSubstep(selectWork);
                        return;
                    }
                    break;
                case 2:
                    beNDMWLoadIntf2DataSelIntf__ClearStatesFrom(dataSel, 0);
                    NextStageSubstep(selectWork);
                    return;
                case 3:
                    if (beNDMWLoadIntf2DataSelIntf__OpenSlotSaveArea(dataSel, 0) == 1) {
                        NextStageSubstep(selectWork);
                        return;
                    }
                    break;
                case 4:
                    beNDMWLoadIntf2DataSelIntf__ClearStatesFrom(dataSel, 0);
                    NextStageSubstep(selectWork);
                    return;
                case 5:
                    if (beNDMWLoadIntf2DataSelIntf__ShowAccessPlayers(dataSel, 0) == 1) {
                        if (selectWork->_sysStat3 == 0) {
                            EnterStage(selectWork, STAGE_UTIL_DONE);
                            selectWork->_utilReturn = 0;
                            return;
                        }
                        NextStageStep(selectWork);
                        return;
                    }
                    break;
                }
                break;
            case 0x4:
                switch (selectWork->_sysStat3) {
                case 0:
                    beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, TextId(ram, 0x50B));
                    NextStageTick(selectWork);
                    return;
                case 1:
                    if (beNDMWLoadIntf2MesWin__GetIsCtrl(mesWin) == 0) {
                        SetStageStep(selectWork, 0x64);
                        return;
                    }
                    break;
                }
                break;
            case 0x64:
                switch (selectWork->_sysStat2) {
                case 0:
                    beNDMWLoadIntf2MesWin__Cancel(mesWin);
                    NextStageSubstep(selectWork);
                    beNDMWLoadIntf2DataSelIntf__ClearStatesFrom(dataSel, 0);
                    return;
                case 1:
                    if (beNDMWLoadIntf2DataSelIntf__CloseAll(dataSel, 0) == 1) {
                        EnterStage(selectWork, STAGE_UTIL_DONE);
                        selectWork->_utilReturn = 2;
                        return;
                    }
                    break;
                }
                break;
            }
            break;
        case STAGE_CARD_ACCESS:
            cardWork = (::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo));
            switch (cardWork->_sysStat1) {
            case 0:
                switch (beNDMWLoadCtrl2CommonIntf__StepCheckMemoryCard(common, ram->_ramNo, mesWin, selSlot->_mcSelPoint, 3)) {
                case 0:
                    break;
                case 1:
                    SetStageStep(cardWork, 5);
                    return;
                case 2:
                    switch (((::beNDMWMcUtilCtrl *)(common->_mcUtilCtrl))->_result) {
                    case 2:
                        SetStageStep(cardWork, 5);
                        return;
                    case 4:
                    case 3:
                        SetStageStep(cardWork, 1);
                        return;
                    case 7:
                        SetStageStep(cardWork, 3);
                        return;
                    case 12:
                        EnterStage(cardWork, STAGE_UTIL_ERROR);
                        return;
                    default:
                        EnterStage(cardWork, STAGE_UTIL_ERROR);
                        return;
                    }
                    break;
                }
                break;
            case 1:
                if (((::beNDMWMcSlot *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)((::beNDMWMcUtilCtrl *)(common->_mcUtilCtrl))->_slot, selSlot->_mcSelPoint)))->_isConnect != 1) {
                    beNDMWLoadIntf2MesWin__Cancel(mesWin);
                    EnterStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 2;
                    return;
                }
                noticeText = -1;
                questionText = -1;
                switch (common->_kindHard) {
                case 0:
                    noticeText = TextId(ram, 0x1000);
                    questionText = TextId(ram, 0x1002);
                    break;
                case 1:
                    noticeText = TextId(ram, 0x2000);
                    questionText = TextId(ram, 0x2002);
                    break;
                case 2:
                    noticeText = TextId(ram, 0x3000);
                    questionText = TextId(ram, 0x3002);
                    break;
                }
                switch (beNDMWLoadCtrl2CommonIntf__StepNoticeQuestion(common, ram->_ramNo, mesWin, noticeText, questionText, 0, 3)) {
                case 0:
                    break;
                case 1:
                    SetStageStep(cardWork, 2);
                    return;
                case 2:
                    EnterStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 1;
                    return;
                }
                break;
            case 2:
                switch (cardWork->_sysStat2) {
                case 0:
                    _system_->_isResetEnable = 0;
                    NextStageSubstep(cardWork);
                    return;
                case 1:
                    result = beNDMWLoadCtrl2CommonIntf__StepCreateSaveFile(common, ram->_ramNo, mesWin, selSlot->_mcSelPoint, 3);
                    switch (result) {
                    case 0:
                        break;
                    case 1:
                        SetStageStep(cardWork, 5);
                        break;
                    case 2:
                        switch ((((::beNDMWMcUtilCtrl *)(common->_mcUtilCtrl))->_result) - 3) {
                        case 4:
                            SetStageStep(cardWork, 3);
                            break;
                        case 6:
                        case 7:
                            EnterStage(cardWork, STAGE_UTIL_ERROR);
                            cardWork->_utilReturn = 1;
                            break;
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                        case 5:
                        case 8:
                        case 9:
                        default:
                            EnterStage(cardWork, STAGE_UTIL_ERROR);
                            cardWork->_utilReturn = 1;
                            break;
                        }
                        break;
                    }
                    if (result != 0) {
                        _system_->_isResetEnable = 1;
                        return;
                    }
                    break;
                }
                break;
            case 3:
                if (((::beNDMWMcSlot *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)((::beNDMWMcUtilCtrl *)(common->_mcUtilCtrl))->_slot, selSlot->_mcSelPoint)))->_isConnect != 1) {
                    beNDMWLoadIntf2MesWin__Cancel(mesWin);
                    EnterStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 2;
                    return;
                }
                noticeText = -1;
                questionText = -1;
                switch (common->_kindHard) {
                case 0:
                    noticeText = TextId(ram, 0x1005);
                    questionText = TextId(ram, 0x1007);
                    break;
                case 1:
                    noticeText = TextId(ram, 0x2005);
                    questionText = TextId(ram, 0x2007);
                    break;
                case 2:
                    noticeText = TextId(ram, 0x3005);
                    questionText = TextId(ram, 0x3007);
                    break;
                }
                switch (beNDMWLoadCtrl2CommonIntf__StepNoticeQuestion(common, ram->_ramNo, mesWin, noticeText, questionText, 1, 3)) {
                case 0:
                    break;
                case 1:
                    SetStageStep(cardWork, 4);
                    return;
                case 2:
                    EnterStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 1;
                    return;
                }
                break;
            case 4:
                switch (cardWork->_sysStat2) {
                case 0:
                    textId = -1;
                    switch (common->_kindHard) {
                    case 0:
                        textId = TextId(ram, 0x1008);
                        break;
                    case 1:
                        textId = TextId(ram, 0x2008);
                        break;
                    case 2:
                        textId = TextId(ram, 0x3008);
                        break;
                    }
                    beNDMWLoadIntf2MesWin__RequestMessage(mesWin, textId);
                    _system_->_isResetEnable = 0;
                    NextStageSubstep(cardWork);
                    return;
                case 1:
                    result = beNDMWLoadCtrl2CommonIntf__StepFormatMemoryCard(common, ram->_ramNo, mesWin, selSlot->_mcSelPoint, 3);
                    switch (result) {
                    case 0:
                        break;
                    case 1:
                        SetStageStep(cardWork, 1);
                        break;
                    case 2:
                        switch ((((::beNDMWMcUtilCtrl *)(common->_mcUtilCtrl))->_result) - 3) {
                        case 9:
                            EnterStage(cardWork, STAGE_UTIL_ERROR);
                            cardWork->_utilReturn = 2;
                            break;
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                        case 7:
                        case 8:
                        default:
                            cardWork->_utilReturn = 2;
                            EnterStage(cardWork, STAGE_UTIL_ERROR);
                            break;
                        }
                        break;
                    }
                    if (result != 0) {
                        _system_->_isResetEnable = 1;
                        return;
                    }
                    break;
                }
                break;
            case 5:
                slotPlayer = (void *)(0);
                for (slot = 0; slot < ((::beNDMWLoadSlotPlayerList *)(*(int *)&common->_slotSaveData))->_count; slot++) {
                    ::beNDMWLoadSlotPlayer *candidate = (::beNDMWLoadSlotPlayer *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)(common->_slotSaveData), slot);
                    if (candidate->_connectNO == selSlot->_mcSelPoint) {
                        slotPlayer = (void *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)(common->_slotSaveData), slot));
                        break;
                    }
                }
                if (slotPlayer == 0) {
                    if (((::beNDMWMcUtilCtrl *)(common->_mcUtilCtrl))->_isUseUtil != 0) {
                        NextStageStep(cardWork);
                        return;
                    }
                } else {
                    accessList = (AccessList *)(((::beNDMWLoadSlotPlayer *)(slotPlayer))->_accessPlList);
                    accessPlayer = ram->_ramNo;
                    accessCount = accessList->count;
                    if (accessCount < accessList->capacity) {
                        accessList->count = (accessList->getCount() + 1);
                    } else {
                        ((Gap::Core::igDataList *)accessList)->resizeAndSetCount(accessCount + 1, 4);
                    }
                    ((int *)beNDMWLoadIntf2_igIntList_GetData((::igDataList *)accessList))[accessCount] = accessPlayer;
                    cardWork->_haveSaveData = (int)(slotPlayer);
                    EnterStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 0;
                    return;
                }
                break;
            case 6:
                switch (beNDMWLoadCtrl2CommonIntf__StepReadMedia(common, ram->_ramNo, mesWin, selSlot->_mcSelPoint, 3)) {
                case 0:
                    break;
                case 1:
                    EnterStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 0;
                    return;
                case 2:
                    switch ((((::beNDMWMcUtilCtrl *)(common->_mcUtilCtrl))->_result) - 3) {
                    case 4:
                        SetStageStep(cardWork, 3);
                        return;
                    case 6:
                    case 7:
                        EnterStage(cardWork, STAGE_UTIL_ERROR);
                        cardWork->_utilReturn = 1;
                        return;
                    case 5:
                        NextStageStep(cardWork);
                        return;
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 8:
                    case 9:
                    default:
                        EnterStage(cardWork, STAGE_UTIL_ERROR);
                        cardWork->_utilReturn = 1;
                        return;
                    }
                    break;
                }
                break;
            case 7:
                if (((::beNDMWMcSlot *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)((::beNDMWMcUtilCtrl *)(common->_mcUtilCtrl))->_slot, selSlot->_mcSelPoint)))->_isConnect != 1) {
                    beNDMWLoadIntf2MesWin__Cancel(mesWin);
                    EnterStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 2;
                    return;
                }
                switch (cardWork->_sysStat2) {
                case 0:
                    textId = -1;
                    switch (common->_kindHard) {
                    case 0:
                        textId = TextId(ram, 0x102B);
                        break;
                    case 1:
                        textId = TextId(ram, 0x202B);
                        break;
                    case 2:
                        textId = TextId(ram, 0x302B);
                        break;
                    }
                    beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, textId);
                    NextStageSubstep(cardWork);
                    return;
                case 1:
                    if (beNDMWLoadIntf2MesWin__GetIsCtrl(mesWin) == 0) {
                        NextStageSubstep(cardWork);
                        return;
                    }
                    break;
                case 2:
                    textId = -1;
                    switch (common->_kindHard) {
                    case 0:
                        textId = TextId(ram, 0x102C);
                        break;
                    case 1:
                        textId = TextId(ram, 0x202C);
                        break;
                    case 2:
                        textId = TextId(ram, 0x302C);
                        break;
                    }
                    beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, textId);
                    NextStageSubstep(cardWork);
                    return;
                case 3:
                    if (beNDMWLoadIntf2MesWin__GetIsCtrl(mesWin) == 0) {
                        NextStageSubstep(cardWork);
                        return;
                    }
                    break;
                case 4:
                    textId = -1;
                    switch (common->_kindHard) {
                    case 0:
                        textId = TextId(ram, 0x102D);
                        break;
                    case 1:
                        textId = TextId(ram, 0x202D);
                        break;
                    case 2:
                        textId = TextId(ram, 0x302D);
                        break;
                    }
                    beNDMWLoadIntf2MesWin__RequestQuestion(mesWin, textId, 0);
                    NextStageSubstep(cardWork);
                    return;
                case 5:
                    if (beNDMWLoadIntf2MesWin__GetIsCtrl(mesWin) == 0) {
                        switch (beNDMWLoadIntf2MesWin__GetCurPoint(mesWin)) {
                        case 0:
                            NextStageSubstep(cardWork);
                            return;
                        case 1:
                            cardWork->_utilReturn = 1;
                            EnterStage(cardWork, STAGE_UTIL_DONE);
                            return;
                        }
                    }
                    break;
                case 6:
                    {
                    igSmartPointer<beNDMWLoadSlotPlayer> newSlotPlayer(beNDMWLoadSlotPlayer::_instantiateFromPool(userPool(this)));
                    degiIndex = 0;
                    do {
                        {
                        igSmartPointer<beNDMWDegiData> degiData(beNDMWDegiData::_instantiateFromPool(userPool(this)));
                        newSlotPlayer->_saveDataList->append(degiData);
                        }
                        degiIndex += 1;
                    } while (degiIndex < 4);
                    degiIndex = 0;
                    do {
                        ((::beNDMWDegiData *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)newSlotPlayer->_saveDataList.p, degiIndex)))->_isUse = 0;
                        degiIndex += 1;
                    } while (degiIndex < 4);
                    newSlotPlayer->_connectNO = selSlot->_mcSelPoint;
                    newAccessPlayer = ram->_ramNo;
                    accessList = (AccessList *)(newSlotPlayer->_accessPlList.p);
                    newAccessCount = accessList->count;
                    if (newAccessCount < accessList->capacity) {
                        accessList->count = (accessList->getCount() + 1);
                    } else {
                        ((Gap::Core::igDataList *)accessList)->resizeAndSetCount(newAccessCount + 1, 4);
                    }
                    ((int *)beNDMWLoadIntf2_igIntList_GetData((::igDataList *)accessList))[newAccessCount] = newAccessPlayer;
                    ((Gap::Core::igObjectList *)common->_slotSaveData)->append((Gap::Core::igObject *)newSlotPlayer.get());
                    cardWork->_haveSaveData = (int)(newSlotPlayer.p);
                    }
                    cardWork->_utilReturn = 0;
                    EnterStage(cardWork, STAGE_UTIL_DONE);
                    return;
                }
                break;
            }
            break;
        case STAGE_UTIL_ERROR:
            errorWork = (::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo));
            if (common->_kindHard == 2) {
                beNDMWLoadIntf2SelSlot__UpdateSelection(selSlot, 0, 0);
            }
            switch (errorWork->_sysStat1) {
            case 0:
            switch (errorWork->_sysStat2) {
            case 0:
                mcUtil = (::beNDMWMcUtilCtrl *)(common->_mcUtilCtrl);
                if (mcUtil->_isFormatRun == 1) {
                    if (mcUtil->_result == 0xC) {
                        beNDMWLoadIntf2SelSlot__RefreshSlotMarks(selSlot, selSlot->_mcSelPoint);
                    } else {
                        beNDMWLoadIntf2SelSlot__RefreshSlotMarks(selSlot, -1);
                    }
                    textId = -1;
                    switch (common->_kindHard) {
                    case 0:
                        textId = TextId(ram, 0x100E);
                        break;
                    case 1:
                        textId = TextId(ram, 0x200E);
                        break;
                    case 2:
                        textId = TextId(ram, 0x300E);
                        break;
                    }
                    beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, textId);
                } else if (((::beNDMWMcSlot *)(beNDMWLoadIntf2_igObjectList_Get((::igDataList *)mcUtil->_slot, selSlot->_mcSelPoint)))->_isConnect == 1) {
                    cardResult = ((::beNDMWMcUtilCtrl *)(common->_mcUtilCtrl))->_result;
                    if (common->_kindHard != 2) {
                        if (cardResult == 0xC) {
                            beNDMWLoadIntf2SelSlot__RefreshSlotMarks(selSlot, selSlot->_mcSelPoint);
                        } else {
                            beNDMWLoadIntf2SelSlot__RefreshSlotMarks(selSlot, -1);
                        }
                    }
                    switch (cardResult - 3) {
                    case 4:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x1012);
                            break;
                        case 1:
                            textId = TextId(ram, 0x2012);
                            break;
                        case 2:
                            textId = TextId(ram, 0x3012);
                            break;
                        }
                        beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, textId);
                        break;
                    case 6:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x1014);
                            break;
                        case 1:
                            textId = TextId(ram, 0x2014);
                            break;
                        case 2:
                            textId = TextId(ram, 0x3014);
                            break;
                        }
                        beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, textId);
                        break;
                    case 7:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x1015);
                            break;
                        case 1:
                            textId = TextId(ram, 0x2015);
                            break;
                        case 2:
                            textId = TextId(ram, 0x3015);
                            break;
                        }
                        beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, textId);
                        break;
                    case 2:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x1010);
                            break;
                        case 1:
                            textId = TextId(ram, 0x2010);
                            break;
                        case 2:
                            textId = TextId(ram, 0x3010);
                            break;
                        }
                        beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, textId);
                        break;
                    case 3:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x1011);
                            break;
                        case 1:
                            textId = TextId(ram, 0x2011);
                            break;
                        case 2:
                            textId = TextId(ram, 0x3011);
                            break;
                        }
                        beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, textId);
                        break;
                    case 5:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x1013);
                            break;
                        case 1:
                            textId = TextId(ram, 0x2013);
                            break;
                        case 2:
                            textId = TextId(ram, 0x3013);
                            break;
                        }
                        beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, textId);
                        break;
                    case 9:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x1016);
                            break;
                        case 1:
                            textId = TextId(ram, 0x2016);
                            break;
                        case 2:
                            textId = TextId(ram, 0x3016);
                            break;
                        }
                        beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, textId);
                        break;
                    case 1:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x100F);
                            break;
                        case 1:
                            textId = TextId(ram, 0x200F);
                            break;
                        case 2:
                            textId = TextId(ram, 0x300F);
                            break;
                        }
                        beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, textId);
                        break;
                    case 0:
                    case 8:
                    default:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x100E);
                            break;
                        case 1:
                            textId = TextId(ram, 0x200E);
                            break;
                        case 2:
                            textId = TextId(ram, 0x300E);
                            break;
                        }
                        beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, textId);
                        break;
                    }
                } else {
                    if (common->_kindHard != 2) {
                        beNDMWLoadIntf2SelSlot__RefreshSlotMarks(selSlot, selSlot->_mcSelPoint);
                    }
                    textId = -1;
                    switch (common->_kindHard) {
                    case 0:
                        textId = TextId(ram, 0x1016);
                        break;
                    case 1:
                        textId = TextId(ram, 0x2016);
                        break;
                    case 2:
                        textId = TextId(ram, 0x3016);
                        break;
                    }
                    beNDMWLoadIntf2MesWin__RequestPrompt(mesWin, textId);
                }
                NextStageSubstep(errorWork);
                return;
            case 1:
                if (beNDMWLoadIntf2MesWin__GetIsCtrl(mesWin) == 0) {
                    errorWork->_utilReturn = 1;
                    EnterStage(errorWork, STAGE_UTIL_DONE);
                    return;
                }
                break;
            }
            break;
            }
            break;
        case STAGE_UTIL_DONE:
            index = 0;
            do {
                work = (::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_beNDMWLoadSavePlWorkList_Get((::igDataList *)common->_flagWork, index));
                index += 1;
                EnterStage(work, STAGE_RESUME);
            } while (index < 4);
            return;
        case STAGE_RESUME:
            beNDMWLoadIntf2MesWin__EndSystemMessage(mesWin);
            EnterStage(((::beNDMWLoadSavePlWork *)(beNDMWLoadIntf2_beNDMWLoadSavePlWorkList_Get((::igDataList *)common->_flagWork, ram->_ramNo))), 0);
            { ::beNDMWLoadSavePlWork *work = (::beNDMWLoadSavePlWork *)beNDMWLoadIntf2_igObjectList_Get((::igDataList *)common->_flagWork, ram->_ramNo); work->_isCtrl = 1; }
            break;
        }
    }
}

igMetaObject *beNDMWSaveIntf::getInfoMeta()
{
    return beNDMWSaveIntfInfo::getClassMeta();
}

void beNDMWSaveIntf::onAddRam(beBaseInfoRam *ram) {
    _messenger->registerReceiverFromInfo(ram, "SAVEINTF_ALL");
    _messenger->registerReceiver(ram, "SAVEINTF", 0, ram->_ramNo);
}

int beNDMWSaveIntf::onMessage(beBaseInfoRam *ram, beMessengerWork *message) {
    unsigned int command = _messenger->resolveEnumValue((Gap::Core::igMetaEnum *)beNDMWSaveIntf_GetMessageEnum(), message->_message);
    if (command == MSG_GENERATE) {
        if (ram->_dataList == 0) {
            igSmartPointer<beBaseInfoDataList> list(beBaseInfoDataList::_instantiateFromPool(userPool(this)));
            ram->_dataList = list;
            beSystem *system = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
            _system_ = system;
            {
                igSmartPointer<beNDMWSaveIntfCtrlData> ctrlData(beNDMWSaveIntfCtrlData::_instantiateFromPool(userPool(this)));
                ram->_dataList->append(ctrlData);
                ctrlData->_isRun = 1;
                if (ram->_ramNo == 0) {
                    ctrlData->_isRdy = 0;
                    ctrlData->_isEntry = 1;
                    ctrlData->_isCtrl = 1;
                } else {
                    ctrlData->_isRdy = 0;
                    ctrlData->_isEntry = 0;
                    ctrlData->_isCtrl = 1;
                }
            }
            _messenger->sendNamed("SAVECTRL", 0, 0, "GETCOMMON");
            ram->_dataList->append((beBaseInfoData *)_messenger->getObject(0));
            {
                igSmartPointer<beNDMWLoadIntf2TextOrder> textOrder(beNDMWLoadIntf2TextOrder::_instantiateFromPool(userPool(this)));
                textOrder->_messenger = _messenger;
                beNDMWLoadIntf2TextOrder *order = textOrder;
                order->_lua = (beLua *)_insight->getManagerByType(g_beLua_metaObject);
                ram->_dataList->append(textOrder);
            }
            {
                igSmartPointer<beNDMWLoadIntf2ComMdlCtrl> model(beNDMWLoadIntf2ComMdlCtrl::_instantiateFromPool(userPool(this)));
                ram->_dataList->append(model);
                model->_messenger = _messenger;
                int player = ram->_ramNo;
                beNDMWLoadIntf2ComMdlCtrl *modelCtrl = model;
                float x, y, z;
                z = g_saveModelPlacement[player].z;
                y = g_saveModelPlacement[player].y;
                x = g_saveModelPlacement[player].x;
                modelCtrl->_pos[0] = x;
                modelCtrl->_pos[1] = y;
                modelCtrl->_pos[2] = z;
            }
            {
                igSmartPointer<beNDMWLoadIntf2MesWin> window(beNDMWLoadIntf2MesWin::_instantiateFromPool(userPool(this)));
                window->_ramNo = ram->_ramNo;
                window->_messenger = _messenger;
                bePadManager *padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
                window->_padManager = padManager;
                ram->_dataList->append(window);
                ensureDataList(ram);
                beNDMWLoadIntf2TextOrder *textOrder = (beNDMWLoadIntf2TextOrder *)searchData(ram->_dataList, "TEXTORDER");
                window->_textOrder = textOrder;
            }
            {
                igSmartPointer<beNDMWLoadIntf2SelSlot> slots(beNDMWLoadIntf2SelSlot::_instantiateFromPool(userPool(this)));
                slots->_ramNo = ram->_ramNo;
                slots->_messenger = _messenger;
                bePadManager *padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
                slots->_padManager = padManager;
                ensureDataList(ram);
                beNDMWLoadIntf2ComMdlCtrl *comMdlCtrl = (beNDMWLoadIntf2ComMdlCtrl *)searchData(ram->_dataList, "COMMDLCTRL");
                slots->_comMdlCtrl = comMdlCtrl;
                ensureDataList(ram);
                beNDMWLoadIntf2TextOrder *textOrder = (beNDMWLoadIntf2TextOrder *)searchData(ram->_dataList, "TEXTORDER");
                slots->_textOrder = textOrder;
                ensureDataList(ram);
                beNDMWLoadCtrl2CommonIntf *commonIntf = (beNDMWLoadCtrl2CommonIntf *)searchData(ram->_dataList, "COMMONINTF");
                slots->_commonIntf = commonIntf;
                ram->_dataList->append(slots);
            }
            {
                igSmartPointer<beNDMWLoadIntf2DegiStateCtrl> stateCtrl(beNDMWLoadIntf2DegiStateCtrl::_instantiateFromPool(userPool(this)));
                {
                    igSmartPointer<beNDMWLoadIntf2DegiState> upperState(beNDMWLoadIntf2DegiState::_instantiateFromPool(userPool(this)));
                    ensureDataList(ram);
                    void *commonIntf = (void *)searchData(ram->_dataList, "COMMONINTF");
                    ensureDataList(ram);
                    void *textOrderObj = (void *)searchData(ram->_dataList, "TEXTORDER");
                    ensureDataList(ram);
                    beNDMWLoadIntf2DegiState__Init((::beNDMWLoadIntf2DegiState *)upperState.p, ram->_ramNo, (int)commonIntf, (int)textOrderObj, (int)searchData(ram->_dataList, "COMMDLCTRL"), *(int *)&_messenger, 0);
                    stateCtrl->_statDataList->append(upperState);
                }
                {
                    igSmartPointer<beNDMWLoadIntf2DegiState> lowerState(beNDMWLoadIntf2DegiState::_instantiateFromPool(userPool(this)));
                    ensureDataList(ram);
                    void *commonIntf = (void *)searchData(ram->_dataList, "COMMONINTF");
                    ensureDataList(ram);
                    void *textOrderObj = (void *)searchData(ram->_dataList, "TEXTORDER");
                    ensureDataList(ram);
                    beNDMWLoadIntf2DegiState__Init((::beNDMWLoadIntf2DegiState *)lowerState.p, ram->_ramNo, (int)commonIntf, (int)textOrderObj, (int)searchData(ram->_dataList, "COMMDLCTRL"), *(int *)&_messenger, 1);
                    stateCtrl->_statDataList->append(lowerState);
                }
                ram->_dataList->append(stateCtrl);
            }
            {
                igSmartPointer<beNDMWLoadIntf2DataSelIntf> dataSel(beNDMWLoadIntf2DataSelIntf::_instantiateFromPool(userPool(this)));
                bePadManager *padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
                dataSel->_padManager = padManager;
                ensureDataList(ram);
                beNDMWLoadIntf2ComMdlCtrl *comMdlCtrl = (beNDMWLoadIntf2ComMdlCtrl *)searchData(ram->_dataList, "COMMDLCTRL");
                dataSel->_comMdlCtrl = comMdlCtrl;
                ensureDataList(ram);
                beNDMWLoadIntf2TextOrder *textOrder = (beNDMWLoadIntf2TextOrder *)searchData(ram->_dataList, "TEXTORDER");
                dataSel->_textOrder = textOrder;
                ensureDataList(ram);
                beNDMWLoadCtrl2CommonIntf *commonIntf = (beNDMWLoadCtrl2CommonIntf *)searchData(ram->_dataList, "COMMONINTF");
                dataSel->_commonIntf = commonIntf;
                ensureDataList(ram);
                beNDMWLoadIntf2MesWin *mesWin = (beNDMWLoadIntf2MesWin *)searchData(ram->_dataList, "MESWIN");
                dataSel->_mesWin = mesWin;
                ensureDataList(ram);
                beNDMWLoadIntf2DegiStateCtrl *statDisp = (beNDMWLoadIntf2DegiStateCtrl *)searchData(ram->_dataList, "DEGISTATECTRL");
                dataSel->_statDisp = statDisp;
                ram->_dataList->append(dataSel);
            }
        }
        return 1;
    }
    if (ram->_dataList == 0) {
        return 1;
    }
    ensureDataList(ram);
    beNDMWSaveIntfCtrlData *ctrl = (beNDMWSaveIntfCtrlData *)searchData(ram->_dataList, "CTRL");
    switch (command) {
    case MSG_LINKCOMMON:
        ram->_dataList->append((beBaseInfoData *)(_messenger->getObject(0)));
        return 1;
    case MSG_ISENTRY:
        if (_messenger->getIntCount() == 0) {
            _messenger->appendInt(0);
        }
        if (ctrl->_isEntry == 1) {
            _messenger->setInt(0, _messenger->getInt(0) + 1);
        }
        return 1;
    case MSG_ISRDY:
        if (_messenger->getIntCount() == 0) {
            _messenger->appendInt(0);
        }
        if (ctrl->_isRdy == 1) {
            _messenger->setInt(0, _messenger->getInt(0) + 1);
        }
        return 1;
    case MSG_ONCTRL:
        ctrl->_isCtrl = 1;
        return 1;
    case MSG_OFFCTRL:
        ctrl->_isCtrl = 0;
        return 1;
    case MSG_SETSELECT_DATA:
        ensureDataList(ram);
        {
            beNDMWLoadCtrl2CommonIntf *common = (beNDMWLoadCtrl2CommonIntf *)searchData(ram->_dataList, "COMMONINTF");
            if (common->_flagWork->get(ram->_ramNo)->_isRdy != 1) {
                _messenger->selectGroup("GAMERAM");
                _messenger->appendInt(ram->_ramNo);
                _messenger->dispatchSelected("GAMEREMOVE");
            }
        }
        return 1;
    default:
        return 0;
    }
}
}
}
