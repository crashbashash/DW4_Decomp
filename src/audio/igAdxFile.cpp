#include "dw4/audio/igAdxAfsFileList.h"
#include "dw4/audio/igAdxFile.h"
#include "dw4/core/igNonRefCountedThreadList.h"
#include "dw4/core/igThreadManager.h"
#include <string.h>
#include "dw4/audio/igAdx.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igOutput.h"
#include "dw4/core/igResult.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/sndf.h"

namespace Gap {

/* a buffer begins on a cache line */
enum { kBufferAlign = 64 };

void igAdxFile::staticInitialize()
{
}

void igAdxFile::staticFinalize()
{
}

void igAdxFile::userAllocateFields(bool allocatePersistentFields)
{
    igObject::userAllocateFields(allocatePersistentFields);
}

void igAdxFile::userResetFields(bool resetPersistent)
{
    igObject::userResetFields(resetPersistent);
    _pBufferPtr = _pBuffer;
    _bBufferFilled = false;
    _iBufferPos = 0;
    _adxf = 0;
}

void igAdxFile::userInstantiate(bool fromPersistentObject)
{
    igObject::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
    _pBuffer = (char *)Core::igMemory::igMallocAlignedFromPool(_iBufferSize, kBufferAlign, getMemoryPool());
    /* matching construct: the failed-allocation return folds into the epilogue, leaving the reload of
       _pBuffer; the GameCube build keeps the same compare with no branch after it */
    if (_pBuffer == 0) {
        return;
    }
}

void igAdxFile::userDeallocateFields()
{
    if (_pBuffer != 0) {
        Core::igMemory::igFreeToPool(_pBuffer, getMemoryPool());
        _pBufferPtr = 0;
    }
    if (_pTmpBuffer != 0) {
        Core::igMemory::igFreeToPool(_pTmpBuffer, getMemoryPool());
    }
}

/* The number of objects is asked for and not used, as in igAdx. */
void igAdxFile::userRelease()
{
    getMeta()->getInstanceCount(true);
    igObject::userRelease();
}

int igAdxFile::getReadStatus()
{
    return ADXF_GetStat(_adxf);
}

int igAdxFile::waitForReadEnd()
{
    while (getReadStatus() != ADXF_STAT_READEND) {
        if (_bUseAsync && _bUseAlchemyAsync) {
            igThreadManager::getThreadManager()->_threadList->get(0)->internalSleep(_lSleepTime);
        } else {
            igAdx::execVsync();
        }
        igAdx::execServer(0);
    }
    return ADXF_STAT_READEND;
}

void igAdxFile::setUseBuffer(bool useBuffer)
{
    _bUseBuffer = useBuffer;
}

void igAdxFile::setUseAsync(bool useAsync)
{
    _bUseAsync = useAsync;
}

igResult igAdxFile::open(OpenMode mode)
{
    char fileName[256];

    if (!g_adxIopReady) {
        return g_resultFailure;
    }
    if (_bIsOpen) {
        return g_resultSuccess;
    }
    if (mode == kDefaultOpenMode) {
        mode = _openMode;
    }
    int index;
    switch (mode) {
    case kRead:
        IG_REPORT_ALWAYS(INFO, ("Only binary read mode is supported for an igAdxFile file (\"%s\")",
                                 _fileName.p));
        goto open;
    case kWrite:
    case kAppend:
    case kReadWrite:
    case kWriteBinary:
    case kAppendBinary:
        IG_REPORT_ALWAYS(INFO, ("Only file reading is supported for an igAdxFile file (\"%s\")",
                                 _fileName.p));
        return g_resultFailure;
    default:
        IG_REPORT_ALWAYS(INFO, ("Unrecognized file open mode"));
        return g_resultFailure;
    case kReadBinary:
    open:
        index = igAdx::findAfsFile(_fileName.p);
        if (index != -1) {
            igAdxAfsFile *entry = g_adxAfsFileList->get(index);
            _adxf = ADXF_OpenAfs(entry->_ptNumber, entry->_fileNumber);
        } else {
            strcpy(fileName, _fileName.p);
            _adxf = ADXF_Open(fileName, 0);
        }
        if (_adxf == 0) {
            return g_resultFailure;
        }
        _bIsOpen = true;
        return g_resultSuccess;
    }
}

void igAdxFile::close()
{
    _bBufferFilled = false;
    _iBufferPos = 0;
    if (_adxf != 0) {
        ADXF_Close(_adxf);
    }
}

igFile *igAdxFile::fopen(const char *fileName, const char *mode)
{
    setFileName(fileName);
    bool opened;
    if (strcmp(mode, "rb") == 0) {
        opened = open(kReadBinary) == g_resultSuccess;
    } else if (strcmp(mode, "r") == 0) {
        opened = open(kRead) == g_resultSuccess;
    } else {
        return 0;
    }
    return opened ? this : 0;
}

void igAdxFile::fclose()
{
    ADXF_Close(_adxf);
}

/* Reads `count` things of `size` bytes and says that all came, even at the end of the file; 0 only when there is no
 * memory for the second buffer. Without a buffer the sectors go straight to `ptr`: the part of a sector counts as a
 * whole one, so there has to be room. With one, a request the buffer still holds is copied from it. For a larger one
 * the second buffer is filled, the rest of the first is copied, the two change places and the copy goes on from the
 * new one, again and again until all is there.
 *
 * A bug of the original: `remaining` is right for the first of these rounds only.
 * 1. A request that needs a third buffer gets a whole one in the last round, past the end of `ptr`.
 * 2. After a request that went on into the second buffer and ended exactly with it, the next one skips a whole buffer
 *    of the file.
 * 3. If one byte of the buffer is left, the next request leaves it out and comes out wrong. */
int igAdxFile::fread(void *ptr, int size, int count)
{
    char *dest = (char *)ptr;

    int total = size * count;
    int sectors;
    int position; /* in the file, in sectors */
    if (!_bUseBuffer) {
        sectors = total / _iSectorSize;
        if (total % _iSectorSize != 0) {
            sectors += 1;
        }
        /* not past the end of the file */
        position = ADXF_Tell(_adxf);
        if (position < ADXF_GetFsizeSct(_adxf)) {
            position = sectors + ADXF_Tell(_adxf);
            if (ADXF_GetFsizeSct(_adxf) < position) {
                sectors = ADXF_GetFsizeSct(_adxf) - ADXF_Tell(_adxf);
            }
            ADXF_ReadNw(_adxf, sectors, dest);
        }
        if (!_bUseAsync || _bUseAlchemyAsync) {
            waitForReadEnd();
        }
        return count;
    }
    /* the first request, or the first after a seek; a buffer that is used up does not come here, since the test below that would
     * clear the flag is never true */
    if (!_bBufferFilled) {
        sectors = _iBufferSize / _iSectorSize;
        position = ADXF_Tell(_adxf);
        if (position < ADXF_GetFsizeSct(_adxf)) {
            position = sectors + ADXF_Tell(_adxf);
            if (ADXF_GetFsizeSct(_adxf) < position) {
                sectors = ADXF_GetFsizeSct(_adxf) - ADXF_Tell(_adxf);
            }
            ADXF_ReadNw(_adxf, sectors, _pBuffer);
        }
        if (!_bUseAsync || _bUseAlchemyAsync) {
            waitForReadEnd();
        }
        _iBufferPos = 0;
        _bBufferFilled = true;
    }
    int remaining = _iBufferSize - _iBufferPos; /* in the buffer; in the loop below, what is copied next */
    if (total < remaining) {
        _pBufferPtr = _pBuffer + _iBufferPos;
        memcpy(dest, _pBufferPtr, total);
        _iBufferPos += total;
        if (_iBufferPos > _iBufferSize - 1) {
            _bBufferFilled = false;
        }
        return count;
    }
    if (_pTmpBuffer == 0) {
        _pTmpBuffer = (char *)Core::igMemory::igMallocAlignedFromPool(_iBufferSize, kBufferAlign, getMemoryPool());
        if (_pTmpBuffer == 0) {
            return 0;
        }
    }
    int done = 0;
    if (0 < total) {
        do {
            /* the next part of the file into the second buffer */
            sectors = _iBufferSize / _iSectorSize;
            position = ADXF_Tell(_adxf);
            if (position < ADXF_GetFsizeSct(_adxf)) {
                position = sectors + ADXF_Tell(_adxf);
                if (ADXF_GetFsizeSct(_adxf) < position) {
                    sectors = ADXF_GetFsizeSct(_adxf) - ADXF_Tell(_adxf);
                }
                ADXF_ReadNw(_adxf, sectors, _pTmpBuffer);
            } else {
                IG_PRINTF(("igAdxFile::3 read cancel\n"));
            }
            if (!_bUseAsync || _bUseAlchemyAsync) {
                waitForReadEnd();
            }
            /* the rest of the first */
            if (_iBufferPos < _iBufferSize - 1) {
                _pBufferPtr = _pBuffer + _iBufferPos;
                memcpy(dest, _pBufferPtr, remaining);
                done += remaining;
                remaining = total - done;
            }
            _iBufferPos = 0;
            int bufferSize = _iBufferSize;
            if (bufferSize < remaining) {
                remaining = bufferSize;
            }
            /* they change places, and as much as is needed comes from the new one */
            _pBufferPtr = _pTmpBuffer;
            _pTmpBuffer = _pBuffer;
            _pBuffer = _pBufferPtr;
            memcpy(dest + done, _pBufferPtr, remaining);
            done += remaining;
            _iBufferPos += remaining;
        } while (done < total);
    }
    return count;
}

int igAdxFile::fwrite(const void *ptr, int size, int nElts)
{
    return -1;
}

int igAdxFile::fscanf(const char *format, ...)
{
    return -1;
}

int igAdxFile::fprintf(const char *format, ...)
{
    return -1;
}

int igAdxFile::fflush()
{
    return -1;
}

int igAdxFile::fgetc()
{
    return -1;
}

int igAdxFile::fputc(int c)
{
    return -1;
}

char *igAdxFile::fgets(char *s, int n)
{
    return 0;
}

int igAdxFile::fputs(const char *s)
{
    return -1;
}

int igAdxFile::fseek(int offset, int whence)
{
    int sector = offset / _iSectorSize;
    _bBufferFilled = false;
    int end;
    switch (whence) {
    case ADXF_SEEK_SET:
        _iSeekPosition = offset;
        ADXF_Seek(_adxf, sector, ADXF_SEEK_SET);
        break;
    case ADXF_SEEK_CUR:
        _iSeekPosition = _iSeekPosition + offset;
        ADXF_Seek(_adxf, sector, ADXF_SEEK_CUR);
        break;
    case ADXF_SEEK_END:
        end = ADXF_Seek(_adxf, sector, ADXF_SEEK_END);
        _iSeekPosition = end * _iSectorSize;
        break;
    }
    return -1;
}

int igAdxFile::ftell()
{
    ADXF_Tell(_adxf);
    return _iSeekPosition;
}

int igAdxFile::ungetc(int c)
{
    return -1;
}

int igAdxFile::getFileSize()
{
    if (_bIsOpen) {
        return ADXF_GetFsizeSct(_adxf) * ADXT_SCT_LEN + ADXT_SCT_LEN;
    }
    return 0;
}
}
