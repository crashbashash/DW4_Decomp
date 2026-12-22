#ifndef DW4_AUDIO_IGADXAFSFILELIST_H
#define DW4_AUDIO_IGADXAFSFILELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/audio/igAdxAfsFile.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
/* 20 bytes */
class igAdxAfsFileList : public Core::igTObjectList<igAdxAfsFile> {
public:
    IG_OBJECT_DEFINE(igAdxAfsFileList)
};
}

#endif
