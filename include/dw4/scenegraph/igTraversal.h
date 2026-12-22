#ifndef DW4_SCENEGRAPH_IGTRAVERSAL_H
#define DW4_SCENEGRAPH_IGTRAVERSAL_H

#include "dw4/core/igTimer.h"
#include "dw4/scenegraph/igSg.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igTraversalFunctionList.h"
#include "dw4/core/igMetaObject.h"

namespace Gap {
namespace Sg {
/* The functions of a plain traversal for a node and for a group (alchemy-kit_202309 igSg/igTraversal.h). */
IG_TRAVERSAL_RETURN igTraverseNode(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igTraverseGroup(igTraversal *traversal, igObject *object);
}
}
namespace Gap {
namespace Sg {
/* A walk over the scene graph. For each node it calls the function registered for the node's class. 32 bytes. */
class igTraversal : public igObject {
public:
    bool _nodeSelectProcEnabled;                   /* +8 */
    char _pad9[3];
    igTravNodeSelectFunction *_nodeSelectProc;     /* +12 */
    long long _timeLong;                           /* +16 */
    bool _userTimeState;                           /* +24 */
    char _pad25[3];
    igSmartPointer<igTraversalFunctionList> _travProcs; /* +28 */
    IG_OBJECT_DEFINE(igTraversal)
private:
    static igMetaField *k_nodeSelectProcEnabled;
    static igMetaField *k_nodeSelectProc;
protected:
    static igMetaField *k_timeLong;
    static igMetaField *k_userTimeState;
    static igMetaField *k_travProcs;
public:
    inline void setUserTimeState(bool userTimeStateParam) { _userTimeState = userTimeStateParam; }
    inline bool getUserTimeState() const { return _userTimeState; }
private:
    static igTraversalFunctionList *travProcs;
    static void registerClass(igMetaObject *meta);
protected:
    void cacheTravProcs() { _travProcs = travProcs; }
    static void _registerClass(igTraversalFunctionList *tpl, igMetaObject *meta);
public:
    inline static igTraversalFunctionList *_getTraversalFunctions() { return travProcs; }
    inline static void _setTraversalFunctions(igTraversalFunctionList *list) { travProcs = list; }
    static void userRegister();
    static void userUnregister();
    virtual void userInstantiate(bool fromPersistentObject);
    IG_TRAVERSAL_RETURN dispatch(igObject *node);
    virtual void begin(igNode *root);
    virtual void end(igNode *root);
    virtual void apply(igNode *root);
    inline void setNodeSelectFunctionState(bool en) { _nodeSelectProcEnabled = en; }
    inline bool getNodeSelectFunctionState() { return _nodeSelectProcEnabled; }
    inline void setNodeSelectFunction(igTravNodeSelectFunction *func) { _nodeSelectProc = func; }
    inline igTravNodeSelectFunction *getNodeSelectFunction() { return _nodeSelectProc; }
    inline virtual long long getTimeAsLong() {
        if (!_userTimeState) {
            return g_globalTimer->getTimeAsLong();
        }
        return _timeLong;
    }
    inline virtual void setTimeAsLong(long long time) { _timeLong = time; }
    inline void setTime(long long time) { setTimeAsLong(time); }
    inline long long getTime() { return getTimeAsLong(); }
    inline igTraversalFunctionList *getTraversalFunctions() { return _travProcs; }
    inline void setTraversalFunctions(igTraversalFunctionList *tp) { _travProcs = tp; }
    static inline int getNodeHandle(igMetaObject *meta) { return meta->_id; }
    static inline void setNodeHandle(igMetaObject *meta, int newNodeHandle) { meta->_id = newNodeHandle; }
    static void _setFunction(igTraversalFunctionList *tpl, igMetaObject *meta, igTraversalFunction *func);
private:
    static void arkRegisterUser();
    static void _classDestructor();
};
}
}

#endif
