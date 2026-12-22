#include "src/engine/windowinput/WindowInputLibrary.h"

#include "src/engine/windowinput/odl/WindowInputLibrary.inc"
#include "src/engine/windowinput/odl/igWindow.inc"
#if VERSION == VERSION_JPN
#include "src/engine/windowinput/odl/igMouse.inc"
#include "src/engine/windowinput/odl/igKeyboard.inc"
#endif
#include "src/engine/windowinput/odl/igInterfaceManager.inc"
#include "src/engine/windowinput/odl/igEventProducerList.inc"
#include "src/engine/windowinput/odl/igEventProducer.inc"
#include "src/engine/windowinput/odl/igControllerList.inc"
#include "src/engine/windowinput/odl/igDefaultInterfaceManager.inc"
#include "src/engine/windowinput/odl/igControllerManager.inc"
#include "src/engine/windowinput/odl/igController.inc"
#include "src/engine/windowinput/odl/igPsx2Window.inc"
#if VERSION == VERSION_JPN
#include "src/engine/windowinput/odl/igPsx2Mouse.inc"
#include "src/engine/windowinput/odl/igPsx2Keyboard.inc"
#endif
#include "src/engine/windowinput/odl/igPsx2ControllerManager.inc"
#include "src/engine/windowinput/odl/igPsx2Controller.inc"
#include "src/engine/windowinput/igController.inc"
#include "src/engine/windowinput/igControllerManager.inc"
#include "src/engine/windowinput/igDefaultInterfaceManager.inc"
#include "src/engine/windowinput/igInterfaceManager.inc"
#include "src/engine/windowinput/igPsx2Controller.inc"
#include "src/engine/windowinput/igPsx2ControllerManager.inc"
#if VERSION == VERSION_JPN
#include "src/engine/windowinput/igPsx2Keyboard.inc"
#include "src/engine/windowinput/igPsx2Mouse.inc"
#endif
#include "src/engine/windowinput/igPsx2Window.inc"
#include "src/engine/windowinput/HeaderInlines.inc"
