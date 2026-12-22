#ifndef DW4_SCENEGRAPH_IGATTRSTACKMANAGER_H
#define DW4_SCENEGRAPH_IGATTRSTACKMANAGER_H

#include "dw4/core/igObject.h"
#include "dw4/attrs/igAttr.h"
#include "dw4/attrs/igAttrDefaultManager.h"
#include "dw4/attrs/igAttrList.h"
#include "dw4/attrs/igLightAttr.h"
#include "dw4/attrs/igLightStateAttr.h"
#include "dw4/attrs/igNonRefCountedAttrList.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igCapabilityManager.h"
#include "dw4/scenegraph/igAttrStack.h"
#include "dw4/scenegraph/igAttrStackList.h"
#include "dw4/scenegraph/igLightStateAttrPool.h"

namespace Gap {
namespace Sg {
/* A stack for each class of attribute. Before something is drawn it hands on only the attributes that changed.
 * 76 bytes. */
class igAttrStackManager : public igObject {
public:
    bool _stackChanged;                            /* +8 */
    char _pad9[3];
    int _numAttrStacks;                            /* +12 */
    igSmartPointer<igAttrStackList> _attrStacks;   /* +16 */
    igSmartPointer<igAttrList> _attrDefaults;      /* +20 */
    igSmartPointer<igIntList> _attrIncrementalUpdateList; /* +24 */
    igSmartPointer<igIntList> _attrRootUpdateList; /* +28 */
    igSmartPointer<igIntList> _nextAttrUpdateList; /* +32 */
    igSmartPointer<igNonRefCountedAttrList> _lightAttrAddrs; /* +36 */
    igSmartPointer<igIntList> _lightAttrStackAddrs; /* +40 */
    igSmartPointer<igNonRefCountedAttrList> _updateLightAttrs; /* +44 */
    void *_popProcData;                            /* +48 */
    igSmartPointer<igCapabilityManager> _capabilityManager; /* +52 */
    igSmartPointer<igAttrDefaultManager> _defaultManager; /* +56 */
    bool _simpleLightMgr;                          /* +60 */
    char _pad61[3];
    igSmartPointer<igLightStateAttrPool> _lightDisableAttrPool; /* +64 */
    int *_attrStackIndexTable;                     /* +68 */
    int _attrStackIndexTableSize;                  /* +72 */
    IG_OBJECT_DEFINE(igAttrStackManager)
    inline bool getSimpleLightManagementState() { return _simpleLightMgr; }
    static igMetaField *k_stackChanged;
private:
    static igMetaField *k_numAttrStacks;
    static igMetaField *k_attrStacks;
    static igMetaField *k_attrDefaults;
    static igMetaField *k_attrIncrementalUpdateList;
    static igMetaField *k_attrRootUpdateList;
    static igMetaField *k_nextAttrUpdateList;
    static igMetaField *k_lightAttrAddrs;
    static igMetaField *k_lightAttrStackAddrs;
    static igMetaField *k_updateLightAttrs;
    static igMetaField *k_popProcData;
    static igMetaField *k_capabilityManager;
    static igMetaField *k_defaultManager;
    static igMetaField *k_simpleLightMgr;
    static igMetaField *k_lightDisableAttrPool;
    static igMetaField *k_attrStackIndexTable;
    static igMetaField *k_attrStackIndexTableSize;
    static void registerClass(igMetaObject *meta);
public:
    void registerAttribute(igMetaObject *meta);
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    static void userRegister();
    static void userUnregister();
    void pushAttr(const igAttr *attribute);
    void popAttr(const igAttr *attribute);
    void popAttr(igMetaObject *meta);
    void popAttr(igMetaObject *meta, int unitID);
    void flushUpdateAttrs(igNonRefCountedAttrList *al);
    void flushUpdateAttrsNoReset(igNonRefCountedAttrList *al);
    void flushAttrs(igNonRefCountedAttrList *al);
    void setup(igMetaObject *rootMeta, igAttrDefaultManager *defaultManager, igCapabilityManager *capabilityManager);
    virtual void reset();
    bool getLightState(igLightAttr *light);
    void clearLightHandles();
    void pushLightState(igLightStateAttr *ls, bool override = false);
    void popLightState(igLightStateAttr *ls, bool override = false);
    void pushOverride(const igAttr *override);
    void popOverride(const igAttr *override);
private:
    static void _classDestructor();
public:
    inline int getAttrHandle(const igMetaObject *meta) const { return _attrStackIndexTable[meta->_id]; }
    inline int getAttrHandle(const igMetaObject *meta, int unitID) const { return getAttrHandle(meta) + unitID; }
    inline int getAttrHandle(const igAttr *attr, int unitID) const { return _attrStackIndexTable[attr->getAttrIndex()] + unitID; }
    inline int getAttrHandle(const igAttr *attr) const { return getAttrHandle(attr, attr->getUnitID()); }
    inline int getLightAttrHandle(const igLightStateAttr *lightState) const {
        const igLightAttr *light = lightState->_light;
        const int place = _lightAttrAddrs->sortedFind(light);
        const int offset = _lightAttrStackAddrs->get(place);
        return getAttrHandle(lightState, offset);
    }
    inline igAttrStack *getStack(int attrHandle) const { return _attrStacks->get(attrHandle); }
    inline igAttrStack *getStack(const igMetaObject *meta) const { return getStack(getAttrHandle(meta)); }
    inline igAttrStack *getStack(const igMetaObject *meta, int unitID) const { return getStack(getAttrHandle(meta, unitID)); }
    inline igAttrStack **getStacksArray() const { return const_cast<igAttrStack **>(_attrStacks->getArray()); }
    inline igAttr *getDefaultAttr(const igMetaObject *meta) const { return getDefaultAttr(meta, 0); }
    inline igAttr *getDefaultAttr(const igMetaObject *meta, int unitID) const { return getStack(getAttrHandle(meta, unitID))->_default; }
    inline igAttr *getTop(const igMetaObject *meta) const { return getTop(getAttrHandle(meta)); }
    inline igAttr *getTop(const igMetaObject *meta, int unitID) const { return getTop(getAttrHandle(meta, unitID)); }
    inline igAttr *getTop(int attrHandle) const {
        const igAttrStack *stack = getStack(attrHandle);
        return stack->isEmpty() ? 0 : stack->getTop();
    }
    inline igAttr *getTopOrDefault(const igMetaObject *meta) const { return getTopOrDefault(getAttrHandle(meta)); }
    inline igAttr *getTopOrDefault(const igMetaObject *meta, int unitID) const { return getTopOrDefault(getAttrHandle(meta, unitID)); }
    inline igAttr *getTopOrDefault(int attrHandle) const {
        const igAttrStack *stack = getStack(attrHandle);
        return stack->getTopOrDefault();
    }
    inline void fastPushAttr(const igAttr *attribute) {
        const int attrHandle = getAttrHandle(attribute);
        fastPushAttr(attribute, attrHandle);
    }
    inline void fastPushAttr(const igAttr *attribute, int attrHandle) {
        igAttrStack *attrStack = getStack(attrHandle);
        attrStack->push(attribute);
        updateAttrUpdateList(attrStack, attrHandle);
    }
    inline void fastPopAttr(const igAttr *attribute) {
        int attrHandle = getAttrHandle(attribute);
        fastPopAttr(attribute, attrHandle);
    }
    inline void fastPopAttr(const igAttr *attribute, int attrHandle) { fastPopAttr(attrHandle); }
    inline void fastPopAttr(const igMetaObject *meta) { int attrHandle = getAttrHandle(meta); fastPopAttr(attrHandle); }
    inline void fastPopAttr(const igMetaObject *meta, int unitID) {
        int attrHandle = getAttrHandle(meta, unitID);
        fastPopAttr(attrHandle);
    }
    inline void fastPopAttr(int attrHandle) {
        igAttrStack *attrStack = getStack(attrHandle);
        igAttr *popped = attrStack->getTop();
        if (attrStack->_popProc) {
            ((void (*)(igAttr *, void *))attrStack->_popProc)(popped, _popProcData);
        }
        attrStack->pop();
        updateAttrUpdateList(attrStack, attrHandle);
    }
    inline void fastPushOverride(const igAttr *override) {
        const int attrHandle = getAttrHandle(override);
        fastPushOverride(override, attrHandle);
    }
    inline void fastPushOverride(const igAttr *override, int attrHandle) {
        igAttrStack *attrStack = getStack(attrHandle);
        attrStack->pushOverride(override);
        updateAttrUpdateList(attrStack, attrHandle);
    }
    inline void fastPopOverride(const igAttr *override) {
        int attrHandle = getAttrHandle(override);
        fastPopOverride(override, attrHandle);
    }
    inline void fastPopOverride(const igAttr *override, int attrHandle) {
        igAttrStack *attrStack = getStack(attrHandle);
        igAttr *popped = attrStack->getTop();
        if (attrStack->_popProc && popped == override) {
            ((void (*)(igAttr *, void *))attrStack->_popProc)(popped, _popProcData);
        }
        attrStack->popOverride();
        updateAttrUpdateList(attrStack, attrHandle);
    }
private:
    void updateAttrUpdateList(igAttrStack *attrStack, int attrHandle);
};
}
}

#endif
