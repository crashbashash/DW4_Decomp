#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igobject_release.h"
#include "dw4/game/beBaseInfoManagerDispatchView.h"
#include "dw4/scenegraph/igSkeletonDispatchView.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beWeapon.h"
#include "dw4/game/beWeaponAttachData.h"
#include "dw4/game/beWeaponAttachDataList.h"
#include "dw4/game/beWeaponInfo.h"
#include "dw4/game/beWeaponSeqData.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"

#include "dw4/support/emptyString.h"

static inline const char *nameOf(int name) { return name != 0 ? (const char *)name : emptyString; }

/* Releases every object of the list and empties it. */
static inline void ReleaseAll(igObjectList *list) {
    int count = list->_count;
    int i;
    for (i = 0; i < count; i++) {
        igObject::release(((igObject **)list->_data)[i]);
    }
    {
        int size = list->_count;
        int j;
        for (j = 0; j < size; j++) {
            ((igObject **)list->_data)[j] = 0;
        }
    }
    list->_count = 0;
}

namespace Gap {
namespace Bec {

void beWeapon::prepare() {

    _attachDataList = 0;
}

igMetaObject *beWeapon::getInfoMeta()
{
    return beWeaponInfo::getClassMeta();
}
}
}

class ObjectRef {
public:
    igObject *p;
    ObjectRef(igObject *o) : p(o) {}
    ~ObjectRef() { igObject *o = p; igObject::release(o); }
};

namespace Gap {
namespace Bec {

void beWeapon::onAddRam(beBaseInfoRam *ramArg) {
    ::beWeaponInfoRam *ram = (::beWeaponInfoRam *)ramArg;
    int allocator;
    int attachIndex;
    ::igObject *retained;
    ::igObject *old;
    if (_attachDataList == 0) {
        allocator = (int)getMemoryPool();
        allocator = g_useOwnerAllocator ? allocator : (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
        igSmartPointer< ::igObject> list(beWeaponAttachDataList_Create(allocator));
        retained = list.p;
        ::igObject::ref(retained);
        old = (::igObject *)_attachDataList;
        ::igObject::release(old);
        _attachDataList.p = (beWeaponAttachDataList *)retained;
        for (attachIndex = 0; attachIndex < 4; attachIndex++) {
            allocator = (int)getMemoryPool();
            allocator = g_useOwnerAllocator ? allocator : (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
            ObjectRef data(beWeaponAttachData_Create(allocator));
            ((Gap::Core::igObjectList *)_attachDataList.p)->append((Gap::Core::igObject *)data.p);
        }
    }
    _messenger->registerReceiverFromInfo((beBaseInfoRam *)ram, "PLAYERARMS");
}

void beWeapon::updateRam(beBaseInfoRam *ram)
{
}

/* GENERATE attaches the weapon's nodes to the player's skeleton, REMOVE takes them off again and
 * GETINFONAME answers the info's name. */
int beWeapon::onMessageText(beBaseInfoRam *ramArg, const char *message) {
    ::beWeaponInfoRam *ram = (::beWeaponInfoRam *)ramArg;
    ::beWeaponInfo *info = (::beWeaponInfo *)ram->_parentInfo;
    switch (_messenger->resolveEnumValue((igMetaEnum *)(beWeaponSeqData_GetMsgActionEnum()), message)) {
    case 0: {
        onMessageText((beBaseInfoRam *)ram, "REMOVE");
        _messenger->sendRam("PLAYER", ram->_ramNo, "GETINFONAME_RUN");
        if (_messenger->getStringCount() == 1) {
            const char *infoName = _messenger->getString(0);
            _messenger->sendNamed("ACTION", infoName, ram->_ramNo, "GETAPPEARANCELIST");
            ::igObjectList *appearances = (::igObjectList *)_messenger->getObject(0);
            igSkeletonDispatchView *skeleton = (igSkeletonDispatchView *)_messenger->getObject(1);
            int seqCount = ((::beWeaponSeqDataList *)info->_seqDataList)->_count;
            for (int i = 0; i < seqCount; i++) {
                ::beWeaponSeqData *seq = ((::beWeaponSeqData **)((::beWeaponSeqDataList *)info->_seqDataList)->_data)[i];
                _messenger->selectReceivers("MODELCTRL", infoName, ram->_ramNo);
                _messenger->appendString(nameOf(seq->_name));
                _messenger->appendString((const char *)seq->_label);
                _messenger->dispatchSelected("SETLABEL");
            }
            int nodeCount = ((::igObjectList *)info->_nodeList)->_count;
            for (int j = 0; j < nodeCount; j++) {
                ::igNamedObject *boneName = ((::igNamedObject **)((::igObjectList *)info->_boneNameList)->_data)[j];
                int bone = skeleton->FindBoneIndex(nameOf(boneName->_name));
                if (bone >= 0) {
                    int allocator = (int)getMemoryPool();
                    allocator = g_useOwnerAllocator ? allocator : (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
                    igSmartPointer<Gap::Sg::igModelViewMatrixBoneSelect> boneSelect(Gap::Sg::igModelViewMatrixBoneSelect::_instantiateFromPool((igMemoryPoolView *)allocator));
                    boneSelect.p->setMatrixIndex(bone);
                    boneSelect.p->appendChild((Gap::Sg::igNode *)(((::igObject **)((::igObjectList *)info->_nodeList)->_data)[j]));
                    int appearanceCount = appearances->_count;
                    for (int k = 0; k < appearanceCount; k++) {
                        ((Gap::Sg::igAppearance *)(((::igObject **)appearances->_data)[k]))->attachGraph((Gap::Sg::igNode *)boneSelect.p);
                    }
                    beWeaponAttachData *attach = ((beWeaponAttachData **)((beWeaponAttachDataList *)_attachDataList)->_data)[ram->_ramNo];
                    ((Gap::Core::igObjectList *)attach->_boneSelectList)->append((Gap::Core::igObject *)boneSelect.p);
                    ((Gap::Core::igObjectList *)attach->_appearanceListList)->append((Gap::Core::igObject *)appearances);
                }
            }
        }
        return 1;
    }
    case 1: {
        beWeaponAttachData *attach = ((beWeaponAttachData **)((beWeaponAttachDataList *)_attachDataList)->_data)[ram->_ramNo];
        int count = ((::igObjectList *)attach->_boneSelectList)->_count;
        for (int i = 0; i < count; i++) {
            ::igObject *boneSelect = ((::igObject **)((::igObjectList *)attach->_boneSelectList)->_data)[i];
            if (boneSelect != 0) {
                ::igObjectList *appearances = ((::igObjectList **)((::igObjectList *)attach->_appearanceListList)->_data)[i];
                int appearanceCount = appearances->_count;
                for (int k = 0; k < appearanceCount; k++) {
                    ((Gap::Sg::igAppearance *)(((::igObject **)appearances->_data)[k]))->detachGraph((Gap::Sg::igNode *)boneSelect);
                }
            }
        }
        ReleaseAll((::igObjectList *)attach->_boneSelectList);
        ReleaseAll((::igObjectList *)attach->_appearanceListList);
        return 1;
    }
    case 2:
        _messenger->appendString(nameOf(info->_name));
        return 1;
    default:
        return 0;
    }
}
}
}
