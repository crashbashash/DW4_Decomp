#ifndef DW4_GAME_BESVPLATDATAXBOX_H
#define DW4_GAME_BESVPLATDATAXBOX_H

#include "dw4/game/beSvPlatBaseData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beXboxImage24k.h"

namespace Gap {
namespace Bec {
/* What a save needs on the Xbox: its image, its size and two offsets of its data. 44 bytes. */
class beSvPlatDataXbox : public beSvPlatBaseData {
public:
    int _dataOffSet[2];                            /* +24 */
    int _imageSize;                                /* +32 */
    igSmartPointer<beXboxImage24k> _image;         /* +36 */
    unsigned int _saveDataSize;                    /* +40 */
    IG_OBJECT_DEFINE(beSvPlatDataXbox)
private:
    static igMetaField *k_connectMax;
public:
    static igMetaField *k_imageSize;
    static igMetaField *k_image;
    static igMetaField *k_saveDataSize;
    static igMetaField *k_dataOffSet;
};
}
}

#endif
