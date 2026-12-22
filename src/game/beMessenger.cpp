#include "dw4/game/beBaseInfoManager.h"
#include "dw4/game/beMessenger.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/listAppend.h"
#include "dw4/game/receivers.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igResult.h"
#include <string.h>
#include "dw4/maths/igMatrix44f.h"

#include "dw4/support/emptyString.h"
#include "dw4/core/igMetaEnum.h"

/* The last lookup of resolveEnumValue. */
static igMetaEnum *g_resolveEnumLastMetaEnum;
static char g_resolveEnumLastName[64];
static int g_resolveEnumLastValue;

/* The selections that are remembered; the messages that can wait before the queue grows; the arguments that can be put aside while a receiver
 * sends messages of its own; and the elements an emptied list keeps room for. */
enum { REMEMBERED_SELECTIONS = 64, DELAYED_AT_FIRST = 32, SPARE_ARGUMENTS = 4, KEPT_ROOM = 4 };

/* igInsightCore::_worldTime nanoseconds of one 60 Hz frame. */
#define FRAME_TIME (1000000000ULL / 60)

namespace Gap {
namespace Bec {

/* Gives back the memory of an emptied list beyond a few elements. */
template <class List> static inline void shrinkList(List *list) {
    if (list->_capacity > KEPT_ROOM) {
        list->setCapacity(KEPT_ROOM);
    }
}

/* Makes the messenger's records: the arguments, the remembered selections, the queue and the spare arguments. */
void beMessenger::initializeMemory() {
    {
        igSmartPointer<beMessengerArgData> argData = beMessengerArgData::_instantiateRefFromPool(userPool(this));
        _argData = argData;
    }
    _workStack->setCapacity(REMEMBERED_SELECTIONS);
    _workStack->setCount(REMEMBERED_SELECTIONS);
    for (int i = 0; i < REMEMBERED_SELECTIONS; i++) {
        igSmartPointer<beMessengerWork> object = beMessengerWork::_instantiateRefFromPool(userPool(this));
        _workStack->set(i, object);
    }
    _delayStack->setCapacity(DELAYED_AT_FIRST);
    _delayStack->setCount(DELAYED_AT_FIRST);
    for (int i = 0; i < DELAYED_AT_FIRST; i++) {
        igSmartPointer<beMessengerDelay> object = beMessengerDelay::_instantiateRefFromPool(userPool(this));
        _delayStack->set(i, object);
    }
    _pushPopStack->setCapacity(SPARE_ARGUMENTS);
    _pushPopStack->setCount(SPARE_ARGUMENTS);
    for (int i = 0; i < SPARE_ARGUMENTS; i++) {
        igSmartPointer<beMessengerArgData> object = beMessengerArgData::_instantiateRefFromPool(userPool(this));
        _pushPopStack->set(i, object);
    }
    _pushPopCount = 0;
    _isMemoryAssign = true;
}

void beMessenger::resetMemory() {
    _argData = 0;
    _groupList->removeAll();
    _groupList->setCapacity(4);
    _workStack->removeAll();
    _workStack->setCapacity(4);
    _delayStack->removeAll();
    _delayStack->setCapacity(4);
    _pushPopStack->removeAll();
    _pushPopStack->setCapacity(4);
    _pushPopCount = 0;
    _freezeTime = 0;
    _isMemoryAssign = false;
}

void beMessengerArgData::clear() {
    _isRunCheck = false;
    _debugString = 0;
    _boolList->removeAll();
    shrinkList(_boolList.p);
    _intList->removeAll();
    shrinkList(_intList.p);
    _floatList->removeAll();
    shrinkList(_floatList.p);
    _longList->removeAll();
    shrinkList(_longList.p);
    _vec3fList->removeAll();
    shrinkList(_vec3fList.p);
    _matrix44fList->removeAll();
    shrinkList(_matrix44fList.p);
    _stringList->removeAll();
    shrinkList(_stringList.p);
    _objectList->removeAll();
    shrinkList(_objectList.p);
}

void beMessengerDelay::clear() {
    _isUse = false;
    _sendTime = 0;
    _groupName = 0;
    _infoName = 0;
    _ramNo = 0;
    _message = 0;
    _argData->clear();
}

void beMessenger::registerToInsight() {
    _insight->schedule(this);
}

void beMessenger::unRegisterFromInsight() {
    _insight->unschedule(this);
}

void beMessenger::begin() {
}

void beMessenger::end() {
}

/* The messenger takes no info. But removeAllInfos gave back its lists, so the first info that is offered afterwards makes them anew. */
bool beMessenger::appendInfo(igInfo *info) {
    if (!_isMemoryAssign) {
        initializeMemory();
    }
    return false;
}

void beMessenger::removeAllInfos() {
    resetMemory();
}

/* Hands a queued message its arguments. */
static inline void delayArguments(beMessengerDelay *delay, beMessengerArgData *arguments) { delay->_argData = arguments; }
static inline long long worldTimeOf(igInsightCore *insight) { return insight->_worldTime; }
static inline long long sendTimeOf(const beMessengerDelay *delay) { return delay->_sendTime; }

/* Sends the queued messages whose time has come, oldest first, and moves each sent row to the back of the
 * queue; while the clock is frozen it moves every queued time forward by the time spent frozen instead. */
void beMessenger::update() {
    if (_isMemoryAssign) {
        int count = _delayStack->getCount();
        if (count != 0) {
            if (_freezeTime == 0) {
                long long now = worldTimeOf(_insight);
                for (int i = 0; i < count; i++) {
                    igSmartPointer<beMessengerDelay> row(_delayStack->get(0));
                    if (!row->_isUse) break;
                    if (now < sendTimeOf(row)) break;
                    selectReceivers(row->_groupName, row->_infoName, row->_ramNo);
                    {
                        igSmartPointer<beMessengerArgData> saved;
                        saved = _argData;
                        _argData = row->_argData;
                        delayArguments(row, saved);
                    }
                    dispatchSelected(row->_message);
                    row->clear();
                    _delayStack->remove(0);
                    _delayStack->append(row);
                }
            } else {
                long long now = worldTimeOf(_insight);
                long long elapsed = now - _freezeTime;
                for (int i = 0; i < count; i++) {
                    beMessengerDelay *delay = _delayStack->get(i);
                    if (!delay->_isUse) break;
                    delay->_sendTime = elapsed + sendTimeOf(delay);
                }
                _freezeTime = now;
            }
            _argData->clear();
        }
    }
}

void beMessenger::setFreezeTime(int frozen) {
    if (frozen != 0) {
        _freezeTime = _insight->_worldTime;
        return;
    }
    _freezeTime = 0;
}

unsigned int beMessenger::resolveEnumValue(igMetaEnum *metaEnum, const char *name) {
    int value;
    if (g_resolveEnumLastMetaEnum == metaEnum && strcmp(g_resolveEnumLastName, name) == 0) {
        return g_resolveEnumLastValue;
    }
    if (metaEnum->getEnumValue(name, value) == g_resultSuccess) {
        g_resolveEnumLastMetaEnum = metaEnum;
        strcpy(g_resolveEnumLastName, name);
        g_resolveEnumLastValue = value;
        return value;
    }
    return -1;
}

void beMessenger::registerReceiver(beBaseInfoRam *ram, const char *group, const char *name, int id) {
    igSmartPointer<beMessengerGroup> receivers(_groupList->search((igStringMetaField *)igNamedObject::k_name, group));
    if (receivers == 0) {
        receivers = beMessengerGroup::_instantiateRefFromPool(userPool(this));
        receivers->setName(group);
        _groupList->append(receivers);
    }
    receivers->_ramList->append(ram);
    receivers->_infoNameList->append(name);
    receivers->_ramNoList->append(id);
}

void beMessenger::registerReceiverFromInfo(beBaseInfoRam *ram, const char *group) {
    const char *name = ram->_parentInfo->_name;
    int id = ram->_ramNo;
    registerReceiver(ram, group, name != 0 ? name : emptyString, id);
}

/* matching construct: the name a kept selection was made for. selectReceivers has it at hand when it calls this; but read in place, the
 * compiler takes it from there, and the game reads it from memory again. */
static inline const char *infoNameOf(const beMessengerWork *work) { return work->_infoName; }

/* Addresses a message: empties the arguments and moves the record of this group and info name to the front of the work stack. The stack
 * remembers the last selections with the receivers found; for a new one the oldest record is used, and the receivers are looked up in
 * their group. A missing info name on either side fits every one. The number is only kept here, dispatchSelected compares it. */
void beMessenger::selectReceivers(const char *group, const char *name, int id) {
    int k;
    bool found;
    int count;

    if (!_isMemoryAssign) {
        initializeMemory();
    } else {
        _argData->clear();
    }

    found = false;
    int workCount = _workStack->getCount();
    for (int i = 0; i < workCount; i++) {
        igSmartPointer<beMessengerWork> item(_workStack->get(i));
        if (!item->_groupName) continue;
        if (strcmp(item->_groupName, group)) continue;
        if (item->_infoName == 0 || name == 0) {
            if (infoNameOf(item) != name) continue;
        } else if (strcmp(item->_infoName, name)) continue;
        item->_ramNo = id;
        if (i) {
            _workStack->remove(i);
            _workStack->insert(0, item);
        }
        found = true;
        break;
    }
    if (found == false) {
        igSmartPointer<beMessengerWork> item(_workStack->get(_workStack->getCount() - 1));
        item->setGroupName(group);
        item->setInfoName(name);
        item->_ramNo = id;
        item->_findRamNoList->removeAll();
        shrinkList(item->_findRamNoList.p);
        item->_findRamList->removeAll();
        shrinkList(item->_findRamList.p);
        _workStack->remove(_workStack->getCount() - 1);
        _workStack->insert(0, item);
    }

    beMessengerWork *work = _workStack->get(0);
    if (work->_findRamList->getCount() == 0) {
        beMessengerGroup *receivers = _groupList->search((igStringMetaField *)igNamedObject::k_name, work->_groupName);
        if (receivers) {
            int receiverCount = receivers->_ramList->getCount();
            for (k = 0; k < receiverCount; k++) {
                const char *infoName = receivers->_infoNameList->get(k);
                if (!(work->_infoName && infoName) || !strcmp(work->_infoName, infoName)) {
                    /* matching construct: igIntList::append takes s4 instead of s3 for `receivers` (from word 424) whatever its
                     * place of declaration; the element index is this function's own variable here */
                    const int *ramNo = &receivers->_ramNoList->getArray()[k];
                    igIntList *ramNos = work->_findRamNoList;
                    count = ramNos->_count;
                    if (count < ramNos->_capacity) {
                        ramNos->_count = ramNos->getCount() + 1;
                    } else {
                        ramNos->resizeAndSetCount(count + 1, sizeof(int));
                    }
                    ramNos->get(count) = *ramNo;
                    work->_findRamList->append(receivers->_ramList->get(k));
                }
            }
        }
    }
}

/* Delivers a message to the selected receivers. "SEARCH" only counts them, and the find-space message answers
 * with the first receiver that is not running. A bug of the original: `work` is not held, so when the receivers'
 * answers select 64 others its record is given away while the loop still goes through it. */
void beMessenger::dispatchSelected(const char *message) {
    int count;
    beMessengerWork *work = _workStack->get(0);
    work->_message = message;
    count = work->_findRamList->getCount();
    if (strcmp(message, "SEARCH") == 0) {
        int matches = 0;
        for (int i = 0; i < count; i++) {
            int ramNo = work->_findRamNoList->get(i);
            if (work->_ramNo == ANY_RAM || ramNo == ANY_RAM || ramNo == work->_ramNo) matches++;
        }
        if (matches) {
            appendTo(_argData->_boolList.operator->(), true);
            _argData->_intList->append(matches);
        } else {
            appendTo(_argData->_boolList.operator->(), false);
            _argData->_intList->append(0);
        }
    } else if (strcmp(message, "FIND_SPACE") == 0) {
        igSmartPointer<beBaseInfoRam> space(0);
        for (int i = 0; i < count; i++) {
            beBaseInfoRam *ram = work->_findRamList->get(i);
            if (!ram->_isRun) {
                space = ram;
                break;
            }
        }
        if (space) _argData->_objectList->append(space);
    } else {
        for (int i = 0; i < count; i++) {
            int wanted = work->_ramNo;
            beBaseInfoRam *ram = work->_findRamList->getArray()[i];
            if (wanted == IDLE_RAM) {
                if (ram->_isRun) continue;
            } else {
                int ramNo = work->_findRamNoList->get(i);
                if (_argData->_isRunCheck == 1 && !ram->_isRun) continue;
                if (!(wanted == ANY_RAM || ramNo == ANY_RAM || ramNo == wanted)) continue;
            }
            beBaseInfoManager *manager = ram->_parentManager;
            if (manager->onMessage(ram, work) == false) manager->onMessageText(ram, message);
            if (work->_ramNo == IDLE_RAM) break;
        }
    }
}

void beMessenger::selectGroupRam(const char *group, int id) {
    selectReceivers(group, 0, id);
}

void beMessenger::selectGroup(const char *group) {
    selectReceivers(group, 0, ANY_RAM);
}

void beMessenger::sendNamed(const char *group, const char *name, int id, const char *message) {
    selectReceivers(group, name, id);
    dispatchSelected(message);
}

void beMessenger::sendRam(const char *group, int id, const char *message) {
    selectGroupRam(group, id);
    dispatchSelected(message);
}

void beMessenger::sendGroup(const char *group, const char *message) {
    selectGroup(group);
    dispatchSelected(message);
}

/* Addresses a message to be sent later: its receivers go into the last record of the queue, and a new one is added when that is taken.
 * The sender then appends the arguments and calls enqueueSelected. */
void beMessenger::prepareDelayedSelection(const char *group, const char *name, int number) {
    if (!_isMemoryAssign) {
        initializeMemory();
    } else {
        _argData->clear();
    }
    igSmartPointer<beMessengerDelay> row(_delayStack->get(_delayStack->getCount() - 1));
    if (row->_isUse) {
        row = beMessengerDelay::_instantiateRefFromPool(userPool(this));
        _delayStack->append(row);
    }
    row->setGroupName(group);
    row->setInfoName(name);
    row->_ramNo = number;
}

/* Queues the prepared message `frames` frames from now, behind the messages sent before then. The record takes the current arguments,
 * the messenger the record's old ones, so nothing is copied. The records in use stand first in the queue, by their time. */
void beMessenger::enqueueSelected(const char *message, long long frames) {
    igSmartPointer<beMessengerDelay> row(_delayStack->get(_delayStack->getCount() - 1));
    unsigned long long now = worldTimeOf(_insight);
    row->_sendTime = now + frames * FRAME_TIME;
    {
        igSmartPointer<beMessengerArgData> saved;
        saved = _argData;
        _argData = row->_argData;
        delayArguments(row, saved);
    }
    {
        beMessengerDelay *queued = row.p;
        queued->_message = message;
    }
    row->_isUse = true;
    _delayStack->remove(_delayStack->getCount() - 1);

    int i;
    int count = _delayStack->getCount();
    for (i = 0; i < count; i++) {
        beMessengerDelay *other = _delayStack->get(i);
        if (!other->_isUse) break;
        if (sendTimeOf(other) > sendTimeOf(row)) break;
    }
    _delayStack->insert(i, row);
}

void beMessenger::sendDelayedNamed(const char *group, const char *name, int id, const char *message, long long delay) {
    prepareDelayedSelection(group, name, id);
    enqueueSelected(message, delay);
}

void beMessenger::sendDelayedGroup(const char *group, const char *message, long long delay) {
    prepareDelayedSelection(group, 0, ANY_RAM);
    enqueueSelected(message, delay);
}

void beMessenger::prepareDelayedGroup(const char *group) {
    prepareDelayedSelection(group, 0, ANY_RAM);
}

void beMessenger::pushArgContext() {
    {
        igSmartPointer<beMessengerArgData> saved;
        saved = _argData;
        _argData = _pushPopStack->get(_pushPopStack->getCount() - 1);
        _pushPopStack->remove(_pushPopStack->getCount() - 1);
        _pushPopStack->insert(0, saved);
    }
    _pushPopCount++;
}

void beMessenger::popArgContext() {
    _argData->clear();
    {
        igSmartPointer<beMessengerArgData> saved;
        saved = _argData;
        _argData = _pushPopStack->get(0);
        _pushPopStack->remove(0);
        _pushPopStack->append(saved);
    }
    _pushPopCount--;
}

void beMessenger::setRunCheck(bool enabled) {
    _argData->_isRunCheck = enabled;
}

int beMessenger::getBoolCount() {
    return _argData->_boolList->getCount();
}

void beMessenger::resizeBool(int count) {
    _argData->_boolList->setCount(count);
}

void beMessenger::appendBool(bool value) {
    appendTo(_argData->_boolList.operator->(), value);
}

void beMessenger::clearBool() {
    _argData->_boolList->removeAll();
}

void beMessenger::setBool(int index, bool value) {
    _argData->_boolList->set(index, value);
}

bool beMessenger::getBool(int index) {
    return _argData->_boolList->get(index);
}

int beMessenger::getIntCount() {
    return _argData->_intList->getCount();
}

void beMessenger::appendInt(int value) {
    _argData->_intList->append(value);
}

void beMessenger::clearInt() {
    _argData->_intList->removeAll();
}

void beMessenger::setInt(int index, int value) {
    _argData->_intList->set(index, value);
}

int beMessenger::getInt(int index) {
    return _argData->_intList->get(index);
}

int beMessenger::getFloatCount() {
    return _argData->_floatList->getCount();
}

void beMessenger::appendFloat(float value) {
    _argData->_floatList->append(value);
}

float beMessenger::getFloat(int index) {
    return _argData->_floatList->get(index);
}

int beMessenger::getLongCount() {
    return _argData->_longList->getCount();
}

void beMessenger::appendLong(long long value) {
    appendTo(_argData->_longList.operator->(), value);
}

long long beMessenger::getLong(int index) {
    return _argData->_longList->get(index);
}

int beMessenger::getVec3Count() {
    return _argData->_vec3fList->getCount();
}

void beMessenger::appendVec3(const igVec3f &value) {
    appendTo(_argData->_vec3fList.operator->(), value);
}

void beMessenger::clearVec3() {
    _argData->_vec3fList->removeAll();
}

igVec3f beMessenger::getVec3(int index) {
    return _argData->_vec3fList->get(index);
}

int beMessenger::getMatrixCount() {
    return _argData->_matrix44fList->getCount();
}

void beMessenger::appendMatrix(const igMatrix44f &value) {
    appendTo(_argData->_matrix44fList.operator->(), value);
}

igMatrix44f beMessenger::getMatrix(int index) {
    return _argData->_matrix44fList->get(index);
}

int beMessenger::getObjectCount() {
    return _argData->_objectList->getCount();
}

void beMessenger::appendObject(igObject *object) {
    _argData->_objectList->append(object);
}

void beMessenger::clearObjects() {
    _argData->_objectList->removeAll();
}

igObject *beMessenger::getObject(int index) {
    return _argData->_objectList->get(index);
}

int beMessenger::getStringCount() {
    return _argData->_stringList->getCount();
}

void beMessenger::appendString(const char *text) {
    _argData->_stringList->append(text);
}

/* The string at index, borrowed from the list (the copy's reference is dropped again). */
const char *beMessenger::getString(int index) {
    return _argData->_stringList->get(index);
}
}
}
