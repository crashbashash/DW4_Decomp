#ifndef DW4_WINDOWINPUT_IGPSX2CONTROLLER_H
#define DW4_WINDOWINPUT_IGPSX2CONTROLLER_H

#include "dw4/windowinput/igController.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/windowinput/igWindow.h"

namespace Gap {
namespace Display {
/* 112 bytes */
class igPsx2Controller : public igController {
public:
    enum ControllerPhase { SET_TYPE, SET_ANALOG_SWITCH, WAIT_SET_ANALOG_SWITCH, SET_ACTUATORS, WAIT_SET_ACTUATORS, SET_PRESSURE_BUTTONS, WAIT_SET_PRESSURE_BUTTONS, GET_DATA };
    unsigned short _id;                            /* +16 */
    unsigned short _curr_id;                       /* +18 */
    unsigned short _term_id;                       /* +20 */
    char _pad22[2];
    int _buttonCount;                              /* +24 */
    unsigned short _joyCount;                      /* +28 */
    char _pad30[2];
    igSmartPointer<igWindow> _attachedWindow;      /* +32 */
    float _x[2];                                   /* +36 */
    float _y[2];                                   /* +44 */
    bool _connected;                               /* +52 */
    char _pad53[3];
    int _type;                                     /* +56 */
    int _slot;                                     /* +60 */
    int _port;                                     /* +64 */
    unsigned short _buttonState;                   /* +68 */
    char _pad70[2];
    void *_dmaBuffer;                              /* +72 */
    unsigned char _oldJoyX[2];                     /* +76 */
    unsigned char _oldJoyY[2];                     /* +78 */
    bool _analogState;                             /* +80 */
    bool _lockState;                               /* +81 */
    bool _usePressure;                             /* +82 */
    bool _hasPressure;                             /* +83 */
    ControllerPhase _phase;                        /* +84 */
    bool _reseting;                                /* +88 */
    bool _userReset;                               /* +89 */
    bool _userResetAnalogOnly;                     /* +90 */
    unsigned char _actuatorData[6];                /* +91 */
    unsigned char _lastPressure[15];               /* +97 */
    IG_OBJECT_DEFINE(igPsx2Controller)
private:
    static igMetaField *k_id;
public:
    static igMetaField *k_curr_id;
    static igMetaField *k_term_id;
    static igMetaField *k_buttonCount;
    static igMetaField *k_joyCount;
    static igMetaField *k_attachedWindow;
    static igMetaField *k_x;
    static igMetaField *k_y;
    static igMetaField *k_connected;
    static igMetaField *k_type;
    static igMetaField *k_slot;
    static igMetaField *k_port;
    static igMetaField *k_buttonState;
    static igMetaField *k_dmaBuffer;
    static igMetaField *k_oldJoyX;
    static igMetaField *k_oldJoyY;
    static igMetaField *k_analogState;
    static igMetaField *k_lockState;
    static igMetaField *k_usePressure;
    static igMetaField *k_hasPressure;
    static igMetaField *k_phase;
    static igMetaField *k_reseting;
    static igMetaField *k_userReset;
    static igMetaField *k_userResetAnalogOnly;
    static igMetaEnum *getControllerPhaseMetaEnum();
    virtual void initDefaults();
    virtual void releaseDefaults();
    virtual void getEvents(igInterfaceManager *manager);
    virtual unsigned int getButtonCount() const;
    virtual void setButtonCount(unsigned int count);
    virtual unsigned short getJoystickCount() const;
    virtual void setJoystickCount(unsigned short count);
    virtual bool getButtonState(BUTTONS button) const;
    virtual float getButtonPressure(BUTTONS button) const;
    virtual unsigned int getButtonsState() const;
    virtual void getJoystick(unsigned short joystick, float *x, float *y) const;
    virtual unsigned short getId() const;
    virtual void setId(unsigned short id);
    virtual bool getConnectionState() const;
    virtual igWindow *getWindow() const;
    virtual void setWindow(igWindow *window);
    virtual void setMotor(int motor, float speed);
private:
    void resetController();
public:
    void readPad(igInterfaceManager *manager);
    BUTTONS getButtonFromPressureIndex(unsigned int pressureIndex) const;
    int getPressureIndexFromButton(BUTTONS button) const;
    inline BUTTONS mapButton(int button) const { return _isMapped ? getRemappedButtonFromOriginal((BUTTONS)button) : (BUTTONS)button; }
};
}
}

#endif
