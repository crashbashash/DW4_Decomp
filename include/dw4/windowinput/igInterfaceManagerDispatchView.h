#ifndef DW4_IGINTERFACEMANAGERDISPATCHVIEW_H
#define DW4_IGINTERFACEMANAGERDISPATCHVIEW_H
#include "dw4/core/igObjectDispatchView.h"

/* igInterfaceManager's controller events as igPsx2Controller reports them; igDefaultInterfaceManager
 * forwards each to its reflected callback (_controllerJoystickMotionFunction and on).
 * ABI view only: never instantiated. */
class igInterfaceManagerDispatchView : public igObjectDispatchView {
public:
    virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
    virtual void ControllerJoystickMotion(int window, igPsx2Controller *pad, int stick, float x, float y);   /* slot 30 */
    virtual void ControllerButtonDown(int window, igPsx2Controller *pad, int button);                        /* slot 31 */
    virtual void ControllerButtonUp(int window, igPsx2Controller *pad, int button);                          /* slot 32 */
    virtual void ControllerButtonPressure(int window, igPsx2Controller *pad, int button, float pressure);    /* slot 33 */
    virtual void ControllerConnection(int window, igPsx2Controller *pad);                                    /* slot 34 */
    virtual void ControllerDisconnection(int window, igPsx2Controller *pad);                                 /* slot 35 */
};

#endif
