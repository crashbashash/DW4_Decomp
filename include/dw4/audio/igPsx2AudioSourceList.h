#ifndef DW4_AUDIO_IGPSX2AUDIOSOURCELIST_H
#define DW4_AUDIO_IGPSX2AUDIOSOURCELIST_H

#include "dw4/core/igTDataNoOperatorList.h"
#include "dw4/audio/igPsx2AudioSource.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Audio {
/* 20 bytes */
class igPsx2AudioSourceList : public Core::igTDataNoOperatorList<igPsx2AudioSource> {
public:
    IG_OBJECT_DEFINE(igPsx2AudioSourceList)
};
}
}

#endif
