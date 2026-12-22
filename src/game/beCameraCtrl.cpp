#include "dw4/support/reflected.h"
#include "dw4/game/beTime.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include <string.h>
#include "dw4/maths/igQuaternionf.h"
#include "dw4/maths/igVec3f.h"

extern "C" {
/* per shake step: the eye and interest offsets along x and y, indexed by the move code digit */
float g_cameraShakeOffsetX[12] = {0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, 0.0f};
float g_cameraShakeOffsetY[12] = {0.0f, 1.0f, 1.0f, 0.0f, -1.0f, -1.0f, -1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f};
}

namespace Gap {
namespace Bec {

/* Moves one coordinate by a shake step: the step's table direction times the shake's value.
 * matching construct: written in place the product loads its operands the other way round (words 651 and 653) or adds them
 * the other way round (655 and 661); an inlined function's const parameter is loaded ahead of the body's operands. */
static inline void AddShakeOffset(float *coord, const float *direction, const float value) { *coord += *direction * value; }

static inline void setState(beBaseInfoRam *ram, int state) {
    ram->_st0 = state;
    ram->_st3 = 0;
    ram->_st2 = 0;
    ram->_st1 = 0;
}

igMetaObject *beCameraCtrl::getInfoMeta()
{
    return beCameraCtrlInfo::getClassMeta();
}

void beCameraCtrl::onAddRam(beBaseInfoRam *ram)
{
    _messenger->registerReceiverFromInfo(ram, "CAMERA");
}

void beCameraCtrl::prepare() {
    _cameraNow = 0;
    _cameraOld = 0;
    if (_viewerMang != 0) {
        _viewerMang->switchToRotate();
    }
    _cameraMode = 0;
}

bool beCameraCtrl::isBoxCamera(beCameraCtrlInfo *info) {
    igObject *data = info->_data;
    igMetaObject *boxMeta = beCameraBoxData::getClassMeta();
    return boxMeta == data->getMeta();
}

bool beCameraCtrl::isDemoCamera(beCameraCtrlInfo *info) {
    igObject *data = info->_data;
    igMetaObject *demoMeta = beCameraDemoData::getClassMeta();
    return demoMeta == data->getMeta();
}

void beCameraCtrl::enableDebugZoom(beBaseInfoRam *ram, int on)
{
}

/* Follows the players with the box camera: the average player position picks the box (geometry 1..n) that
 * holds it, and the eye and interest transforms blend from the previous box's camera over 120 frames. */
void beCameraCtrl::updateBoxCamera(beBaseInfoRam *ram) {
    igVec3f pos;
    igVec3f boxMax;
    igVec3f boxMin;
    igVec3f fromPos;
    igVec3f toPos;
    igVec3f shakePos;
    igQuaternionf fromRot;
    igQuaternionf toRot;
    beCameraBoxData *box = (beCameraBoxData *)((beCameraCtrlInfo *)ram->_parentInfo)->_data.p;
    switch (ram->_st0) {
    case 0:
        _avgPos.set(-1.0f, -1.0f, -1.0f);
        _cameraNow = 0;
        setState(ram, ram->_st0 + 1);
        break;
    default:
        break;
    }
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    _messenger->sendGroup("PLAYER", "GETMATRIX");
    if (_messenger->getMatrixCount() == 0) return;
    int n = _messenger->getMatrixCount();
    for (int i = 0; i < n; i++) {
        igMatrix44f matrix = _messenger->getMatrix(i);
        matrix.getTranslation(pos);
        x += pos[0];
        y += pos[1];
        z += pos[2];
    }
    switch (n) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        x /= 2.0f; y /= 2.0f; z /= 2.0f;
        break;
    case 3:
        x /= 3.0f; y /= 3.0f; z /= 3.0f;
        break;
    case 4:
        x /= 4.0f; y /= 4.0f; z /= 4.0f;
        break;
    default:
        break;
    }
    const float *average = _avgPos.vec;
    bool moved = average[0] != x || average[1] != y || average[2] != z;
    if (moved) {
        _avgPos.set(x, y, z);
        _isPosChange = 1;
    } else {
        _isPosChange = 0;
    }
    if (ram->_dataList != 0) {
        beCameraCtrlInfoRamShake *shake = (beCameraCtrlInfoRamShake *)ram->getData("SHK");
        if (shake != 0) {
            if (shake->_isFirst != 0) {
                shake->_isFirst = 0;
            } else {
                box->_eyePosList->get(0)->_m.setTranslation(shake->_svEyePos);
                box->_intPosList->get(0)->_m.setTranslation(shake->_svIntPos);
            }
        }
    }
    if (_isPosChange != 0) {
        int camera = 0;
        box->_transformList->get(0)->_m.setTranslation(_avgPos);
        _savePos = _avgPos;
        x = _avgPos[0];
        y = _avgPos[1];
        z = _avgPos[2];
        int count = box->_geometryList->getCount();
        for (int i = 1; i < count; i++) {
            igAABox *bound = (igAABox *)box->_geometryList->get(i)->_bound.p;
            bound->getCorner(IG_MATH_SPATIAL_REGION_XP_YP_ZP, boxMax);
            if (!(boxMax[0] < x) && !(boxMax[1] < y) && !(boxMax[2] < z)) {
                bound->getCorner(IG_MATH_SPATIAL_REGION_XN_YN_ZN, boxMin);
                if (boxMin[0] <= x && boxMin[1] <= y && boxMin[2] <= z) {
                    camera = i;
                    break;
                }
            }
        }
        if (camera != 0) {
            if (camera != _cameraNow) {
                _cameraOld = _cameraNow;
                _cameraNow = camera;
                _eyeMatrix = box->_eyePosList->get(0)->_m;
                _intMatrix = box->_intPosList->get(0)->_m;
                _cameraNowFrame = 0.0f;
                if (_viewerMang == 0) {
                    igViewerSceneInfoManager *viewer = (igViewerSceneInfoManager *)_insight->getManagerByType(igViewerSceneInfoManager::getClassMeta());
                    _viewerPara = viewer->_parameters;
                    _viewerMang = viewer;
                }
                beCameraMode *mode = _cameraMode;
                if (mode == 0) {
                    igSmartPointer<beCameraMode> created = beCameraMode::_instantiateRefFromPool(userPool(this));
                    _cameraMode = created;
                    mode = created;
                }
                mode->setCameraPath(_viewerPara->_cameras->get(0));
                mode->_timeLength = 0;
                mode->_insight = _insight;
                mode->_isEnd = 0;
                mode->_nowTimeL = 0;
                mode->_svWorldTimeL = 0;
                _viewerMang->_viewManager->setViewMode(mode);
            }
        }
    }
    if (_cameraNow != _cameraOld) {
        if (_cameraOld == 0 || !(_cameraNowFrame < 120.0f)) {
            _cameraOld = _cameraNow;
            box->_eyePosList->get(0)->_m = box->_eyePosList->get(_cameraNow)->_m;
            box->_intPosList->get(0)->_m = box->_intPosList->get(_cameraNow)->_m;
            ((beBaseInfoRam *)ram)->removeTimer("CAMHOKAN");
        } else {
            float t = _cameraNowFrame / 120.0f;
            igMatrix44f *from;
            igMatrix44f *to;
            igMatrix44f *out;
            for (int j = 0; j < 2; j++) {
                switch (j) {
                case 0:
                    from = &_eyeMatrix;
                    to = &box->_eyePosList->get(_cameraNow)->_m;
                    out = &box->_eyePosList->get(0)->_m;
                    break;
                case 1:
                    from = &_intMatrix;
                    to = &box->_intPosList->get(_cameraNow)->_m;
                    out = &box->_intPosList->get(0)->_m;
                    break;
                }
                from->getTranslation(fromPos);
                to->getTranslation(toPos);
                fromPos.lerp(t, fromPos, toPos);
                out->setTranslation(fromPos);
                fromRot.setMatrix(*from);
                toRot.setMatrix(*to);
                fromRot.lerp(t, fromRot, toRot);
                out->setQuaternion(fromRot);
            }
            if (((beBaseInfoRam *)ram)->hasTimer("CAMHOKAN") == 0) {
                ((beBaseInfoRam *)ram)->startTimer("CAMHOKAN", 0);
            }
            if (_isPosChange == 0) {
                float frame = _cameraNowFrame;
                _cameraNowFrame = frame + 1.5f * ((beBaseInfoRam *)ram)->getTimerFrameDelta("CAMHOKAN");
            } else {
                float frame = _cameraNowFrame;
                _cameraNowFrame = frame + ((beBaseInfoRam *)ram)->getTimerFrameDelta("CAMHOKAN");
            }
        }
    }
    if (ram->_dataList != 0) {
        beCameraCtrlInfoRamShake *shake = (beCameraCtrlInfoRamShake *)ram->getData("SHK");
        if (shake != 0) {
            igMatrix44f *transform;
            int k;
            float *offsetX = &g_cameraShakeOffsetX[shake->_moveCode.p[(int)shake->_movePoint] - '0'];
            float *offsetY = &g_cameraShakeOffsetY[shake->_moveCode.p[(int)shake->_movePoint] - '0'];
            for (k = 0; k < 2; k++) {
                if (k == 0) {
                    transform = &box->_eyePosList->get(0)->_m;
                    transform->getTranslation(shakePos);
                    shake->_svEyePos = shakePos;
                } else {
                    transform = &box->_intPosList->get(0)->_m;
                    transform->getTranslation(shakePos);
                    shake->_svIntPos = shakePos;
                }
                AddShakeOffset(&shakePos.vec[0], offsetX, shake->_value);
                AddShakeOffset(&shakePos.vec[1], offsetY, shake->_value);
                transform->setTranslation(shakePos);
            }
            if (((beBaseInfoRam *)ram)->isTimerExpired("SHAKEONE")) {
                int next = shake->_movePoint + 1;
                if (shake->_moveCode[next] == 0) next = 0;
                shake->_movePoint = next;
                ((beBaseInfoRam *)ram)->startTimer("SHAKEONE", FramesToTime(shake->_oneTime));
            }
            if (((beBaseInfoRam *)ram)->isTimerExpired("SHAKEALL")) {
                box->_eyePosList->get(0)->_m.setTranslation(shake->_svEyePos);
                box->_intPosList->get(0)->_m.setTranslation(shake->_svIntPos);
                ram->_dataList->removeByValue(shake, 0);
                ((beBaseInfoRam *)ram)->removeTimer("SHAKEALL");
                ((beBaseInfoRam *)ram)->removeTimer("SHAKEONE");
            }
        }
    }
}

/* Starts the demo camera's path on the viewer once; the path then plays for the demo's end time. */
void beCameraCtrl::updateDemoCamera(beBaseInfoRam *ram) {
    beCameraDemoData *demo = (beCameraDemoData *)((beCameraCtrlInfo *)ram->_parentInfo)->_data.p;
    switch (ram->_st0) {
    case 0: {
        if (_viewerMang == 0) {
            igViewerSceneInfoManager *viewer = (igViewerSceneInfoManager *)_insight->getManagerByType(igViewerSceneInfoManager::getClassMeta());
            _viewerPara = viewer->_parameters;
            _viewerMang = viewer;
        }
        beCameraMode *mode = _cameraMode;
        if (mode == 0) {
            igSmartPointer<beCameraMode> created = beCameraMode::_instantiateRefFromPool(userPool(this));
            _cameraMode = created;
            mode = created;
        }
        mode->setCameraPath(demo->_cameraPath);
        mode->_timeLength = demo->_endTime;
        mode->_insight = _insight;
        mode->_isEnd = 0;
        mode->_nowTimeL = 0;
        mode->_svWorldTimeL = 0;
        _viewerMang->_viewManager->setViewMode(mode);
        setState(ram, ram->_st0 + 1);
        break;
    }
    case 1:
        break;
    }
}

void beCameraCtrl::updateRam(beBaseInfoRam *ram) {
    if (_isFirst != 0) {
        _insight->unschedule(this);
        _insight->schedule(this);
        _isFirst = 0;
    }
    if (ram->_isRun != 0) {
        if (isBoxCamera((beCameraCtrlInfo *)ram->_parentInfo)) {
            updateBoxCamera(ram);
        } else {
            updateDemoCamera(ram);
        }
    }
}

bool beCameraCtrl::onMessageText(beBaseInfoRam *ram, const char *message) {
    beCameraCtrlInfo *info = (beCameraCtrlInfo *)ram->_parentInfo;
    switch (_messenger->resolveEnumValue(getMsgActionMetaEnum(), message)) {
    case GETDEMONAME:
        if (isDemoCamera(info)) _messenger->appendString(info->getName());
        return 1;
    case SETBOXCAMERA:
        if (isBoxCamera(info)) {
            ram->_isRun = 1;
            setState(ram, 0);
        } else {
            ram->_isRun = 0;
        }
        return 1;
    case SETDEMOCAMERA: {
        const char *wanted = _messenger->getString(0);
        if (isBoxCamera(info)) {
            beCameraCtrl *owner = (beCameraCtrl *)ram->_parentManager;
            bool found = false;
            int count = owner->_infoList->getCount();
            for (int i = 0; i < count; i++) {
                beCameraCtrlInfo *other = (beCameraCtrlInfo *)owner->_infoList->get(i);
                if (isDemoCamera(other)) {
                    if (strcmp(other->getName(), wanted) == 0) {
                        found = true;
                        break;
                    }
                }
            }
            if (found) {
                ram->_isRun = 0;
            } else {
                ram->_isRun = 1;
            }
        } else {
            if (strcmp(wanted, info->getName()) == 0) {
                ram->_isRun = 1;
                setState(ram, 0);
            } else {
                ram->_isRun = 0;
            }
        }
        return 1;
    }
    case ISDEMOCAMERA:
        if (_messenger->getBoolCount() <= 0) {
            _messenger->resizeBool(1);
            _messenger->setBool(0, 0);
        } else if (_messenger->getBool(0) == 1) {
            return 1;
        }
        if (ram->_isRun == 1 && isDemoCamera(info)) {
            switch (ram->_st0) {
            case 0:
                _messenger->setBool(0, 1);
                break;
            case 1:
                if (_cameraMode->_isEnd == 0) _messenger->setBool(0, 1);
                break;
            }
        }
        return 1;
    case GETPOSITION:
        _messenger->appendVec3(igVec3f(_avgPos));
        return 1;
    case SHOWPOLYGON:
        if (isBoxCamera(info)) ((beCameraBoxData *)info->_data.p)->_switch->_childMask->setAll();
        return 1;
    case HIDEPOLYGON:
        if (isBoxCamera(info)) ((beCameraBoxData *)info->_data.p)->_switch->_childMask->clearAll();
        return 1;
    case ENABLE:
        if (isBoxCamera(info)) ram->_isRun = 1;
        return 1;
    case DISABLE:
        if (isBoxCamera(info)) ram->_isRun = 0;
        return 1;
    case SHAKE:
        if (isBoxCamera(info)) {
            if (ram->_dataList == 0) {
                igSmartPointer<beBaseInfoDataList> list = beBaseInfoDataList::_instantiateRefFromPool(userPool(this));
                ram->_dataList = list;
            }
            beCameraCtrlInfoRamShake *shake = (beCameraCtrlInfoRamShake *)ram->getData("SHK");
            if (shake == 0) {
                igSmartPointer<beCameraCtrlInfoRamShake> created = beCameraCtrlInfoRamShake::_instantiateRefFromPool(userPool(this));
                ram->_dataList->append(created);
                shake = created;
            }
            shake->_moveCode = _messenger->getString(0);
            shake->_value = _messenger->getFloat(0);
            shake->_oneTime = _messenger->getFloat(1);
            shake->_endTime = _messenger->getFloat(2);
            shake->_movePoint = 0;
            ram->startTimer("SHAKEALL", FramesToTime(shake->_endTime));
            ram->removeTimer("SHAKEONE");
            shake->_isFirst = 1;
        }
        return 1;
    case DBGZOOMCLEAR:
        if (isBoxCamera(info)) {
            enableDebugZoom(ram, 1);
            _debugZoom = 1.0f;
        }
        return 1;
    case DBGZOOMIN:
        if (isBoxCamera(info)) {
            enableDebugZoom(ram, 1);
            float zoom = _debugZoom - 0.2f;
            if (!(zoom <= 0.0f)) _debugZoom = zoom;
            enableDebugZoom(ram, 0);
        }
        return 1;
    case DBGZOOMOUT:
        if (isBoxCamera(info)) {
            enableDebugZoom(ram, 1);
            if (_debugZoom == 1.0f) {
                igViewerSceneInfoManager *viewer = (igViewerSceneInfoManager *)_insight->getManagerByType(igViewerSceneInfoManager::getClassMeta());
                for (int i = 0; i < 6; i++) viewer->debugZoomOut();
            }
            _debugZoom = 0.2f + getDebugZoom();
            enableDebugZoom(ram, 0);
        }
        return 1;
    case ONFREEZE:
        if (ram->_isRun != 0 && isDemoCamera(info)) _cameraMode->_isFreeze = 1;
        return 1;
    case OFFREEZE:
        if (ram->_isRun != 0 && isDemoCamera(info)) _cameraMode->_isFreeze = 0;
        return 1;
    default:
        return 0;
    }
}

void beCameraMode::setCameraPath(igGraphPath *cameraPath) {
    if (cameraPath) {
        _cameraPath = cameraPath;
        _camera = igCamera::dynamicCast(cameraPath->getTop());
    }
}
}
}
