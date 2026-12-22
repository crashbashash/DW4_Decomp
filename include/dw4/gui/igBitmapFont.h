#ifndef DW4_IGBITMAPFONT_H
#define DW4_IGBITMAPFONT_H

struct igMetaObject;

#ifdef __cplusplus
#include "dw4/maths/igVec2f.h"

/* One character of a bitmap font (Alchemy's igGui/igBitmapFont.h). */
class igCharMetrics {
public:
    unsigned short charNumber;
    float step;
    igVec2f offset;
    igVec2f size;
    igVec2f texCoordMin;
    igVec2f texCoordMax;
};

extern "C" {
#endif



#ifdef __cplusplus
}
#endif

#endif
