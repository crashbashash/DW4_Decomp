#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beMessenger.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beMessengerArgData.h"
#include "dw4/game/beMessengerDelay.h"
#include "dw4/game/beMessengerGroup.h"
#include "dw4/game/beMessengerWork.h"
#include "dw4/game/listAppend.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igResult.h"
#include <string.h>
#include "dw4/maths/igMatrix44f.h"

#include "dw4/support/emptyString.h"
#include "dw4/core/igMetaEnum.h"

extern "C" {
extern int g_resolveEnumLastMetaEnum[4];
extern int g_resolveEnumLastName[4];
extern int g_resolveEnumLastValue[4];
extern char SEARCH[], FIND_SPACE_3[];
}

/* igInsightCore::_worldTime nanoseconds of one 60 Hz frame. */
#define FRAME_TIME 16666666ULL

namespace Gap {
namespace Bec {

/* A string field takes a pooled text the caller interned. matching construct: the token is the caller's variable, declared
 * ahead of the record, which igStringRef's own assignment would allocate after it. */
#define INTERN(text) StringPool_Intern(InternedStrings::get(), text)
#define STORE_TEXT(record, field, token) { releaseString((record)->field.p); (record)->field.p = (token); }

/* The memory pool for an object `owner` creates: its own, or the default one. */
static inline igMemoryPoolView *poolFor(igObject *owner) {
    igMemoryPoolView *pool = owner->getMemoryPool();
    return g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
}

/* Gives back the memory of an emptied list beyond four elements. */
template <class List> static inline void shrinkList(List *list) {
    if (list->_capacity > 4) {
        list->setCapacity(4);
    }
}

void beMessenger::initializeMemory() {
    {
        igSmartPointer<beMessengerArgData> argData(beMessengerArgData::_instantiateFromPool(poolFor(this)));
        _argData = argData;
    }
    _workStack->setCapacity(64);
    _workStack->setCount(64);
    for (int i = 0; i < 64; i++) {
        igSmartPointer<beMessengerWork> object(beMessengerWork::_instantiateFromPool(poolFor(this)));
        _workStack->set(i, object);
    }
    _delayStack->setCapacity(32);
    _delayStack->setCount(32);
    for (int i = 0; i < 32; i++) {
        igSmartPointer<beMessengerDelay> object(beMessengerDelay::_instantiateFromPool(poolFor(this)));
        _delayStack->set(i, object);
    }
    _pushPopStack->setCapacity(4);
    _pushPopStack->setCount(4);
    for (int i = 0; i < 4; i++) {
        igSmartPointer<beMessengerArgData> object(beMessengerArgData::_instantiateFromPool(poolFor(this)));
        _pushPopStack->set(i, object);
    }
    _pushPopCount = 0;
    _isMemoryAssign = 1;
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
    _isMemoryAssign = 0;
}

void beMessengerArgData::clear() {
    _isRunCheck = 0;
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
    _isUse = 0;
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

bool beMessenger::appendInfo(igInfo *info) {
    if (_isMemoryAssign == 0) {
        initializeMemory();
    }
    return 0;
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
    if (_isMemoryAssign != 0) {
        int count = _delayStack->_count;
        if (count != 0) {
            if (_freezeTime == 0) {
                long long now = worldTimeOf(_insight);
                for (int i = 0; i < count; i++) {
                    igSmartPointer<beMessengerDelay> row(_delayStack->get(0), kRetainReference);
                    if (!row->_isUse) break;
                    if (now < sendTimeOf(row)) break;
                    selectReceivers(row->_groupName, row->_infoName, row->_ramNo);
                    {
                        igSmartPointer<beMessengerArgData> saved(0);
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
    if ((g_resolveEnumLastMetaEnum[0] == (int)metaEnum) && (strcmp((const char *)&g_resolveEnumLastName[0], name) == 0)) {
        return g_resolveEnumLastValue[0];
    }
    if (metaEnum->getEnumValue(name, value) == g_resultSuccess) {
        g_resolveEnumLastMetaEnum[0] = (int)metaEnum;
        strcpy((char *)&g_resolveEnumLastName[0], name);
        g_resolveEnumLastValue[0] = value;
        return value;
    }
    return -1;
}

void beMessenger::registerReceiver(beBaseInfoRam *ram, const char *group, const char *name, int id) {
    igSmartPointer<beMessengerGroup> receivers(_groupList->search((igStringMetaField *)igNamedObject::k_name, group), kRetainReference);
    if (receivers == 0) {
        receivers = beMessengerGroup::_instantiateRefFromPool(poolFor(this));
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

/* A second reader of the info name; the first load is not reused for the null-handling comparison,
 * and this access path does not either. */
static inline const char *infoNameOf(const beMessengerWork *work) { return work->_infoName; }

/* Moves the receivers a message addresses to the front of the work stack, looking them up when none of the
 * stacked records names them. */
void beMessenger::selectReceivers(const char *group, const char *name, int id) {
    char *token;
    int k;
    unsigned char found;
    int count;
    beMessengerWork *work;
    const int *ramNo;
    beMessengerGroup *receivers;
    igIntList *ramNos;
    int i, n;
    int m;

    if (!_isMemoryAssign) {
        initializeMemory();
    } else {
        _argData->clear();
    }

    found = 0;
    n = _workStack->_count;
    for (i = 0; i < n; i++) {
        igSmartPointer<beMessengerWork> item(_workStack->get(i), kRetainReference);
        if (!item->_groupName.p) continue;
        if (strcmp(item->_groupName, group)) continue;
        if (item->_infoName.p == 0 || name == 0) {
            if (infoNameOf(item) != name) continue;
        } else if (strcmp(item->_infoName, name)) continue;
        item->_ramNo = id;
        if (i) {
            _workStack->remove(i);
            _workStack->insert(0, item);
        }
        found = 1;
        break;
    }
    if (found == 0) {
        igSmartPointer<beMessengerWork> item(_workStack->get(_workStack->getCount() - 1), kRetainReference);
        {
            beMessengerWork *record = item.p;
            token = INTERN(group);
            STORE_TEXT(record, _groupName, token)
        }
        {
            beMessengerWork *record = item.p;
            token = INTERN(name);
            STORE_TEXT(record, _infoName, token)
        }
        item->_ramNo = id;
        item->_findRamNoList->removeAll();
        shrinkList(item->_findRamNoList.p);
        item->_findRamList->removeAll();
        shrinkList(item->_findRamList.p);
        _workStack->remove(_workStack->getCount() - 1);
        _workStack->insert(0, item);
    }

    work = _workStack->get(0);
    if (work->_findRamList->_count == 0) {
        receivers = _groupList->search((igStringMetaField *)igNamedObject::k_name, work->_groupName);
        if (receivers) {
            m = receivers->_ramList->_count;
            for (k = 0; k < m; k++) {
                const char *infoName = receivers->_infoNameList->get(k);
                if (!(work->_infoName.p && infoName) || !strcmp(work->_infoName, infoName)) {
                    /* matching construct: igIntList::append written out — its element index is this function's own
                     * variable, declared ahead of `receivers` */
                    ramNo = &receivers->_ramNoList->getArray()[k];
                    ramNos = work->_findRamNoList;
                    count = ramNos->_count;
                    if (count < ramNos->_capacity) {
                        ramNos->_count = ramNos->getCount() + 1;
                    } else {
                        ramNos->resizeAndSetCount(count + 1, 4);
                    }
                    ramNos->get(count) = *ramNo;
                    work->_findRamList->append(receivers->_ramList->get(k));
                }
            }
        }
    }
}

/* Delivers a message to the selected receivers. "SEARCH" only counts them, and the find-space message answers
 * with the first receiver that is not running. */
void beMessenger::dispatchSelected(const char *message) {
    int count;
    beMessengerWork *work;
    work = _workStack->get(0);
    work->_message = message;
    count = work->_findRamList->getCount();
    if (strcmp(message, SEARCH) == 0) {
        int matches = 0;
        for (int i = 0; i < count; i++) {
            int ramNo = work->_findRamNoList->get(i);
            if (work->_ramNo == -1 || ramNo == -1 || ramNo == work->_ramNo) matches++;
        }
        if (matches) {
            appendTo(_argData->_boolList.operator->(), true);
            _argData->_intList->append(matches);
        } else {
            appendTo(_argData->_boolList.operator->(), false);
            _argData->_intList->append(0);
        }
    } else if (strcmp(message, FIND_SPACE_3) == 0) {
        igSmartPointer<beBaseInfoRam> space(0, kRetainReference);
        for (int i = 0; i < count; i++) {
            beBaseInfoRam *ram = work->_findRamList->get(i);
            if (ram->_isRun == 0) {
                space = ram;
                break;
            }
        }
        if (space) _argData->_objectList->append(space);
    } else {
        for (int i = 0; i < count; i++) {
            int wanted = work->_ramNo;
            beBaseInfoRam *ram = work->_findRamList->getArray()[i];
            if (wanted == -2) {
                if (ram->_isRun != 0) continue;
            } else {
                int ramNo = work->_findRamNoList->get(i);
                if (_argData->_isRunCheck == 1 && ram->_isRun == 0) continue;
                if (!(wanted == -1 || ramNo == -1 || ramNo == wanted)) continue;
            }
            beBaseInfoManager *manager = ram->_parentManager;
            if ((unsigned char)manager->onMessage(ram, work) == 0) manager->onMessageText(ram, message);
            if (work->_ramNo == -2) break;
        }
    }
}

void beMessenger::selectGroupRam(const char *group, int id) {
    selectReceivers(group, 0, id);
}

void beMessenger::selectGroup(const char *group) {
    selectReceivers(group, 0, -1);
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

void beMessenger::prepareDelayedSelection(const char *group, const char *name, int number) {
    char *token;
    if (_isMemoryAssign == 0) {
        initializeMemory();
    } else {
        _argData->clear();
    }
    igSmartPointer<beMessengerDelay> row(_delayStack->get(_delayStack->getCount() - 1), kRetainReference);
    if (row->_isUse) {
        row = beMessengerDelay::_instantiateRefFromPool(poolFor(this));
        _delayStack->append(row);
    }
    {
        beMessengerDelay *delay = row.p;
        token = INTERN(group);
        STORE_TEXT(delay, _groupName, token)
    }
    {
        beMessengerDelay *delay = row.p;
        token = INTERN(name);
        STORE_TEXT(delay, _infoName, token)
    }
    row->_ramNo = number;
}

/* Queues the prepared message `delay` frames from now, behind the messages sent before then. */
void beMessenger::enqueueSelected(const char *text, long long delay) {
    igSmartPointer<beMessengerDelay> row(_delayStack->get(_delayStack->getCount() - 1), kRetainReference);
    long long now = worldTimeOf(_insight);
    /* matching construct: variant sweep — the unsigned frame time keeps `now` a statement loaded ahead of the multiply */
    row->_sendTime = now + delay * FRAME_TIME;
    {
        igSmartPointer<beMessengerArgData> saved(0);
        saved = _argData;
        _argData = row->_argData;
        delayArguments(row, saved);
    }
    {
        beMessengerDelay *delay = row.p;
        delay->_message = text;
    }
    row->_isUse = 1;
    _delayStack->remove(_delayStack->getCount() - 1);

    int i;
    int count = _delayStack->_count;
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
    prepareDelayedSelection(group, 0, -1);
    enqueueSelected(message, delay);
}

void beMessenger::prepareDelayedGroup(const char *group) {
    prepareDelayedSelection(group, 0, -1);
}

void beMessenger::pushArgContext() {
    {
        igSmartPointer<beMessengerArgData> saved(0);
        saved = _argData;
        _argData = _pushPopStack->get(_pushPopStack->getCount() - 1);
        _pushPopStack->remove(_pushPopStack->getCount() - 1);
        _pushPopStack->insert(0, saved);
    }
    ++_pushPopCount;
}

void beMessenger::popArgContext() {
    _argData->clear();
    {
        igSmartPointer<beMessengerArgData> saved(0);
        saved = _argData;
        _argData = _pushPopStack->get(0);
        _pushPopStack->remove(0);
        _pushPopStack->append(saved);
    }
    --_pushPopCount;
}

void beMessenger::setRunCheck(unsigned char enabled) {
    _argData->_isRunCheck = enabled;
}

int beMessenger::getBoolCount() {
    return _argData->_boolList->getCount();
}

void beMessenger::resizeBool(int count) {
    _argData->_boolList->setCount(count);
}

void beMessenger::appendBool(unsigned char value) {
    appendTo(((igSmartPointer<Gap::Core::igTDataList<unsigned char> > &)_argData->_boolList).operator->(), value);
}

void beMessenger::clearBool() {
    _argData->_boolList->removeAll();
}

void beMessenger::setBool(int index, unsigned char value) {
    ((Gap::Core::igTDataList<unsigned char> *)_argData->_boolList.p)->set(index, value);
}

unsigned char beMessenger::getBool(int index) {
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
