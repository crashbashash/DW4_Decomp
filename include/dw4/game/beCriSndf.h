#ifndef DW4_GAME_BECRISNDF_H
#define DW4_GAME_BECRISNDF_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* 32 bytes */
class beCriSndf : public igObject {
public:
    int _req;                                      /* +8 */
    char _pad12[4];
    long long _seq;                                /* +16 */
    bool _isPlaying;                               /* +24 */
    char _pad25[7];
    IG_OBJECT_DEFINE(beCriSndf)
private:
    static igMetaField *k_req;
public:
    static igMetaField *k_seq;
    static igMetaField *k_isPlaying;
};
}
}

#endif
