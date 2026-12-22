#ifndef DW4_GAME_BESVPLATDATAGC_H
#define DW4_GAME_BESVPLATDATAGC_H

#include "dw4/game/beSvPlatBaseData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* What a save needs on the GameCube: banner, icon and comment. 140 bytes. */
class beSvPlatDataGC : public beSvPlatBaseData {
public:
    int _dataOffSet[2];                            /* +24 */
    char *_banTplData;                             /* +32 */
    char *_iconTplData;                            /* +36 */
    char _comment[64];                             /* +40 */
    igStringRef _fileName;                         /* +104 */
    int _imageSize;                                /* +108 */
    int _bannerType;                               /* +112 */
    int _iconType;                                 /* +116 */
    int _iconKaz;                                  /* +120 */
    int _iconSpeed;                                /* +124 */
    int _iconLoopType;                             /* +128 */
    int _banTplSize;                               /* +132 */
    int _iconTplSize;                              /* +136 */
    IG_OBJECT_DEFINE(beSvPlatDataGC)
private:
    static igMetaField *k_connectMax;
public:
    static igMetaField *k_fileName;
    static igMetaField *k_imageSize;
    static igMetaField *k_dataOffSet;
    static igMetaField *k_bannerType;
    static igMetaField *k_iconType;
    static igMetaField *k_iconKaz;
    static igMetaField *k_iconSpeed;
    static igMetaField *k_iconLoopType;
    static igMetaField *k_banTplSize;
    static igMetaField *k_banTplData;
    static igMetaField *k_iconTplSize;
    static igMetaField *k_iconTplData;
    static igMetaField *k_comment;
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
};
}
}

#endif
