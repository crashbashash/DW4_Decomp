#ifndef DW4_GAME_NDMW_BENDMWAFSSETUPDATA_H
#define DW4_GAME_NDMW_BENDMWAFSSETUPDATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* One archive: its name and how many files are in it. 16 bytes. */
class beNDMWAfsSetupData : public igNamedObject {
public:
    int _fileCount;                                /* +12 */
    IG_OBJECT_DEFINE(beNDMWAfsSetupData)
private:
    static igMetaField *k_fileCount;
};
}
}

#endif
