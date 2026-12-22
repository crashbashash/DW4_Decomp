#ifndef DW4_GAME_BEDATABASE_H
#define DW4_GAME_BEDATABASE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igCharList.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igShortList.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* A table of records with named columns, such as the enemies with their names and hit points. 56 bytes. */
class beDataBase : public igObject {
public:
    igSmartPointer<igNamedObjectList> _charOffsetList; /* +8 */
    igSmartPointer<igCharList> _charData;          /* +12 */
    igSmartPointer<igNamedObjectList> _shortOffsetList; /* +16 */
    igSmartPointer<igShortList> _shortData;        /* +20 */
    igSmartPointer<igNamedObjectList> _intOffsetList; /* +24 */
    igSmartPointer<igIntList> _intData;            /* +28 */
    igSmartPointer<igNamedObjectList> _floatOffsetList; /* +32 */
    igSmartPointer<igFloatList> _floatData;        /* +36 */
    igSmartPointer<igNamedObjectList> _boolOffsetList; /* +40 */
    igSmartPointer<igBoolList> _boolData;          /* +44 */
    igSmartPointer<igNamedObjectList> _stringOffsetList; /* +48 */
    igSmartPointer<igNamedObjectList> _stringData; /* +52 */
    IG_OBJECT_DEFINE(beDataBase)
private:
    static igMetaField *k_charOffsetList;
public:
    static igMetaField *k_charData;
    static igMetaField *k_shortOffsetList;
    static igMetaField *k_shortData;
    static igMetaField *k_intOffsetList;
    static igMetaField *k_intData;
    static igMetaField *k_floatOffsetList;
    static igMetaField *k_floatData;
    static igMetaField *k_boolOffsetList;
    static igMetaField *k_boolData;
    static igMetaField *k_stringOffsetList;
    static igMetaField *k_stringData;
    const char *getRecordString(int record, const char *key);
    int findRecordValueIndex(int record, const char *key, igNamedObjectList *columns);
    int getRecordCount();
    int getRecordInt(int record, const char *key);
    bool getRecordBool(int record, const char *key);
};
}
}

#endif
