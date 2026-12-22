#ifndef DW4_GAME_NDMW_WINDOWMESSAGES_H
#define DW4_GAME_NDMW_WINDOWMESSAGES_H

#include "dw4/game/country.h"

/* The messages the menu windows send in the name of the player they belong to. */
namespace Gap {
namespace Bec {

/* GAMERAM: select a player's record; the reply's first object is the record. */
template <class Window> static inline void selectPlayer(Window *window, int playerNo) {
    window->_messenger->selectGroup("GAMERAM");
    window->_messenger->appendInt(playerNo);
    window->_messenger->dispatchSelected("GETPLAYER");
}

/* The same for the window's own player. */
template <class Window> static inline void selectPlayer(Window *window) {
    window->_messenger->selectGroup("GAMERAM");
    window->_messenger->appendInt(window->_playerNo);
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

/* GAMERAM: another request about the window's player. */
template <class Window> static inline void sendGameRam(Window *window, const char *command) {
    window->_messenger->selectGroup("GAMERAM");
    window->_messenger->appendInt(window->_playerNo);
    window->_messenger->dispatchSelected(command);
}

/* TEXTCTL: write the word before a level into a cell: "Lv", in Spain "Nv" (nivel).
 * matching construct: a macro; as an inline function the caller reads `cell` before the first message */
#define setLevelLabel(window, textType, cell) { \
    (window)->_messenger->selectGroup("TEXTCTL"); \
    (window)->_messenger->appendString(textType); \
    (window)->_messenger->appendString(cell); \
    if (g_country == COUNTRY_SPAIN) { \
        (window)->_messenger->appendString("Nv"); \
    } else { \
        (window)->_messenger->appendString("Lv"); \
    } \
    (window)->_messenger->dispatchSelected("TEXTSET"); }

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

/* TEXTCTL: write a text into a cell (text type, cell name; the name goes by reference: it is read when it is sent), and show it (DISPON) or hide it (DISPOFF). */
template <class Window> static inline void setCellText(Window *window, const char *textType, const char *const &cell, const char *text) {
    window->_messenger->selectGroup("TEXTCTL");
    window->_messenger->appendString(textType);
    window->_messenger->appendString(cell);
    window->_messenger->appendString(text);
    window->_messenger->dispatchSelected("TEXTSET");
}

template <class Window> static inline void switchCell(Window *window, const char *textType, const char *const &cell, const char *onOff) {
    window->_messenger->selectGroup("TEXTCTL");
    window->_messenger->appendString(textType);
    window->_messenger->appendString(cell);
    window->_messenger->appendString(onOff);
    window->_messenger->dispatchSelected("SWITCH");
}

template <class Window> static inline void setCellObject(Window *window, const char *textType, const char *const &cell, igObject *text) {
    window->_messenger->selectGroup("TEXTCTL");
    window->_messenger->appendString(textType);
    window->_messenger->appendString(cell);
    window->_messenger->appendObject(text);
    window->_messenger->dispatchSelected("TEXTSET");
}

template <class Window> static inline void alignCell(Window *window, const char *textType, const char *const &cell, const char *align) {
    window->_messenger->selectGroup("TEXTCTL");
    window->_messenger->appendString(textType);
    window->_messenger->appendString(cell);
    window->_messenger->appendString(align);
    window->_messenger->dispatchSelected("ALIGN");
}

/* TEXTCTL: a cell in a colour, in its own colour again, or in the grey of a row that cannot be chosen. */
template <class Window> static inline void colorCell(Window *window, const char *textType, const char *const &cell, const igVec3f &color) {
    window->_messenger->selectGroup("TEXTCTL");
    window->_messenger->appendString(textType);
    window->_messenger->appendString(cell);
    window->_messenger->appendVec3(color);
    window->_messenger->dispatchSelected("COLOR");
}

template <class Window> static inline void resetCellColor(Window *window, const char *textType, const char *const &cell) {
    window->_messenger->selectGroup("TEXTCTL");
    window->_messenger->appendString(textType);
    window->_messenger->appendString(cell);
    window->_messenger->dispatchSelected("DEFAULTCOLOR");
}

template <class Window> static inline void dimCell(Window *window, const char *textType, const char *const &cell) {
    window->_messenger->selectGroup("TEXTCTL");
    window->_messenger->appendString(textType);
    window->_messenger->appendString(cell);
    window->_messenger->dispatchSelected("CANCELCOLOR");
}

/* MODELCTRL: whether a model of the menus plays a sequence. */
template <class Window> static inline bool isPlaying(Window *window, const char *model, const char *sequence) {
    window->_messenger->selectReceivers("MODELCTRL", model, 0);
    window->_messenger->appendString(sequence);
    window->_messenger->dispatchSelected("ISSEQNAME");
    return window->_messenger->getBool(0);
}

/* TEXTCTL: a message about a cell with a text or without one, as the windows' base class and the load screens send it. */
template <class Window> static inline void sendCell(Window *window, const char *textType, const char *cell, const char *value, const char *command) {
    window->_messenger->selectReceivers("TEXTCTL", 0, -1);
    window->_messenger->appendString(textType);
    window->_messenger->appendString(cell);
    window->_messenger->appendString(value);
    window->_messenger->dispatchSelected(command);
}

template <class Window> static inline void sendCell(Window *window, const char *textType, const char *cell, const char *command) {
    window->_messenger->selectReceivers("TEXTCTL", 0, -1);
    window->_messenger->appendString(textType);
    window->_messenger->appendString(cell);
    window->_messenger->dispatchSelected(command);
}

/* DATABASE: the records of a database by its name. */
template <class Window> static inline beDataBase *openDatabase(Window *window, const char *name) {
    window->_messenger->sendNamed("DATABASE", name, 0, "GETDATABASE");
    return (beDataBase *)window->_messenger->getObject(0);
}

}
}

#endif
