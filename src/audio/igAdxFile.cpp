#include "dw4/support/reflected.h"
#include "dw4/audio/igAdxFile.h"

#pragma push
#pragma readonly_strings on

/* CRI ADXF: the status a finished read reports, and the seek origins. */
enum { ADXF_SEEK_SET, ADXF_SEEK_CUR, ADXF_SEEK_END };

#include "dw4/core/igObject.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igReport.h"
#include "dw4/audio/igAdx.h"
#include <string.h>
#include "dw4/cri/sndf.h"
#include "dw4/core/igResult.h"
extern "C" {
/* CRI ADXF, on the handle in `_adxf` */


}

#include "dw4/core/igThread.h"
#include "dw4/cri/cri_adxf.h"
namespace Gap {

void igAdxFile::constructFields(int flags)
{
    Gap::Core::igObject::constructFields(flags);
}

void igAdxFile::resetFields(int flags)
{
    Gap::Core::igObject::resetFields(flags);
    _pBufferPtr = _pBuffer;
    _bBufferFilled = 0;
    _iBufferPos = 0;
    _adxf = 0;
}

void igAdxFile::userConstruct(int flag)
{
    Gap::Core::igObject::userConstruct(flag);
    igMetaObject_CountInstances(getMeta(), 1);
    _pBuffer = (char *)Memory_AllocateAlignedWithAllocator(_iBufferSize, 0x40, getMemoryPool());
    /* matching construct: hand search — the failed-allocation return folds into the epilogue, leaving the reload of
       _pBuffer; the GameCube build keeps the same compare with no branch after it */
    if (_pBuffer == 0) {
        return;
    }
}

void igAdxFile::destructFields()
{
    if (_pBuffer != 0) {
        Memory_FreeBufferWithAllocator(_pBuffer, getMemoryPool());
        _pBufferPtr = 0;
    }
    if (_pTmpBuffer != 0) {
        Memory_FreeBufferWithAllocator(_pTmpBuffer, getMemoryPool());
    }
}

void igAdxFile::userDestruct()
{
    igMetaObject_CountInstances(getMeta(), 1);
    Gap::Core::igObject::userDestruct();
}

int igAdxFile::getReadStatus()
{
    return ADXF_GetStat(_adxf);
}

int igAdxFile::waitForReadEnd()
{
    while (getReadStatus() != ADXF_STAT_READEND) {
        if (_bUseAsync && _bUseAlchemyAsync) {
            ((igThreadView *)g_threadManager->_threadList->_data[0])->sleep(_lSleepTime);
        } else {
            Gap::igAdx::execVsync();
        }
        Gap::igAdx::execServer(0);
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
    int index;
    Gap::igAdxAfsFile *entry;

    if (g_adxIopReady == 0) {
        return g_resultFailure;
    }
    if (_bIsOpen) {
        return g_resultSuccess;
    }
    if (mode == kDefaultOpenMode) {
        mode = _openMode;
    }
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
        index = Gap::igAdx::findAfsFile(_fileName.p);
        if (index != -1) {
            entry = g_adxAfsFileList->get(index);
            _adxf = ADXF_OpenAfs(entry->_ptNumber, entry->_fileNumber);
        } else {
            strcpy(fileName, _fileName.p);
            _adxf = ADXF_Open(fileName, 0);
        }
        if (_adxf == 0) {
            return g_resultFailure;
        }
        _bIsOpen = 1;
        return g_resultSuccess;
    }
}

void igAdxFile::close()
{
    _bBufferFilled = 0;
    _iBufferPos = 0;
    if (_adxf != 0) {
        ADXF_Close(_adxf);
    }
}

igFile *igAdxFile::fopen(const char *fileName, const char *mode)
{
    bool opened;

    setFileName(fileName);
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

int igAdxFile::fread(void *ptr, int size, int count)
{
    char *dest = (char *)ptr;
    int total;
    int sectors;
    int remaining;
    int done;
    int bufferSize;
    int position;

    total = size * count;
    if (_bUseBuffer == 0) {
        sectors = total / _iSectorSize;
        if (total % _iSectorSize != 0) {
            sectors += 1;
        }
        position = ADXF_Tell(_adxf);
        if (position < ADXF_GetFsizeSct(_adxf)) {
            position = sectors + ADXF_Tell(_adxf);
            if (ADXF_GetFsizeSct(_adxf) < position) {
                sectors = ADXF_GetFsizeSct(_adxf) - ADXF_Tell(_adxf);
            }
            ADXF_ReadNw(_adxf, sectors, dest);
        }
        if (_bUseAsync == 0 || _bUseAlchemyAsync != 0) {
            waitForReadEnd();
        }
        return count;
    }
    if (_bBufferFilled == 0) {
        sectors = _iBufferSize / _iSectorSize;
        position = ADXF_Tell(_adxf);
        if (position < ADXF_GetFsizeSct(_adxf)) {
            position = sectors + ADXF_Tell(_adxf);
            if (ADXF_GetFsizeSct(_adxf) < position) {
                sectors = ADXF_GetFsizeSct(_adxf) - ADXF_Tell(_adxf);
            }
            ADXF_ReadNw(_adxf, sectors, _pBuffer);
        }
        if (_bUseAsync == 0 || _bUseAlchemyAsync != 0) {
            waitForReadEnd();
        }
        _iBufferPos = 0;
        _bBufferFilled = 1;
    }
    remaining = _iBufferSize - _iBufferPos;
    if (total < remaining) {
        _pBufferPtr = _pBuffer + _iBufferPos;
        memcpy(dest, _pBufferPtr, total);
        _iBufferPos = _iBufferPos + total;
        if (_iBufferPos > _iBufferSize - 1) {
            _bBufferFilled = 0;
        }
        return count;
    }
    if (_pTmpBuffer == 0) {
        _pTmpBuffer = (char *)Memory_AllocateAlignedWithAllocator(_iBufferSize, 0x40, getMemoryPool());
        if (_pTmpBuffer == 0) {
            return 0;
        }
    }
    done = 0;
    if (0 < total) {
        do {
            sectors = _iBufferSize / _iSectorSize;
            position = ADXF_Tell(_adxf);
            if (position < ADXF_GetFsizeSct(_adxf)) {
                position = sectors + ADXF_Tell(_adxf);
                if (ADXF_GetFsizeSct(_adxf) < position) {
                    sectors = ADXF_GetFsizeSct(_adxf) - ADXF_Tell(_adxf);
                }
                ADXF_ReadNw(_adxf, sectors, _pTmpBuffer);
            } else {
                igReport_Printf("igAdxFile::3 read cancel\n");
                igReport_Flush();
            }
            if (_bUseAsync == 0 || _bUseAlchemyAsync != 0) {
                waitForReadEnd();
            }
            if (_iBufferPos < _iBufferSize - 1) {
                _pBufferPtr = _pBuffer + _iBufferPos;
                memcpy(dest, _pBufferPtr, remaining);
                done += remaining;
                remaining = total - done;
            }
            _iBufferPos = 0;
            bufferSize = _iBufferSize;
            if (bufferSize < remaining) {
                remaining = bufferSize;
            }
            _pBufferPtr = _pTmpBuffer;
            _pTmpBuffer = _pBuffer;
            _pBuffer = _pBufferPtr;
            memcpy(dest + done, _pBufferPtr, remaining);
            done += remaining;
            _iBufferPos = _iBufferPos + remaining;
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
    int sector;
    int end;

    sector = offset / _iSectorSize;
    _bBufferFilled = 0;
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
        return ADXF_GetFsizeSct(_adxf) * 0x800 + 0x800;
    }
    return 0;
}
}
#pragma pop
