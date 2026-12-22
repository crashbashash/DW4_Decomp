#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/be.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/bePadManager.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igVec3f.h"
#include <stdio.h>
#include "dw4/maths/igMathConstants.h"

namespace Gap {
namespace Bec {

void beNDMWWindow::queueText(const char *textType, const char *textName, const char *text, const char *align) {
    _messenger->selectReceivers("TEXTCTL", 0, -1);
    _messenger->appendString(textType);
    _messenger->appendString(textName);
    _messenger->appendString(align);
    _messenger->dispatchSelected("ALIGN");
    _messenger->selectReceivers("TEXTCTL", 0, -1);
    _messenger->appendString(textType);
    _messenger->appendString(textName);
    _messenger->appendString(text);
    _messenger->dispatchSelected("TEXTSET");
    _messenger->selectReceivers("TEXTCTL", 0, -1);
    _messenger->appendString(textType);
    _messenger->appendString(textName);
    _messenger->appendString("SET");
    _messenger->dispatchSelected("SWITCH");
    _textCloseTypeList->append(textType);
    _textCloseNameList->append(textName);
}

void beNDMWWindow::queueNumberText(const char *textType, const char *textName, int number, const char *align) {
    char text[16];
    sprintf(text, "%d", number);
    queueText(textType, textName, text, align);
}

void beNDMWWindow::queueObjectText(const char *textType, const char *textName, igSmartPointer<igObject> textObject, const char *align) {
    _messenger->selectReceivers("TEXTCTL", 0, -1);
    _messenger->appendString(textType);
    _messenger->appendString(textName);
    _messenger->appendString(align);
    _messenger->dispatchSelected("ALIGN");
    _messenger->selectReceivers("TEXTCTL", 0, -1);
    _messenger->appendString(textType);
    _messenger->appendString(textName);
    _messenger->appendObject(textObject.p);
    _messenger->dispatchSelected("TEXTSET");
    _messenger->selectReceivers("TEXTCTL", 0, -1);
    _messenger->appendString(textType);
    _messenger->appendString(textName);
    _messenger->appendString("SET");
    _messenger->dispatchSelected("SWITCH");
    _textCloseTypeList->append(textType);
    _textCloseNameList->append(textName);
}

static inline beLua *castToLuaManager(igObject *object) {
    if (object != 0 && object->isOfType(g_beLua_metaObject)) {
        return (beLua *)object;
    }
    return 0;
}

void beNDMWWindow::runMessageScript(const char *chunk, int callNo) {
    beLua *manager = castToLuaManager(_insight->getManagerByType(g_beLua_metaObject));
    g_txtCallNo = callNo;
    beLua__RunNamedChunk(manager, chunk, 0);
}

void beNDMWWindow::clearTextElement(const char *textType, const char *textName) {
    _messenger->selectReceivers("TEXTCTL", 0, -1);
    _messenger->appendString(textType);
    _messenger->appendString(textName);
    _messenger->appendString("CLR");
    _messenger->dispatchSelected("SWITCH");
}

void beNDMWWindow::clearQueuedText() {
    int count = _textCloseTypeList->_count;
    for (int i = 0; i < count; i++) {
        const char *textType = _textCloseTypeList->get(i);
        const char *textName = _textCloseNameList->get(i);
        clearTextElement(textType, textName);
    }
    _textCloseTypeList->removeAll();
    _textCloseNameList->removeAll();
}

/* Opens a model, or replays its opening sequence when it already runs. With a close sequence the model is queued for
 * the window's close. */
void beNDMWWindow::presentModel(const char *model, int id, const char *sequence, const char *close, igVec3f position) {
    _messenger->sendNamed("MODELCTRL", model, id, "ISRUN");
    if (_messenger->getBool(0)) {
        _messenger->sendNamed("MODELCTRL", model, id, sequence);
    } else {
        _messenger->selectReceivers("MODELCTRL", model, id);
        _messenger->appendString(sequence);
        _messenger->appendVec3(igVec3f(position));
        _messenger->dispatchSelected("GENERATE");
    }
    if (close != 0) {
        _modelCloseInfoNameList->append(model);
        _modelCloseRamNoList->append(id);
        _modelCloseSeqNameList->append(close);
    }
}

void beNDMWWindow::presentModelAtOrigin(const char *model, int id, const char *sequence, const char *close) {
    presentModel(model, id, sequence, close, g_vec3Zero);
}

void beNDMWWindow::sendModelSequence(const char *model, int id, const char *sequence) {
    _messenger->sendNamed("MODELCTRL", model, id, sequence);
}

void beNDMWWindow::playQueuedModelClose() {
    int i, id;
    int count = _modelCloseInfoNameList->_count;
    for (i = 0; i < count; i++) {
        const char *model = _modelCloseInfoNameList->get(i);
        id = _modelCloseRamNoList->get(i);
        const char *sequence = _modelCloseSeqNameList->get(i);
        sendModelSequence(model, id, sequence);
    }
}

/* Whether every queued model has stopped and every child window is gone; the close queue is emptied then. */
bool beNDMWWindow::pollCloseComplete() {
    int i, id;
    int count = _modelCloseInfoNameList->_count;
    for (i = 0; i < count; i++) {
        const char *model = _modelCloseInfoNameList->get(i);
        id = _modelCloseRamNoList->get(i);
        const char *sequence = _modelCloseSeqNameList->get(i);
        _messenger->sendNamed("MODELCTRL", model, id, "ISRUN");
        if (_messenger->getBoolCount() > 0 && _messenger->getBool(0)) return false;
    }
    if (_subWindow->_count) return false;
    _modelCloseInfoNameList->removeAll();
    _modelCloseRamNoList->removeAll();
    _modelCloseSeqNameList->removeAll();
    return true;
}

/* Moves every child window that still opens or runs to its close step. */
static inline void closeChildren(beNDMWWindow *mother) {
    int count = mother->_subWindow->_count;
    for (int i = 0; i < count; i++) {
        beNDMWWindow *window = mother->_subWindow->get(i);
        if (window->_st0 < 2) {
            window->_st0 = 2;
            window->_st3 = 0;
            window->_st2 = 0;
            window->_st1 = 0;
        }
    }
}

void beNDMWWindow::requestChildrenClose() {
    closeChildren(this);
}

void beNDMWWindow::bindContext(beNDMWWindow *mother, igInsightCore *insight, int playerNo, int entCode) {
    _mother = mother;
    _insight = insight;
    _messenger = (beMessenger *)insight->getManagerByType(beMessenger::getClassMeta());
    _padManager = (bePadManager *)insight->getManagerByType(bePadManager::getClassMeta());
    _playerNo = playerNo;
    _entCode = entCode;
}

/* Updates the window and its children; children that ended their run leave the list. */
void beNDMWWindow::updateTree() {
    if (_isRun) {
        update();
    }
    if (!_isRun || _st0 >= 2) {
        closeChildren(this);
    }
    int count = _subWindow->_count;
    for (int i = 0; i < count; i++) {
        _subWindow->get(i)->updateTree();
        if (!_subWindow->get(i)->_isRun) {
            _subWindow->remove(i);
            i--;
            count--;
        }
    }
}
}
}
