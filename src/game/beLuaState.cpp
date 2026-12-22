#include "dw4/audio/igAdxFile.h"
#include "dw4/game/beFileChkObj.h"
#include "dw4/game/beLuaState.h"
#include "dw4/core/igMemory.h"
#include "dw4/game/beMemoryPool.h"
#pragma push
#pragma readonly_strings on

namespace Gap {
namespace Bec {

void beLuaState::userRelease() {
    if (_lp != 0) {
        Gap::Core::igMemory::igFreeToPool(_lp, userPool(this));
    }
    igLuaState::userRelease();
}

int beLuaState::runString(const char *script)
{
    return igLuaState::runString(script);
}

/* Reads the script through the ADX file system into _lp and runs it up to its "[EOF]" mark: 2 when there
 * is no such file, -1 when it cannot be read or has no mark. */
int beLuaState::runFile(const char *fileName) {
    igSmartPointer<beFileChkObj> checker = beFileChkObj::_instantiateRefFromPool(userPool(this));
    if (!checker->fileExists(fileName)) {
        return 2;
    }
    igSmartPointer<igAdxFile> file = igAdxFile::_instantiateRefFromPool(userPool(this));
    if (file->fopen(fileName, "rb") == 0) {
        return -1;
    }
    int fileSize = file->getFileSize();
    if (_lp != 0) {
        Gap::Core::igMemory::igFreeToPool(_lp, userPool(this));
    }
    _lp = (char *)Gap::Core::igMemory::igMallocAlignedFromPool(fileSize, 0x40, userPool(this));
    if (_lp == 0) {
        file->fclose();
        return -1;
    }
    file->setUseBuffer(0);
    file->setUseAsync(0);
    file->fread(_lp, 1, fileSize);
    file->waitForReadEnd();
    file->setUseBuffer(1);
    file->setUseAsync(1);
    file->fclose();
    char *buffer = _lp;
    bool found = false;
    int length = 0;
    for (; length < fileSize; length++) {
        char *p = buffer + length;
        if (p[0] == '[' && p[1] == 'E' && p[2] == 'O' && p[3] == 'F' && p[4] == ']') {
            found = true;
            p[0] = '0'; /* A bug of the original: '\0' was meant; the length passed below saves it. */
            break;
        }
    }
    if (!found) {
        return -1;
    }
    return igLuaState::runBuffer(buffer, length, fileName);
}

int beLuaState::runBuffer(const char *buf, unsigned int size, const char *name)
{
    return igLuaState::runBuffer(buf, size, name);
}
}
}

#pragma pop
