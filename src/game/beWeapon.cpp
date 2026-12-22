#include "dw4/game/beMessenger.h"
#include "dw4/game/beWeapon.h"
#include "dw4/game/beWeaponInfo.h"
#include "dw4/scenegraph/igSkeleton.h"
#include "dw4/game/igModelViewMatrixBoneSelectList.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/game/gameLimits.h"

#pragma push
#pragma readonly_strings on

namespace Gap {
namespace Bec {

void beWeapon::prepare() {
    _attachDataList = 0;
}

igMetaObject *beWeapon::getInfoMeta()
{
    return beWeaponInfo::getClassMeta();
}

/* The first weapon makes what every player's weapon is attached with. */
void beWeapon::onAddRam(beBaseInfoRam *ram) {
    if (_attachDataList == 0) {
        igSmartPointer<beWeaponAttachDataList> list = beWeaponAttachDataList::_instantiateRefFromPool(userPool(this));
        _attachDataList = list;
        for (int i = 0; i < MAX_PLAYERS; i++) {
            igSmartPointer<beWeaponAttachData> data = beWeaponAttachData::_instantiateRefFromPool(userPool(this));
            _attachDataList->append(data);
        }
    }
    _messenger->registerReceiverFromInfo(ram, "PLAYERARMS");
}

void beWeapon::updateRam(beBaseInfoRam *ram)
{
}

/* GENERATE attaches the weapon's nodes to the player's skeleton, REMOVE takes them off again and
 * GETINFONAME answers the info's name. */
bool beWeapon::onMessageText(beBaseInfoRam *ram, const char *message) {
    beWeaponInfo *info = (beWeaponInfo *)ram->_parentInfo;
    switch (_messenger->resolveEnumValue(getMsgActionMetaEnum(), message)) {
    case GENERATE: {
        onMessageText(ram, "REMOVE");
        _messenger->sendRam("PLAYER", ram->_ramNo, "GETINFONAME_RUN");
        if (_messenger->getStringCount() == 1) {
            const char *infoName = _messenger->getString(0);
            _messenger->sendNamed("ACTION", infoName, ram->_ramNo, "GETAPPEARANCELIST");
            igAppearanceList *appearances = (igAppearanceList *)_messenger->getObject(0);
            igSkeleton *skeleton = (igSkeleton *)_messenger->getObject(1);
            int seqCount = info->_seqDataList->getCount();
            for (int i = 0; i < seqCount; i++) {
                beWeaponSeqData *seq = info->_seqDataList->get(i);
                _messenger->selectReceivers("MODELCTRL", infoName, ram->_ramNo);
                _messenger->appendString(seq->getName());
                _messenger->appendString(seq->_label);
                _messenger->dispatchSelected("SETLABEL");
            }
            int nodeCount = info->_nodeList->getCount();
            for (int j = 0; j < nodeCount; j++) {
                int bone = skeleton->findBoneIndex(info->_boneNameList->get(j)->getName());
                if (bone >= 0) {
                    igSmartPointer<igModelViewMatrixBoneSelect> boneSelect = igModelViewMatrixBoneSelect::_instantiateRefFromPool(userPool(this));
                    boneSelect->setMatrixIndex(bone);
                    boneSelect->appendChild(info->_nodeList->get(j));
                    int appearanceCount = appearances->getCount();
                    for (int k = 0; k < appearanceCount; k++) {
                        appearances->get(k)->attachGraph(boneSelect);
                    }
                    beWeaponAttachData *attach = _attachDataList->get(ram->_ramNo);
                    attach->_boneSelectList->append(boneSelect);
                    attach->_appearanceListList->append(appearances);
                }
            }
        }
        return 1;
    }
    case REMOVE: {
        beWeaponAttachData *attach = _attachDataList->get(ram->_ramNo);
        int count = attach->_boneSelectList->getCount();
        for (int i = 0; i < count; i++) {
            igModelViewMatrixBoneSelect *boneSelect = attach->_boneSelectList->get(i);
            if (boneSelect != 0) {
                igAppearanceList *appearances = attach->_appearanceListList->get(i);
                int appearanceCount = appearances->getCount();
                for (int k = 0; k < appearanceCount; k++) {
                    appearances->get(k)->removeAttachedGraph(boneSelect);
                }
            }
        }
        attach->_boneSelectList->removeAll();
        attach->_appearanceListList->removeAll();
        return 1;
    }
    case GETINFONAME:
        _messenger->appendString(info->getName());
        return 1;
    default:
        return 0;
    }
}
}
}

#pragma pop
