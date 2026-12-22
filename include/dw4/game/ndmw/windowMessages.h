#ifndef DW4_NDMW_WINDOWMESSAGES_H
#define DW4_NDMW_WINDOWMESSAGES_H

#include "dw4/support/reflected.h"

/* The messages the menu windows send in the name of the player they belong to. */
namespace Gap {
namespace Bec {

/* GAMERAM: select a player's record; the reply's first object is the record. */
template <class Window> static inline void selectPlayer(Window *window, int playerNo) {
    window->_messenger->selectGroup("GAMERAM");
    window->_messenger->appendInt(playerNo);
    window->_messenger->dispatchSelected("GETPLAYER");
}

/* The record of the window's player, or of another player. */
template <class Window> static inline beDataObjList *getPlayer(Window *window) {
    window->_messenger->selectGroup("GAMERAM");
    window->_messenger->appendInt(window->_playerNo);
    window->_messenger->dispatchSelected("GETPLAYER");
    return (beDataObjList *)window->_messenger->getObject(0);
}

template <class Window> static inline beDataObjList *getPlayer(Window *window, int playerNo) {
    selectPlayer(window, playerNo);
    return (beDataObjList *)window->_messenger->getObject(0);
}

/* GAMERAM: work the player's stats out again from the equipment. */
template <class Window> static inline void recalcPlayer(Window *window) {
    window->_messenger->selectReceivers("GAMERAM", 0, 0);
    window->_messenger->appendInt(window->_playerNo);
    window->_messenger->dispatchSelected("RECALCPLAYER");
}

/* SOUND: play a sound of the menus. */
template <class Window> static inline void playSound(Window *window, const char *name) {
    window->_messenger->selectGroup("SOUND");
    window->_messenger->appendString(name);
    window->_messenger->dispatchSelected("PLAY");
}

/* SUBWND: ONPREVIEW and OFPREVIEW show and end the stat preview of a device, UPDATE redraws the status windows. */
template <class Window> static inline void sendSubWindow(Window *window, const char *command) {
    window->_messenger->selectGroup("SUBWND");
    window->_messenger->appendInt(window->_playerNo);
    window->_messenger->dispatchSelected(command);
}

/* TEXTCTL: write a text into a cell (text type, cell name), and show it (DISPON) or hide it (DISPOFF). */
template <class Window> static inline void setCellText(Window *window, const char *textType, const char *cell, const char *text) {
    window->_messenger->selectGroup("TEXTCTL");
    window->_messenger->appendString(textType);
    window->_messenger->appendString(cell);
    window->_messenger->appendString(text);
    window->_messenger->dispatchSelected("TEXTSET");
}

template <class Window> static inline void switchCell(Window *window, const char *textType, const char *cell, const char *onOff) {
    window->_messenger->selectGroup("TEXTCTL");
    window->_messenger->appendString(textType);
    window->_messenger->appendString(cell);
    window->_messenger->appendString(onOff);
    window->_messenger->dispatchSelected("SWITCH");
}

}
}

#endif
