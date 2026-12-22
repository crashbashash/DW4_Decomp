#ifndef DW4_GAME_BESVPLATDATAPS2_H
#define DW4_GAME_BESVPLATDATAPS2_H

#include "dw4/game/beSvPlatBaseData.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* What a save needs on the PlayStation 2: the folder's name, and title, colours and icons for the console's
 * browser. 216 bytes. */
class beSvPlatDataPS2 : public beSvPlatBaseData {
public:
    igStringRef _dirName;                          /* +24 */
    igStringRef _title;                            /* +28 */
    unsigned short _offsLF;                        /* +32 */
    char _pad34[2];
    unsigned int _transRate;                       /* +36 */
    short _bgColor0[4];                            /* +40 */
    short _bgColor1[4];                            /* +48 */
    short _bgColor2[4];                            /* +56 */
    short _bgColor3[4];                            /* +64 */
    float _lightDir0[4];                           /* +72 */
    float _lightDir1[4];                           /* +88 */
    float _lightDir2[4];                           /* +104 */
    float _lightColor0[4];                         /* +120 */
    float _lightColor1[4];                         /* +136 */
    float _lightColor2[4];                         /* +152 */
    float _ambient[4];                             /* +168 */
    igStringRef _fnameIcon0;                       /* +184 */
    igStringRef _fnameIcon1;                       /* +188 */
    igStringRef _fnameIcon2;                       /* +192 */
    int _dataOffSet[2];                            /* +196 */
    unsigned int _saveDataSize;                    /* +204 */
    int _iconCount;                                /* +208 */
    igSmartPointer<igObjectList> _image;           /* +212 */
    IG_OBJECT_DEFINE(beSvPlatDataPS2)
private:
    static igMetaField *k_connectMax;
public:
    static igMetaField *k_dirName;
    static igMetaField *k_title;
    static igMetaField *k_offsLF;
    static igMetaField *k_transRate;
    static igMetaField *k_bgColor0;
    static igMetaField *k_bgColor1;
    static igMetaField *k_bgColor2;
    static igMetaField *k_bgColor3;
    static igMetaField *k_lightDir0;
    static igMetaField *k_lightDir1;
    static igMetaField *k_lightDir2;
    static igMetaField *k_lightColor0;
    static igMetaField *k_lightColor1;
    static igMetaField *k_lightColor2;
    static igMetaField *k_ambient;
    static igMetaField *k_fnameIcon0;
    static igMetaField *k_fnameIcon1;
    static igMetaField *k_fnameIcon2;
    static igMetaField *k_saveDataSize;
    static igMetaField *k_dataOffSet;
    static igMetaField *k_iconCount;
    static igMetaField *k_image;
};
}
}

#endif
