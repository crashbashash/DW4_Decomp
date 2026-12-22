#include "dw4/game/beCameraBoxData.h"
#include "dw4/game/beCameraCtrl.h"
#include "dw4/game/beCameraCtrlInfo.h"
#include "dw4/game/beCameraCtrlInfoRamShake.h"
#include "dw4/game/beCameraDemoData.h"
#include "dw4/game/beMessenger.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/maths/igAABox.h"
#include "dw4/viewer/igViewerSceneInfoManager.h"
#include "dw4/game/beTime.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igObject.h"
#include <string.h>
#include "dw4/maths/igQuaternionf.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/game/stateSteps.h"

extern "C" {
/* Where a shake moves the camera, by the digit of its move code: 0 the middle, 1 to 8 the directions clockwise from up. */
float g_cameraShakeOffsetX[12] = {0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, 0.0f};
float g_cameraShakeOffsetY[12] = {0.0f, 1.0f, 1.0f, 0.0f, -1.0f, -1.0f, -1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f};
}

/* The frames one box's camera takes to become the next one's. */
#define BLEND_FRAMES 120.0f
/* While the players stand still the change goes on faster by this. */
#define STANDING_BLEND_RATE 1.5f
/* One step of the zoom for the developers, and the steps the viewer is moved out at the first of them. */
#define DEBUG_ZOOM_STEP 0.2f
#define DEBUG_ZOOM_VIEWER_STEPS 6

/* beBaseInfoRam::_st0 of a box camera, and of a demo's. */
enum { BOX_START = 0 };
enum { DEMO_START = 0, DEMO_RUNNING = 1 };

namespace Gap {
namespace Bec {

/* Moves one coordinate by a shake step: the step's table direction times the shake's value.
 * matching construct: written in place the product loads its operands the other way round (words 651 and 653) or adds them
 * the other way round (655 and 661); an inlined function's const parameter is loaded ahead of the body's operands. */
static inline void AddShakeOffset(float *coord, const float *direction, const float value) { *coord += *direction * value; }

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
    return beCameraBoxData::getClassMeta() == info->_data->getMeta();
}

bool beCameraCtrl::isDemoCamera(beCameraCtrlInfo *info) {
    return beCameraDemoData::getClassMeta() == info->_data->getMeta();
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
    igQuaternionf fromRot;
    igQuaternionf toRot;
    beCameraBoxData *box = (beCameraBoxData *)((beCameraCtrlInfo *)ram->_parentInfo)->_data.p;
    switch (ram->_st0) {
    case BOX_START:
        _avgPos.set(-1.0f, -1.0f, -1.0f);
        _cameraNow = 0;
        nextState(ram);
        break;
    default:
        break;
    }
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    _messenger->sendGroup("PLAYER", "GETMATRIX");
    if (_messenger->getMatrixCount() == 0) return;
    int playerCount = _messenger->getMatrixCount();
    for (int i = 0; i < playerCount; i++) {
        igMatrix44f matrix = _messenger->getMatrix(i);
        matrix.getTranslation(pos);
        x += pos[0];
        y += pos[1];
        z += pos[2];
    }
    switch (playerCount) {
    case 0:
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
        _isPosChange = true;
    } else {
        _isPosChange = false;
    }
    if (ram->_dataList != 0) {
        beCameraCtrlInfoRamShake *shake = (beCameraCtrlInfoRamShake *)ram->getData("SHK");
        if (shake != 0) {
            if (shake->_isFirst) {
                shake->_isFirst = false;
            } else {
                box->_eyePosList->get(0)->_m.setTranslation(shake->_svEyePos);
                box->_intPosList->get(0)->_m.setTranslation(shake->_svIntPos);
            }
        }
    }
    if (_isPosChange) {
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
        if (_cameraOld == 0 || !(_cameraNowFrame < BLEND_FRAMES)) {
            _cameraOld = _cameraNow;
            box->_eyePosList->get(0)->_m = box->_eyePosList->get(_cameraNow)->_m;
            box->_intPosList->get(0)->_m = box->_intPosList->get(_cameraNow)->_m;
            ram->removeTimer("CAMHOKAN");
        } else {
            float blend = _cameraNowFrame / BLEND_FRAMES;
            igMatrix44f *from;
            igMatrix44f *to;
            igMatrix44f *out;
            for (int isInterest = 0; isInterest < 2; isInterest++) {
                switch (isInterest) {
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
                fromPos.lerp(blend, fromPos, toPos);
                out->setTranslation(fromPos);
                fromRot.setMatrix(*from);
                toRot.setMatrix(*to);
                fromRot.lerp(blend, fromRot, toRot);
                out->setQuaternion(fromRot);
            }
            if (ram->hasTimer("CAMHOKAN") == 0) {
                ram->startTimer("CAMHOKAN", 0);
            }
            if (!_isPosChange) {
                float frame = _cameraNowFrame;
                _cameraNowFrame = frame + STANDING_BLEND_RATE * ram->getTimerFrameDelta("CAMHOKAN");
            } else {
                float frame = _cameraNowFrame;
                _cameraNowFrame = frame + ram->getTimerFrameDelta("CAMHOKAN");
            }
        }
    }
    if (ram->_dataList != 0) {
        beCameraCtrlInfoRamShake *shake = (beCameraCtrlInfoRamShake *)ram->getData("SHK");
        if (shake != 0) {
            igMatrix44f *transform;
            igVec3f shakePos;
            float *offsetX = &g_cameraShakeOffsetX[shake->_moveCode.p[shake->_movePoint] - '0'];
            float *offsetY = &g_cameraShakeOffsetY[shake->_moveCode.p[(int)shake->_movePoint] - '0'];
            for (int k = 0; k < 2; k++) {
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
            if (ram->isTimerExpired("SHAKEONE")) {
                int next = shake->_movePoint + 1;
                if (shake->_moveCode[next] == 0) next = 0;
                shake->_movePoint = next;
                ram->startTimer("SHAKEONE", FramesToTime(shake->_oneTime));
            }
            if (ram->isTimerExpired("SHAKEALL")) {
                box->_eyePosList->get(0)->_m.setTranslation(shake->_svEyePos);
                box->_intPosList->get(0)->_m.setTranslation(shake->_svIntPos);
                ram->_dataList->removeByValue(shake, 0);
                ram->removeTimer("SHAKEALL");
                ram->removeTimer("SHAKEONE");
            }
        }
    }
}

/* Starts the demo camera's path on the viewer once; the path then plays for the demo's end time. */
void beCameraCtrl::updateDemoCamera(beBaseInfoRam *ram) {
    beCameraDemoData *demo = (beCameraDemoData *)((beCameraCtrlInfo *)ram->_parentInfo)->_data.p;
    switch (ram->_st0) {
    case DEMO_START: {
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
        nextState(ram);
        break;
    }
    case DEMO_RUNNING:
        break;
    }
}

void beCameraCtrl::updateRam(beBaseInfoRam *ram) {
    if (_isFirst) {
        _insight->unschedule(this);
        _insight->schedule(this);
        _isFirst = 0;
    }
    if (ram->_isRun) {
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
        return true;
    case SETBOXCAMERA:
        if (isBoxCamera(info)) {
            ram->_isRun = true;
            setState(ram, 0);
        } else {
            ram->_isRun = false;
        }
        return true;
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
                ram->_isRun = false;
            } else {
                ram->_isRun = true;
            }
        } else {
            if (strcmp(wanted, info->getName()) == 0) {
                ram->_isRun = true;
                setState(ram, 0);
            } else {
                ram->_isRun = false;
            }
        }
        return true;
    }
    case ISDEMOCAMERA:
        if (_messenger->getBoolCount() <= 0) {
            _messenger->resizeBool(1);
            _messenger->setBool(0, false);
        } else if (_messenger->getBool(0) == 1) {
            return true;
        }
        if (ram->_isRun == 1 && isDemoCamera(info)) {
            switch (ram->_st0) {
            case DEMO_START:
                _messenger->setBool(0, true);
                break;
            case DEMO_RUNNING:
                if (!_cameraMode->_isEnd) _messenger->setBool(0, true);
                break;
            }
        }
        return true;
    case GETPOSITION:
        _messenger->appendVec3(igVec3f(_avgPos));
        return true;
    case SHOWPOLYGON:
        if (isBoxCamera(info)) ((beCameraBoxData *)info->_data.p)->_switch->_childMask->setAll();
        return true;
    case HIDEPOLYGON:
        if (isBoxCamera(info)) ((beCameraBoxData *)info->_data.p)->_switch->_childMask->clearAll();
        return true;
    case ENABLE:
        if (isBoxCamera(info)) ram->_isRun = true;
        return true;
    case DISABLE:
        if (isBoxCamera(info)) ram->_isRun = false;
        return true;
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
            /* A bug of the original: for a shake that takes over from another, the update then does not put the camera back first,
             * so the offset of that moment stays when the shake is over. */
            shake->_isFirst = true;
        }
        return true;
    case DBGZOOMCLEAR:
        if (isBoxCamera(info)) {
            enableDebugZoom(ram, 1);
            _debugZoom = 1.0f;
        }
        return true;
    case DBGZOOMIN:
        if (isBoxCamera(info)) {
            enableDebugZoom(ram, 1);
            float zoom = _debugZoom - DEBUG_ZOOM_STEP;
            if (!(zoom <= 0.0f)) _debugZoom = zoom;
            enableDebugZoom(ram, 0);
        }
        return true;
    case DBGZOOMOUT:
        if (isBoxCamera(info)) {
            enableDebugZoom(ram, 1);
            if (_debugZoom == 1.0f) {
                igViewerSceneInfoManager *viewer = (igViewerSceneInfoManager *)_insight->getManagerByType(igViewerSceneInfoManager::getClassMeta());
                for (int i = 0; i < DEBUG_ZOOM_VIEWER_STEPS; i++) viewer->debugZoomOut();
            }
            _debugZoom = DEBUG_ZOOM_STEP + getDebugZoom();
            enableDebugZoom(ram, 0);
        }
        return true;
    case ONFREEZE:
        if (ram->_isRun && isDemoCamera(info)) _cameraMode->_isFreeze = true;
        return true;
    case OFFREEZE:
        if (ram->_isRun && isDemoCamera(info)) _cameraMode->_isFreeze = false;
        return true;
    default:
        return false;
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
