#ifndef DW4_GAME_BECAMERACTRL_H
#define DW4_GAME_BECAMERACTRL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beCameraMode.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* The camera: follows the players from one part of the stage to the next, runs the cameras of scenes and shakes.
 * 220 bytes. */
class beCameraCtrl : public beBaseInfoManager {
public:
    enum MsgAction { SHOWPOLYGON, HIDEPOLYGON, GETPOSITION, ENABLE, DISABLE, SETBOXCAMERA, SETDEMOCAMERA, GETDEMONAME, ISDEMOCAMERA, SHAKE, ONFREEZE, OFFREEZE, DBGZOOMCLEAR, DBGZOOMIN, DBGZOOMOUT };
    igViewerSceneInfoManager *_viewerMang;         /* +32 */
    igViewerParameters *_viewerPara;               /* +36 */
    igSmartPointer<beCameraMode> _cameraMode;      /* +40 */
    igVec3f _avgPos;                               /* +44 */
    igVec3f _savePos;                              /* +56 */
    bool _isPosChange;                             /* +68 */
    char _pad69[3];
    float _cameraNowFrame;                         /* +72 */
    int _cameraNow;                                /* +76 */
    int _cameraOld;                                /* +80 */
    igMatrix44f _eyeMatrix;                        /* +84 */
    igMatrix44f _intMatrix;                        /* +148 */
    float _debugZoom;                              /* +212 */
    bool _isFirst;                                 /* +216 */
    char _pad217[3];
    IG_OBJECT_DEFINE(beCameraCtrl)
    static igMetaField *k_viewerMang;
    static igMetaField *k_viewerPara;
    static igMetaField *k_cameraMode;
    static igMetaField *k_avgPos;
    static igMetaField *k_savePos;
    static igMetaField *k_isPosChange;
    static igMetaField *k_cameraNowFrame;
    static igMetaField *k_cameraNow;
    static igMetaField *k_cameraOld;
    static igMetaField *k_eyeMatrix;
    static igMetaField *k_intMatrix;
    static igMetaField *k_debugZoom;
    static igMetaField *k_isFirst;
    inline float getDebugZoom() const { return _debugZoom; }
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessageText(beBaseInfoRam *ram, const char *message);
    static igMetaEnum *getMsgActionMetaEnum();
private:
    static igMetaEnum *MsgAction_Meta;
public:
    bool isBoxCamera(beCameraCtrlInfo *info);
    bool isDemoCamera(beCameraCtrlInfo *info);
    void enableDebugZoom(beBaseInfoRam *ram, int on);
    void updateBoxCamera(beBaseInfoRam *ram);
    void updateDemoCamera(beBaseInfoRam *ram);
};
}
}

#endif
