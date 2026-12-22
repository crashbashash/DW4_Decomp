#ifndef DW4_AUDIO_IGAUDIOCONTEXT_H
#define DW4_AUDIO_IGAUDIOCONTEXT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"

namespace Gap {
namespace Audio {
/* The sound hardware. 12 bytes. */
class igAudioContext : public igObject {
public:
    bool _immediateMode;                           /* +8 */
    char _pad9[3];
    IG_ABSTRACT_OBJECT_DEFINE(igAudioContext)
private:
    static igMetaField *k_immediateMode;
public:
    virtual void setImmediateMode(int mode) = 0;
    virtual igResult open() = 0;
    virtual void close() = 0;
    virtual void setWindow(igWindow *window) = 0;
};
}
}

#endif
