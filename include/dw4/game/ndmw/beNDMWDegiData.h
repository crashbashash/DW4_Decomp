#ifndef DW4_GAME_NDMW_BENDMWDEGIDATA_H
#define DW4_GAME_NDMW_BENDMWDEGIDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* A player's save area: whose Digimon it is, the values the load screen shows, and the character itself. 76 bytes. */
class beNDMWDegiData : public igObject {
public:
    unsigned short _dmNameUni[10];                 /* +8 */
    char *_data;                                   /* +28 */
    igInsightCore *_insight;                       /* +32 */
    int _dataSize;                                 /* +36 */
    bool _isUse;                                   /* +40 */
    char _pad41[3];
    int _id;                                       /* +44 */
    igStringRef _dmkind;                           /* +48 */
    igStringRef _dmName;                           /* +52 */
    int _lv;                                       /* +56 */
    int _hp;                                       /* +60 */
    int _maxHp;                                    /* +64 */
    int _mp;                                       /* +68 */
    int _maxMp;                                    /* +72 */
    IG_OBJECT_DEFINE(beNDMWDegiData)
private:
    static igMetaField *k_insight;
public:
    static igMetaField *k_isUse;
    static igMetaField *k_id;
    static igMetaField *k_dmkind;
    static igMetaField *k_dmName;
    static igMetaField *k_dmNameUni;
    static igMetaField *k_lv;
    static igMetaField *k_hp;
    static igMetaField *k_maxHp;
    static igMetaField *k_mp;
    static igMetaField *k_maxMp;
    static igMetaField *k_dataSize;
    static igMetaField *k_data;
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    void copyFrom(beNDMWDegiData *src);
    void updateFieldsFromData();
    void loadFromBuffer(const char *buffer);
    void loadFromProperties(beDataObjList *player);
    igSmartPointer<igObject> createItem(int id);
    void storeToProperties(beDataObjList *player, beFont *font);
};
}
}

#endif
