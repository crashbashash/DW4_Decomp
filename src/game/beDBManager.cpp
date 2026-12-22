#include "dw4/game/beDBManager.h"
#include "dw4/game/beDBManagerInfo.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beMessenger.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igNamedObject.h"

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

/* A beDataBase is a table of records (rows). Its cells are split by type into six data lists (char, short, int, float,
 * bool, string), each with a list that names the columns of that type. The cell of record R and column C lies at
 * columnCount * R + C of its data list (the Junk Shop's table is 9 rows of 36 columns; the enemy table names its
 * columns MODEL, HPMAX, ...). */

/* Index of the cell for (record, key) in the data list whose columns `columns` names: columnCount * record +
 * column, or -1 when the list has no columns or none of that name. */
int beDataBase::findRecordValueIndex(int record, const char *key, igNamedObjectList *columns) {
    int columnCount = columns->getCount();
    if (columnCount == 0) return -1;
    igNamedObject *name = columns->search((igStringMetaField *)igNamedObject::k_name, key);
    if (name == 0) return -1;
    int column = columns->find(name, 0);
    return column + columnCount * record;
}

/* Integer cell for (record, key): the char, short and int columns in turn, 0 when the key is in none. */
int beDataBase::getRecordInt(int record, const char *key) {
    int index = findRecordValueIndex(record, key, _charOffsetList);
    if (index != -1) return _charData->get(index);
    index = findRecordValueIndex(record, key, _shortOffsetList);
    if (index != -1) return _shortData->get(index);
    index = findRecordValueIndex(record, key, _intOffsetList);
    if (index != -1) return _intData->get(index);
    return 0;
}

/* Bool cell for (record, key). The index is used unchecked, as in retail, so the key must name a bool column. */
bool beDataBase::getRecordBool(int record, const char *key) {
    int index = findRecordValueIndex(record, key, _boolOffsetList);
    return _boolData->get(index);
}

/* The text of the string cell for (record, key), unchecked in the same way. */
const char *beDataBase::getRecordString(int record, const char *key) {
    int index = findRecordValueIndex(record, key, _stringOffsetList);
    return _stringData->get(index)->getName();
}

/* Number of records: the cells of the first type that has columns, divided by the number of those columns. */
int beDataBase::getRecordCount() {
    int columns = _stringOffsetList->getCount();
    if (columns != 0) return _stringData->getCount() / columns;
    columns = _charOffsetList->getCount();
    if (columns != 0) return _charData->getCount() / columns;
    columns = _shortOffsetList->getCount();
    if (columns != 0) return _shortData->getCount() / columns;
    columns = _intOffsetList->getCount();
    if (columns != 0) return _intData->getCount() / columns;
    columns = _floatOffsetList->getCount();
    if (columns != 0) return _floatData->getCount() / columns;
    columns = _boolOffsetList->getCount();
    if (columns != 0) return _boolData->getCount() / columns;
    return 0;
}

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

/* A table only answers messages. So the manager gives back its turn in every frame, which it gets with each info, the first time it
 * comes. */
void beDBManager::updateRam(beBaseInfoRam *ram)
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
