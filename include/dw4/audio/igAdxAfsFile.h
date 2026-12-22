#ifndef DW4_AUDIO_IGADXAFSFILE_H
#define DW4_AUDIO_IGADXAFSFILE_H

#include "dw4/lua/igFileName.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
/* Where a file lies in the AFS archives: the archive's number and its own. 20 bytes. */
class igAdxAfsFile : public igFileName {
public:
    short _ptNumber;                               /* +16 */
    short _fileNumber;                             /* +18 */
    IG_OBJECT_DEFINE(igAdxAfsFile)
private:
    static igMetaField *k_ptNumber;
public:
    static igMetaField *k_fileNumber;
    void getPath(char *path);
};
}

#endif
