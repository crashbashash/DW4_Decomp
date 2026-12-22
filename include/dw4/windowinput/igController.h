#ifndef DW4_WINDOWINPUT_IGCONTROLLER_H
#define DW4_WINDOWINPUT_IGCONTROLLER_H

#include "dw4/windowinput/igEventProducer.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Display {
/* A game controller: its buttons and sticks, its window and its motors. 16 bytes. */
class igController : public igEventProducer {
public:
    enum BUTTONS { BUTTON_0 = 0, SELECT_BUTTON = 0, BUTTON_1 = 1, LEFT_JOYSTICK_BUTTON = 1, BUTTON_2 = 2, RIGHT_JOYSTICK_BUTTON = 2, BUTTON_3 = 3, START_BUTTON = 3, BUTTON_4 = 4, LEFT_PAD_UP_BUTTON = 4, BUTTON_5 = 5, LEFT_PAD_RIGHT_BUTTON = 5, BUTTON_6 = 6, LEFT_PAD_DOWN_BUTTON = 6, BUTTON_7 = 7, LEFT_PAD_LEFT_BUTTON = 7, BUTTON_8 = 8, LOWER_LEFT_TRIGGER = 8, BUTTON_9 = 9, LOWER_RIGHT_TRIGGER = 9, BUTTON_10 = 10, UPPER_LEFT_TRIGGER = 10, BUTTON_11 = 11, UPPER_RIGHT_TRIGGER = 11, BUTTON_12 = 12, RIGHT_PAD_UP_BUTTON = 12, BUTTON_13 = 13, RIGHT_PAD_RIGHT_BUTTON = 13, BUTTON_14 = 14, RIGHT_PAD_DOWN_BUTTON = 14, BUTTON_15 = 15, RIGHT_PAD_LEFT_BUTTON = 15, BUTTON_16 = 16, BUTTON_17 = 17, BUTTON_18 = 18, BUTTON_19 = 19, BUTTON_20 = 20, BUTTON_21 = 21, BUTTON_22 = 22, BUTTON_23 = 23, BUTTON_24 = 24, BUTTON_25 = 25, BUTTON_26 = 26, BUTTON_27 = 27, BUTTON_28 = 28, BUTTON_29 = 29, BUTTON_30 = 30, BUTTON_31 = 31, MAX_BUTTONS };
    int *_buttonMap;                               /* +8 */
    bool _isMapped;                                /* +12 */
    char _pad13[3];
    IG_ABSTRACT_OBJECT_DEFINE(igController)
private:
    static igMetaField *k_buttonMap;
public:
    static igMetaField *k_isMapped;
    static igMetaEnum *getBUTTONSMetaEnum();
    virtual unsigned int getButtonCount() const = 0;
    virtual void setButtonCount(unsigned int count) = 0;
    virtual unsigned short getJoystickCount() const = 0;
    virtual void setJoystickCount(unsigned short count) = 0;
    virtual bool getButtonState(BUTTONS button) const = 0;
    virtual float getButtonPressure(BUTTONS button) const = 0;
    virtual unsigned int getButtonsState() const = 0;
    virtual void getJoystick(unsigned short joystick, float *x, float *y) const = 0;
    virtual unsigned short getId() const = 0;
    virtual void setId(unsigned short id) = 0;
    virtual bool getConnectionState() const = 0;
    virtual igWindow *getWindow() const = 0;
    virtual void setWindow(igWindow *window) = 0;
    virtual void setMotor(int motor, float speed) = 0;
    BUTTONS getRemappedButtonFromOriginal(BUTTONS button) const;
    BUTTONS getOriginalButtonFromRemapped(BUTTONS button) const;
};
}
}

#endif
