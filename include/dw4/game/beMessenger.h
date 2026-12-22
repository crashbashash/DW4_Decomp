#ifndef DW4_GAME_BEMESSENGER_H
#define DW4_GAME_BEMESSENGER_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beMessengerArgData.h"
#include "dw4/game/beMessengerArgDataList.h"
#include "dw4/game/beMessengerDelayList.h"
#include "dw4/game/beMessengerGroupList.h"
#include "dw4/game/beMessengerWorkList.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* Carries messages between scripts, managers and models, by group, name and number, in the tick they are sent or
 * later. 56 bytes. */
class beMessenger : public igInfoManager {
public:
    igSmartPointer<beMessengerArgData> _argData;   /* +16 */
    igSmartPointer<beMessengerGroupList> _groupList; /* +20 */
    igSmartPointer<beMessengerWorkList> _workStack; /* +24 */
    igSmartPointer<beMessengerDelayList> _delayStack; /* +28 */
    igSmartPointer<beMessengerArgDataList> _pushPopStack; /* +32 */
    int _pushPopCount;                             /* +36 */
    long long _freezeTime;                         /* +40 */
    bool _isMemoryAssign;                          /* +48 */
    char _pad49[7];
    IG_OBJECT_DEFINE(beMessenger)
    static igMetaField *k_argData;
    static igMetaField *k_groupList;
    static igMetaField *k_workStack;
    static igMetaField *k_delayStack;
    static igMetaField *k_pushPopStack;
    static igMetaField *k_pushPopCount;
    static igMetaField *k_freezeTime;
    static igMetaField *k_isMemoryAssign;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
    const char *getString(int index);
    float getFloat(int index);
    igObject *getObject(int index);
    igVec3f getVec3(int index);
    int getBoolCount();
    int getFloatCount();
    int getInt(int index);
    int getIntCount();
    int getLongCount();
    int getMatrixCount();
    int getObjectCount();
    int getStringCount();
    int getVec3Count();
    long long getLong(int index);
    bool getBool(int index);
    unsigned int resolveEnumValue(igMetaEnum *metaEnum, const char *name);
    void appendBool(bool value);
    void appendFloat(float value);
    void appendInt(int value);
    void appendLong(long long value);
    void appendMatrix(const igMatrix44f &value);
    igMatrix44f getMatrix(int index);
    void appendObject(igObject *object);
    void appendString(const char *text);
    void appendVec3(const igVec3f &value);
    void clearBool();
    void clearInt();
    void clearObjects();
    void clearVec3();
    void dispatchSelected(const char *message);
    void enqueueSelected(const char *text, long long delay);
    void initializeMemory();
    void popArgContext();
    void prepareDelayedGroup(const char *group);
    void prepareDelayedSelection(const char *group, const char *name, int number);
    void pushArgContext();
    void registerReceiver(beBaseInfoRam *ram, const char *group, const char *name, int id);
    void registerReceiverFromInfo(beBaseInfoRam *ram, const char *group);
    void resetMemory();
    void resizeBool(int count);
    void selectGroup(const char *group);
    void selectGroupRam(const char *group, int id);
    void selectReceivers(const char *group, const char *name, int id);
    void sendDelayedGroup(const char *group, const char *message, long long delay);
    void sendDelayedNamed(const char *group, const char *name, int id, const char *message, long long delay);
    void sendGroup(const char *group, const char *message);
    void sendNamed(const char *group, const char *name, int id, const char *message);
    void sendRam(const char *group, int id, const char *message);
    void setBool(int index, bool value);
    void setFreezeTime(int frozen);
    void setInt(int index, int value);
    void setRunCheck(bool enabled);
};
}
}

#endif
