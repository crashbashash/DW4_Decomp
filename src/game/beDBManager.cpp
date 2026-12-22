#include "dw4/support/reflected.h"
#include "dw4/core/igTDataList.h"
#include "dw4/game/beDataBase.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/support/emptyString.h"

// clang-format off
namespace Gap {
namespace Bec {

/* The entry `name` as an object of its class, null when the list has none. The caller knows the class: it is not checked. */
beDataObjInt *beDataObjList::searchInt(const char *name) const
{
    return (beDataObjInt *)search((igStringMetaField *)igNamedObject::k_name, name);
}

beDataObjIntList *beDataObjList::searchIntList(const char *name) const
{
    return (beDataObjIntList *)search((igStringMetaField *)igNamedObject::k_name, name);
}

beDataObjBool *beDataObjList::searchBool(const char *name) const
{
    return (beDataObjBool *)search((igStringMetaField *)igNamedObject::k_name, name);
}

beDataObjBoolList *beDataObjList::searchBoolList(const char *name) const
{
    return (beDataObjBoolList *)search((igStringMetaField *)igNamedObject::k_name, name);
}

beDataObjString *beDataObjList::searchString(const char *name) const
{
    return (beDataObjString *)search((igStringMetaField *)igNamedObject::k_name, name);
}

beDataObjStringList *beDataObjList::searchStringList(const char *name) const
{
    return (beDataObjStringList *)search((igStringMetaField *)igNamedObject::k_name, name);
}

beDataObjObjectList *beDataObjList::searchObjectList(const char *name) const
{
    return (beDataObjObjectList *)search((igStringMetaField *)igNamedObject::k_name, name);
}

beDataObjFloatList *beDataObjList::searchFloatList(const char *name) const
{
    return (beDataObjFloatList *)search((igStringMetaField *)igNamedObject::k_name, name);
}
}
}

/* A beDataBase is a table of
 * records (rows). Its cells are split by type into six data lists (char, short, int, float, bool,
 * string); each data list is paired with an "offset list" that names the table's columns for that
 * type. A cell of record R and column C is stored row-major at index (columnCount * R + C) of the
 * matching data list (the Junk Shop table is 9 rows x 36 columns; the enemy
 * table keys MODEL, HPMAX, ... by column name). */

/* findRecordValueIndex: the key has no column. */
#define BEDATABASE_NO_INDEX (-1)
namespace Gap {
namespace Bec {

/* Flat index of the cell for (record, key) in the data list that pairs with the offset list
 * `columns`. The key is resolved to a column name through igObjectList::search, then located
 * among the list entries; the result is columnCount * record + columnPosition, or -1 when the list
 * has no columns or does not contain the key. */
int beDataBase::findRecordValueIndex(int record, const char *key, igNamedObjectList *columns) {
    int columnCount = columns->getCount();

    if (!columnCount) {
        return -1;
    }
    igNamedObject *found = columns->search((igStringMetaField *)igNamedObject::k_name, key);
    if (!found) {
        return -1;
    }
    int column = columns->find(found, 0);
    return column + columnCount * record;
}

/* Integer cell for (record, key). Tries the char, short and int columns in turn (sign-extending
 * each) and yields 0 when the key is in none. */
int beDataBase::getRecordInt(int record, const char *key) {
    int result;
    int index =
        findRecordValueIndex(record, key, _charOffsetList);
    if (index != BEDATABASE_NO_INDEX)
        return *(signed char *)(((igDataList *)_charData.p)->_data + index);
    index =
        findRecordValueIndex(record, key, _shortOffsetList);
    if (index != BEDATABASE_NO_INDEX)
        return *(short *)(((igDataList *)_shortData.p)->_data + index * 2);
    index =
        findRecordValueIndex(record, key, _intOffsetList);
    if (index != BEDATABASE_NO_INDEX)
        result = *(int *)(((igDataList *)_intData.p)->_data + index * 4);
    else
        result = 0;

    return result;
}

/* Boolean cell (one byte) for (record, key). The index is used unchecked, as in retail, so the key
 * must name a bool column. */
bool beDataBase::getRecordBool(int record, const char *key) {
    int index = findRecordValueIndex(record, key,
                                                     _boolOffsetList);
    return _boolData->get(index);
}

/* string cell for (record, key): the characters of the stored Gap::Core::igStringObj, or an empty string when
 * the cell is null. */
char *beDataBase::getRecordString(int record, const char *key) {
    int index = findRecordValueIndex(record, key,
                                                     _stringOffsetList);
    char *text = ((igStringObj *)*(int *)(((igDataList *)_stringData.p)->_data + index * 4))->_buffer;
    return text ? text : emptyString;
}

/* Number of records, i.e. data-list length divided by column count, taken from the first populated
 * type in the order string, char, short, int, float, bool; 0 when the table has no columns. */
int beDataBase::getRecordCount() {
    int columns;
    columns = ((igDataList *)_stringOffsetList.p)->_count;
    if (columns)
        return ((igDataList *)_stringData.p)->_count / columns;
    columns = ((igDataList *)_charOffsetList.p)->_count;
    if (columns)
        return ((igDataList *)_charData.p)->_count / columns;
    columns = ((igDataList *)_shortOffsetList.p)->_count;
    if (columns)
        return ((igDataList *)_shortData.p)->_count / columns;
    columns = ((igDataList *)_intOffsetList.p)->_count;
    if (columns)
        return ((igDataList *)_intData.p)->_count / columns;
    columns = ((igDataList *)_floatOffsetList.p)->_count;
    if (columns)
        return ((igDataList *)_floatData.p)->_count / columns;
    columns = ((igDataList *)_boolOffsetList.p)->_count;
    if (columns)
        return ((igDataList *)_boolData.p)->_count / columns;
    return 0;
}
}
}

#undef BEDATABASE_NO_INDEX

namespace Gap {
namespace Bec {

void beDBManager::prepare()
{
}

igMetaObject *beDBManager::getInfoMeta()
{
    return beDBManagerInfo::getClassMeta();
}

void beDBManager::onAddRam(beBaseInfoRam *ram)
{
    _messenger->registerReceiverFromInfo(ram, "DATABASE");
}

void beDBManager::updateRam(beBaseInfoRam *p1Arg)
{
    _insight->unschedule(this);
}

bool beDBManager::onMessageText(beBaseInfoRam *ram, const char *message) {
    beDBManagerInfo *info = (beDBManagerInfo *)ram->_parentInfo;
    switch (_messenger->resolveEnumValue(getMsgActionMetaEnum(), message)) {
    case GETDATABASE:
        _messenger->appendObject(info->_dataBase);
        return true;
    default:
        return false;
    }
}
}
}
