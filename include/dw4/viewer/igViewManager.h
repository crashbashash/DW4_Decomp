#ifndef DW4_VIEWER_IGVIEWMANAGER_H
#define DW4_VIEWER_IGVIEWMANAGER_H

#include "dw4/gui/igEventReceiver.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/viewer/igViewMode.h"
#include "dw4/viewer/igViewModel.h"
#include "dw4/windowinput/igController.h"
#include "dw4/windowinput/igInputEnums.h"
#include "dw4/windowinput/igMouse.h"
#include "dw4/windowinput/igWindow.h"

class igVec3f;

namespace Gap {
namespace Viewer {
/* Passes the input to the current view mode and keeps the camera's matrix. 84 bytes. */
class igViewManager : public igEventReceiver {
public:
    igSmartPointer<igViewMode> _viewMode;          /* +8 */
    igSmartPointer<igViewModel> _viewModel;        /* +12 */
    igSmartPointer<igObjectList> _synchronizers;   /* +16 */
    igMatrix44f _homeMatrix;                       /* +20 */
    IG_OBJECT_DEFINE(igViewManager)
    static igMetaField *k_viewMode;
    static igMetaField *k_viewModel;
    static igMetaField *k_synchronizers;
    static igMetaField *k_homeMatrix;
    virtual void userResetFields(bool resetPersistent);
    virtual bool keyEvent(Display::igKey::KEY_VALUES key, bool status);
    virtual bool mouseMotionEvent(float x, float y);
    virtual bool mouseButtonEvent(Display::igMouse::MOUSE_BUTTON button, bool status);
    virtual bool controllerMotionEvent(int controllerNum, unsigned short joystick, float x, float y);
    virtual bool controllerButtonEvent(int controllerNum, Display::igController::BUTTONS button, bool status);
    virtual bool windowResizeEvent(int width, int height);
    void transform(long long deltaTime);
    void setUpVector(const igVec3f &vector);
    void resetProjection(igNode *sceneRoot);
    void dumpMatrix();
    static void getObjectProps(igNode *geometry, igVec3f *center, float *len, bool allSequences, long long time);
    void setViewMode(igViewMode *viewMode);
    void centerOnSelected(bool resetPosition);
    void fitSelected();
    void resetView(igNode *sceneRoot);
    void attachToViewerParameters(igViewerParameters *vp);
};
}
}

#endif
