#ifndef DW4_SCENEGRAPH_IGACTORINFO_H
#define DW4_SCENEGRAPH_IGACTORINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igActor.h"
#include "dw4/scenegraph/igActorList.h"
#include "dw4/scenegraph/igAnimationCombinerList.h"
#include "dw4/scenegraph/igAnimationDatabase.h"
#include "dw4/scenegraph/igAppearanceList.h"

namespace Gap {
namespace Sg {
/* The figures of a file, with their appearances and animations. 40 bytes. */
class igActorInfo : public igInfo {
public:
    igSmartPointer<igActor> _actor;                /* +20 */
    igSmartPointer<igActorList> _actorList;        /* +24 */
    igSmartPointer<igAnimationDatabase> _animationDatabase; /* +28 */
    igSmartPointer<igAnimationCombinerList> _combinerList; /* +32 */
    igSmartPointer<igAppearanceList> _appearanceList; /* +36 */
    IG_OBJECT_DEFINE(igActorInfo)
private:
    static igMetaField *k_actor;
public:
    static igMetaField *k_actorList;
    static igMetaField *k_animationDatabase;
    static igMetaField *k_combinerList;
    static igMetaField *k_appearanceList;
    inline void setActor(igActor *actorParam) { _actor = actorParam; }
    inline const igActor *getActor() const { return _actor; }
    inline void setActorList(igActorList *actorListParam) { _actorList = actorListParam; }
    inline igActorList *getActorList() const { return _actorList; }
    inline void setAnimationDatabase(igAnimationDatabase *animationDatabaseParam) { _animationDatabase = animationDatabaseParam; }
    inline igAnimationDatabase *getAnimationDatabase() const { return _animationDatabase; }
    inline void setCombinerList(igAnimationCombinerList *combinerListParam) { _combinerList = combinerListParam; }
    inline igAnimationCombinerList *getCombinerList() const { return _combinerList; }
    inline void setAppearanceList(igAppearanceList *appearanceListParam) { _appearanceList = appearanceListParam; }
    inline igAppearanceList *getAppearanceList() const { return _appearanceList; }
};
}
}

#endif
