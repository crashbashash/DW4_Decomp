#ifndef DW4_BASE_LIBRARY_H
#define DW4_BASE_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/support/typecast.h"
#include "dw4/core/igTDataList.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igResult.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igCharMetaField.h"
#include "dw4/core/igCompoundMetaField.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igDoubleMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIGBFile.h"
#include "dw4/core/igInfo.h"
#include "dw4/core/igInfoList.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/core/igMetaObjectListList.h"
#include "dw4/core/igObjectListList.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igRegistry.h"
#include "dw4/core/igShortMetaField.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igStringRefList.h"
#include "dw4/core/igStringRefListList.h"
#include "dw4/core/igUnsignedCharMetaField.h"
#include "dw4/core/igUnsignedIntMetaField.h"
#include "dw4/core/igUnsignedLongMetaField.h"
#include "dw4/core/igUnsignedShortMetaField.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igMatrix44d.h"
#include "dw4/maths/igVec2d.h"
#include "dw4/maths/igVec2f.h"
#include "dw4/maths/igVec3d.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec3uc.h"
#include "dw4/maths/igVec4uc.h"
#include "dw4/maths/unregisteredMetaFields.h"
#include "dw4/scenegraph/igTransform.h"
#include "dw4/scenegraph/igSceneInfo.h"
#include "dw4/scenegraph/igAnimationDatabase.h"
#include "dw4/scenegraph/igSegment.h"
#include "dw4/support/ClassRegistration.h"
#include <stdio.h>
#include "dw4/support/emptyString.h"
#include "dw4/core/igStringRef.h"
#include "dw4/support/list-services.h"
#include "dw4/base/igOptBase.h"
#include "dw4/scenegraph/igNonRefCountedNodeList.h"

typedef void (*igMetaObjectCallback)();


#include "dw4/attrs/igObjectList.h"

/* The lists core still declares as flat structs, as the kit's typed lists. */
typedef Gap::Core::igTObjectList<igMetaObject> MetaObjectList;
typedef Gap::Core::igTObjectList<MetaObjectList> MetaObjectListList;
class StringRefList : public Gap::Core::igTDataList<igStringRef> {
    typedef Gap::Core::igTDataList<igStringRef> Parent;
public:
    inline int sortedFind(igStringRef string) const { return Parent::sortedFind(string); }
    inline int sortedAdd(igStringRef string) {
        retainString(string.p);
        return Parent::sortedAdd(string);
    }
};
typedef Gap::Core::igTObjectList<StringRefList> StringRefListList;

extern "C" {
void BaseLibrary_MarkRegistered(void);
igMetaObject *igOptBase_GetPublishedMetaObject(void);
igSmartPointer<igStringRefList> *igSmartPointer_igStringRefList_Construct(igSmartPointer<igStringRefList> *self);
igMetaObject *igMetaObject_GetMeta(void);
/* Copies the field `sourceField` of `source` into `destField` of `dest` when both are of the same metafield class. */
igResult igInterfaced_CopyField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest);
/* Reads `field` of `object` from the entry `key` of a registry section, by the field's type, and logs the value read
 * through `log`. Returns whether the field was set. */
bool igOptBase_ConfigureField(Gap::Core::igRegistry *registry, Gap::Opt::igInterfaced *log, igStringObj *key, int section, Gap::Core::igMetaField *field,
                  Gap::Core::igObject *object);
/* Reads every field of `object` that the registry section names. */
bool igOptBase_ConfigureFields(Gap::Core::igObject *object, Gap::Core::igRegistry *registry, Gap::Opt::igInterfaced *log, int section);
bool igInterfaced_CopyVec4ucField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyVec4fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyVec4dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyVec3ucField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyVec3fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyVec3dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyVec2fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyVec2dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyMatrix44fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyMatrix44dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyUnsignedShortField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyUnsignedLongField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyUnsignedIntField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyUnsignedCharField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyStringField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyShortField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyRawRefField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyObjectRefField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyMemoryRefField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyLongField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyIntField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyFloatField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyEnumField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyDoubleField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyCharField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
bool igInterfaced_CopyBoolField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
}

namespace Gap {
namespace Opt {
bool defaultApplyAnimationDatabase(igAnimationDatabase *animDB, igOptBase *opt);
bool defaultApplySceneInfo(igSceneInfo *sceneInfo, igOptBase *opt);
}
}

/* New instances of the classes core still declares as flat structs; their conversion gives them _instantiateRef. */
static inline MetaObjectList *instantiateMetaObjectList() {
    igTypeWrapper<MetaObjectList> type = igTypeWrapper<MetaObjectList>();
    return (MetaObjectList *)Gap::Core::igMetaObjectList::_instantiateFromPool(0);
}
static inline StringRefList *instantiateStringRefList() {
    igTypeWrapper<StringRefList> type = igTypeWrapper<StringRefList>();
    return (StringRefList *)Gap::Core::igStringRefList::_instantiateFromPool(0);
}
static inline igStringObj *instantiateStringObj() {
    igTypeWrapper<igStringObj> type = igTypeWrapper<igStringObj>();
    return (igStringObj *)igStringObj_Create(0);
}

#endif
