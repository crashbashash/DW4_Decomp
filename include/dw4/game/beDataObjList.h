#ifndef DW4_GAME_BEDATAOBJLIST_H
#define DW4_GAME_BEDATAOBJLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beDataObjList : public Core::igTObjectList<igNamedObject> {
public:
    IG_OBJECT_DEFINE(beDataObjList)
    beDataObjInt *searchInt(const char *name) const;
    beDataObjIntList *searchIntList(const char *name) const;
    beDataObjBool *searchBool(const char *name) const;
    beDataObjBoolList *searchBoolList(const char *name) const;
    beDataObjString *searchString(const char *name) const;
    beDataObjStringList *searchStringList(const char *name) const;
    beDataObjObjectList *searchObjectList(const char *name) const;
    beDataObjFloatList *searchFloatList(const char *name) const;
};
}
}

#endif
