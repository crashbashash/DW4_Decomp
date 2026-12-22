#ifndef DW4_GAME_BESVDELIVER_H
#define DW4_GAME_BESVDELIVER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beSvPlatBaseData.h"
#include "dw4/game/saveResult.h"

namespace Gap {
namespace Bec {
/* An order for the memory card and its result: what to do, on which card, with what data. 68 bytes. */
class beSvDeliver : public igObject {
public:
    beSaveDataDeliver *_gameData;                  /* +8 */
    igSmartPointer<igIntList> _actConnect;         /* +12 */
    int _targetConnect;                            /* +16 */
    int _saveVer;                                  /* +20 */
    API_RESULT _result;                              /* +24 */
    int _operate;                                  /* +28 */
    int _memCapa;                                  /* +32 */
    int _fileCapa;                                 /* +36 */
    char _useMtap;                                 /* +40 */
    char _chgUseMtap;                              /* +41 */
    bool _isMemCapaOK;                             /* +42 */
    bool _isfileCapaOK;                            /* +43 */
    bool _isEndOperat;                             /* +44 */
    char _pad45[3];
    igSmartPointer<igIntList> _freeSizeList;       /* +48 */
    igSmartPointer<igIntList> _freeFileList;       /* +52 */
    igSmartPointer<igIntList> _formatList;         /* +56 */
    igSmartPointer<igIntList> _totalSizeList;      /* +60 */
    igSmartPointer<beSvPlatBaseData> _platformData; /* +64 */
    IG_OBJECT_DEFINE(beSvDeliver)
private:
    static igMetaField *k_actConnect;
public:
    static igMetaField *k_targetConnect;
    static igMetaField *k_saveVer;
    static igMetaField *k_result;
    static igMetaField *k_operate;
    static igMetaField *k_memCapa;
    static igMetaField *k_fileCapa;
    static igMetaField *k_useMtap;
    static igMetaField *k_chgUseMtap;
    static igMetaField *k_isMemCapaOK;
    static igMetaField *k_isfileCapaOK;
    static igMetaField *k_isEndOperat;
    static igMetaField *k_freeSizeList;
    static igMetaField *k_freeFileList;
    static igMetaField *k_formatList;
    static igMetaField *k_totalSizeList;
    static igMetaField *k_gameData;
    static igMetaField *k_platformData;
};
}
}

#endif
