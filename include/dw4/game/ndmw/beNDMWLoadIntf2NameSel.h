#ifndef DW4_GAME_NDMW_BENDMWLOADINTF2NAMESEL_H
#define DW4_GAME_NDMW_BENDMWLOADINTF2NAMESEL_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Screen: enter a name, letter by letter. 288 bytes. */
class beNDMWLoadIntf2NameSel : public beBaseInfoData {
public:
    struct LetterCursor { int tatePoint; int yokoPoint; int yokoCurPos; };
    beMessenger *_messenger;                       /* +16 */
    bePadManager *_padManager;                     /* +20 */
    beNDMWLoadIntf2ComMdlCtrl *_comMdlCtrl;        /* +24 */
    beNDMWLoadIntf2TextOrder *_textOrder;          /* +28 */
    int _ramNo;                                    /* +32 */
    int _selDataNo;                                /* +36 */
    int _langID;                                   /* +40 */
    int _tateMax;                                  /* +44 */
    int _tateMin;                                  /* +48 */
    int _tatePoint;                                /* +52 */
    int _yokoPoint;                                /* +56 */
    int _yokoCurPos;                               /* +60 */
    int _oldPadData;                               /* +64 */
    int _nameMojiMax;                              /* +68 */
    int _nameCurPos;                               /* +72 */
    bool _isEnd;                                   /* +76 */
    bool _isMakeName;                              /* +77 */
    bool _isQuestion;                              /* +78 */
    bool _isAnswer;                                /* +79 */
    bool _isNameOK;                                /* +80 */
    bool _isSideCur;                               /* +81 */
    char _pad82[2];
    int _st0;                                      /* +84 */
    int _st1;                                      /* +88 */
    int _st2;                                      /* +92 */
    int _st3;                                      /* +96 */
    char _pad100[4];
    LetterCursor _enteredAt[8];                    /* +104 */
    int _letterState[9];                           /* +200 */
    unsigned short _name[9];                       /* +236 */
    unsigned char _unusedFlags[6];                 /* +254 */
    char _pad260[28];
    IG_OBJECT_DEFINE(beNDMWLoadIntf2NameSel)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_messenger;
    static igMetaField *k_padManager;
    static igMetaField *k_comMdlCtrl;
    static igMetaField *k_textOrder;
    static igMetaField *k_ramNo;
    static igMetaField *k_selDataNo;
    static igMetaField *k_langID;
    static igMetaField *k_tateMax;
    static igMetaField *k_tateMin;
    static igMetaField *k_tatePoint;
    static igMetaField *k_yokoPoint;
    static igMetaField *k_yokoCurPos;
    static igMetaField *k_oldPadData;
    static igMetaField *k_nameMojiMax;
    static igMetaField *k_nameCurPos;
    static igMetaField *k_isEnd;
    static igMetaField *k_isMakeName;
    static igMetaField *k_isQuestion;
    static igMetaField *k_isAnswer;
    static igMetaField *k_isNameOK;
    static igMetaField *k_isSideCur;
    static igMetaField *k_st0;
    static igMetaField *k_st1;
    static igMetaField *k_st2;
    static igMetaField *k_st3;
    void init(bool resetName);
    void drawRowLetters(int clear);
    void drawColumnLetters(int clear);
    void drawEnteredName(int clear);
    void setAnswer(bool isNameOK);
    bool update(bool usePad);
};
}
}

#endif
