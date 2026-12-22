#ifndef DW4_GAME_NDMW_BENDMWWINDOW_H
#define DW4_GAME_NDMW_BENDMWWINDOW_H

#include "dw4/core/igObject.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRefList.h"
#include "dw4/game/ndmw/beNDMWWindowList.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/game/stateSteps.h"
#include "dw4/insight/igInsightCore.h"

namespace Gap {
namespace Bec {
/* The base of all windows of the menus. A window has child windows, belongs to one player, and hands its answer to
 * its parent. 80 bytes. */
class beNDMWWindow : public igObject {
public:
    igInsightCore *_insight;                       /* +8 */
    beMessenger *_messenger;                       /* +12 */
    bePadManager *_padManager;                     /* +16 */
    int _playerNo;                                 /* +20 */
    bool _isRun;                                   /* +24 */
    char _pad25[3];
    int _st0;                                      /* +28 */
    int _st1;                                      /* +32 */
    int _st2;                                      /* +36 */
    int _st3;                                      /* +40 */
    int _entCode;                                  /* +44 */
    int _retCode;                                  /* +48 */
    igSmartPointer<beNDMWWindowList> _subWindow;   /* +52 */
    igSmartPointer<beNDMWWindow> _mother;          /* +56 */
    igSmartPointer<igStringRefList> _textCloseTypeList; /* +60 */
    igSmartPointer<igStringRefList> _textCloseNameList; /* +64 */
    igSmartPointer<igStringRefList> _modelCloseInfoNameList; /* +68 */
    igSmartPointer<igIntList> _modelCloseRamNoList; /* +72 */
    igSmartPointer<igStringRefList> _modelCloseSeqNameList; /* +76 */
    IG_ABSTRACT_OBJECT_DEFINE(beNDMWWindow)
private:
    static igMetaField *k_insight;
public:
    static igMetaField *k_messenger;
    static igMetaField *k_padManager;
    static igMetaField *k_playerNo;
    static igMetaField *k_isRun;
    static igMetaField *k_st0;
    static igMetaField *k_st1;
    static igMetaField *k_st2;
    static igMetaField *k_st3;
    static igMetaField *k_entCode;
    static igMetaField *k_retCode;
    static igMetaField *k_subWindow;
    static igMetaField *k_mother;
    static igMetaField *k_textCloseTypeList;
    static igMetaField *k_textCloseNameList;
    static igMetaField *k_modelCloseInfoNameList;
    static igMetaField *k_modelCloseRamNoList;
    static igMetaField *k_modelCloseSeqNameList;
    virtual void update() = 0;
    void bindContext(beNDMWWindow *mother, igInsightCore *insight, int playerNo, int entCode);
    void updateTree();
    void queueText(const char *textType, const char *textName, const char *text, const char *align);
    void queueNumberText(const char *textType, const char *textName, int number, const char *align);
    void queueObjectText(const char *textType, const char *textName, igSmartPointer<igObject> textObject, const char *align);
    void runMessageScript(const char *chunk, int callNo);
    void clearTextElement(const char *textType, const char *textName);
    void clearQueuedText();
    void presentModel(const char *model, int id, const char *sequence, const char *close, igVec3f position);
    void presentModelAtOrigin(const char *model, int id, const char *sequence, const char *close);
    void sendModelSequence(const char *model, int id, const char *sequence);
    void playQueuedModelClose();
    bool pollCloseComplete();
    void requestChildrenClose();
};
}
}

namespace Gap {
namespace Bec {

/* A window's state (_st0). updateTree() closes the children of a window that has reached WINDOW_CLOSE; WINDOW_WAIT_CLOSED
 * waits until its models have stopped and its children are gone. WINDOW_RELOAD is for beNDMWWindowSelect alone: it takes a new
 * number of rows, moves the cursor to the first and runs on. Within a state _st1 is the step, _st2 the step's phase, and _st3
 * holds what the step needs. */
enum WindowState { WINDOW_OPEN, WINDOW_RUN, WINDOW_CLOSE, WINDOW_WAIT_CLOSED, WINDOW_RELOAD };

/* _retCode while no row is chosen, and when a child window was cancelled. */
enum { SELECT_NONE = -1 };

/* Rows on a page of the lists of devices, disks and digivolve techniques. */
enum { DEVICE_ROWS = 12, DISK_ROWS = 10, TECHNIQUE_ROWS = 8 };

/* The phases (_st2) of a step that opens a child window and waits until it has closed, and of one that opens a menu and
 * describes the chosen row meanwhile. */
enum ChildWindowPhase { CHILD_OPEN, CHILD_WAIT };
enum MenuPhase { MENU_OPEN, MENU_DESCRIBE, MENU_WAIT };

/* The device list (beNDMWStatusCtrlD0) as its parents see it: the step it runs in, and the phase that a parent sets for the
 * list to open again after a pick. */
enum DeviceListStep { DEVICE_LIST_REFRESH, DEVICE_LIST_CHOOSE, DEVICE_LIST_PICKED };
enum { DEVICE_LIST_REOPEN = 1 };

/* A window's children. It takes the window by reference: a loop over them then reads the list again on each pass. */
static inline beNDMWWindowList *subWindows(const beNDMWWindow &window) { return window._subWindow; }

/* The first child window of a class, or null. */
template <class T> static inline T *findChild(const beNDMWWindow &window) {
    T *child = 0;
    for (int i = 0; i < subWindows(window)->_count; i++) {
        child = T::dynamicCast(subWindows(window)->get(i));
        if (child != 0) break;
    }
    return child;
}

/* Puts a new window into its parent's children; it belongs to the parent's player. */
template <class Window, class Child> static inline void addChild(Window *parent, const igSmartPointer<Child> &child, int entCode) {
    child->bindContext(parent, parent->_insight, parent->_playerNo, entCode);
    parent->_subWindow->append(child.p);
}

/* Opens a child window that needs nothing more than its entry code. A macro: in an inline function the release of the
 * reference would become a call. */
#define OPEN_CHILD(Child, entCode) { \
    igSmartPointer<Child> child = Child::_instantiateRefFromPool(userPool(this)); \
    addChild(this, child, entCode); }

/* A child that closes leaves the list, and its result is in the parent's _retCode: a step that opened one counts the
 * children and waits until the count changes. */
template <class Window> static inline void countChildren(Window *window) { window->_nowProcKazu = window->_subWindow.p->_count; }
template <class Window> static inline bool childClosed(const Window *window) { return window->_subWindow.p->_count != window->_nowProcKazu; }

/* Two macros: in inline functions the lists' and strings' own functions would stay calls.
 * Notes a text cell that the window empties and hides when it closes. */
#define CLOSE_TEXT_LATER(window, textType, cell) { \
    (window)->_textCloseTypeList->append(textType); \
    (window)->_textCloseNameList->append(cell); }
/* Empties the list of models to close: they closed already, and the window opens others. */
#define DROP_MODEL_CLOSES(window) { \
    (window)->_modelCloseInfoNameList->removeAll(); \
    (window)->_modelCloseRamNoList->removeAll(); \
    (window)->_modelCloseSeqNameList->removeAll(); }

/* Closes what the window shows and its children, and goes on to wait for the end of it. */
static inline void beginClose(beNDMWWindow *window) {
    window->playQueuedModelClose();
    window->clearQueuedText();
    window->requestChildrenClose();
    nextState(window);
}
}
}

#endif
