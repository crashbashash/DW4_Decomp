#ifndef DW4_GAME_NDMW_BENDMWPANELOBJECT_H
#define DW4_GAME_NDMW_BENDMWPANELOBJECT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRefList.h"
#include "dw4/game/beDataObjList.h"

class igVec3f;

namespace Gap {
namespace Bec {
/* One of a player's quick lists in the lower part of the screen, opened without stopping the game. 60 bytes. */
class beNDMWPanelObject : public igObject {
public:
    beBaseInfoManager *_manager;                   /* +8 */
    beMessenger *_messenger;                       /* +12 */
    int _page;                                     /* +16 */
    int _playerNo;                                 /* +20 */
    int _cursor;                                   /* +24 */
    int _offset;                                   /* +28 */
    int _lineMode;                                 /* +32 */
    igSmartPointer<beDataObjList> _playerDataList; /* +36 */
    bool _isNoGateDisk;                            /* +40 */
    bool _isNoHealing;                             /* +41 */
    bool _isNoParaUp;                              /* +42 */
    bool _isNoCureling;                            /* +43 */
    igSmartPointer<igStringRefList> _textSetList;  /* +44 */
    igSmartPointer<igIntList> _textColorList;      /* +48 */
    int _listKazu;                                 /* +52 */
    bool _isEmg;                                   /* +56 */
    char _pad57[3];
    IG_ABSTRACT_OBJECT_DEFINE(beNDMWPanelObject)
    static igMetaField *k_manager;
    static igMetaField *k_messenger;
    static igMetaField *k_page;
    static igMetaField *k_playerNo;
    static igMetaField *k_cursor;
    static igMetaField *k_offset;
    static igMetaField *k_lineMode;
    static igMetaField *k_playerDataList;
    static igMetaField *k_isNoGateDisk;
    static igMetaField *k_isNoHealing;
    static igMetaField *k_isNoParaUp;
    static igMetaField *k_isNoCureling;
    static igMetaField *k_textSetList;
    static igMetaField *k_textColorList;
    static igMetaField *k_listKazu;
    static igMetaField *k_isEmg;
    virtual void clean() = 0;
    virtual void refresh() = 0;
    virtual void fire(const char **label, long long *wait) = 0;
    inline void setTextSetList(igStringRefList *list) { _textSetList = list; }
    inline void setTextColorList(igIntList *list) { _textColorList = list; }
    void setCellText(int group, int cell, const char *text, int color);
    void getBasePosition(igVec3f *position);
    void sendModelCommand(const char *model, const char *message, const igVec3f *position, const char *sequence);
    void open(bool generate, bool silent);
    void close();
    void moveCursorUp();
    void moveCursorDown();
};
}
}

#endif
