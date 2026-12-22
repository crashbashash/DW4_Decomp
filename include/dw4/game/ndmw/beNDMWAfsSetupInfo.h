#ifndef DW4_GAME_NDMW_BENDMWAFSSETUPINFO_H
#define DW4_GAME_NDMW_BENDMWAFSSETUPINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/audio/igAdxAfsFileList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWAfsSetupDataList.h"

namespace Gap {
namespace Bec {
/* 28 bytes */
class beNDMWAfsSetupInfo : public igInfo {
public:
    igSmartPointer<igAdxAfsFileList> _insideFiles; /* +20 */
    igSmartPointer<beNDMWAfsSetupDataList> _dataList; /* +24 */
    IG_OBJECT_DEFINE(beNDMWAfsSetupInfo)
private:
    static igMetaField *k_insideFiles;
public:
    static igMetaField *k_dataList;
};
}
}

#endif
