#include "dw4/support/reflected.h"
#include "dw4/core/igMemoryPoolView.h"
#include "dw4/core/igSmartPointer.h"
extern "C" {
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/cri_adxt.h"
#include <string.h>
}

/* mwPlyGetStat: the player ran to the end of the stream, or failed. */
enum { kMwPlyStatPlayEnd = 3, kMwPlyStatError = 4 };

/* MWSFD's frame object, filled by mwPlyGetCurFrm; bufadr is 0 while no frame is decoded. */
typedef struct MwsfdFrmObj {
    void *bufadr;
    int reserved4[35];
} MwsfdFrmObj;

/* Gap::igCriMovieData::_macroFunction: hands a decoded frame to the display. */
typedef bool (*CriMovieFrameFunction)(Gap::igMovieInfo *mi, void *image);

#include "dw4/core/igObject.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igMemory.h"
#include "dw4/gfx/igPsx2VisualContext.h"
#include "dw4/movie/igMovieInfo.h"
#include "dw4/audio/igAdx.h"
#include "dw4/movie/igCriMovieData.h"
#include "dw4/movie/igCriMovieCodec.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igReport.h"
#include <math.h>
extern "C" {
int CriMovie_BuildTileUpload(void *packet, char *image, int tileBytes, int x, int y, int width, int height, int called);
static void Dma_SetTag(unsigned long long *tag, unsigned spr, unsigned addr, unsigned irq, unsigned id, unsigned pce, unsigned qwc);
static void Gif_SetTag(void *tag, unsigned long long regs, int nreg, int flg, int prim, int pre, int eop, int nloop);
static void Gif_SetAd(int *qword, int address, unsigned long long data);
static void Gif_SetBitbltbuf(void *qword, unsigned int dbp, unsigned int dbw, unsigned int dpsm);
static void Gif_SetTrxpos(void *qword, unsigned int dir, unsigned int dsax, unsigned int dsay);
static void Gif_SetTrxreg(void *qword, unsigned int rrw, unsigned int rrh);
static void Gif_SetTrxdir(void *qword, unsigned int xdir);
int CriMovie_BuildFrameUpload(void *packet, void *image, int x, int y, int width, int height, int called);
bool CriMovie_SubmitFrame(Gap::igMovieInfo *mi, void *image);


void mwPlySetMallocFn(void *(*allocate)(void *, unsigned int), void (*release)(void *, void *), void *context);

extern void *g_criMovieUploadPacket;
extern int g_criMovieUploadPacketSize;
}

/* The visual context the movie draws through, released when the program exits. */
extern "C" {
igSmartPointer<Gap::Gfx::igPsx2VisualContext> g_criMovieVisualContext;
}

static inline void mwPlyDestroy(MwsfdPly *ply)
{
    ply->vtbl->destroy(ply);
}

static inline void mwPlyPause(MwsfdPly *ply, int sw)
{
    ply->vtbl->pause(ply, sw);
}

static inline int mwPlyGetStat(MwsfdPly *ply)
{
    return ply->vtbl->getStat(ply);
}

static void Dma_SetTag(unsigned long long *tag, unsigned spr, unsigned addr, unsigned irq, unsigned id, unsigned pce, unsigned qwc) {
    *tag = (unsigned long long)qwc | (((unsigned long long)pce << 26) | (((unsigned long long)id << 28) | (((unsigned long long)irq << 31) | (((unsigned long long)spr << 63) | ((unsigned long long)(addr & ~0xFU) << 32)))));
}

static void Gif_SetTag(void *tag, unsigned long long regs, int nreg, int flg, int prim, int pre, int eop, int nloop) {
    unsigned long long mask;
    int *words = (int *)tag;
    words[0] = (eop << 0xF) | nloop;
    words[1] = (nreg << 0x1C) | ((flg << 0x1A) | ((pre << 0xE) | (prim << 0xF)));
    mask = 0xFFFF;
    mask = (mask << 16) | 0xFFFF;
    words[2] = (int)(regs & mask);
    words[3] = (int)(regs >> 32);
}

static void Gif_SetAd(int *qword, int address, unsigned long long data) {
    qword[0] = (int)(data & 0xFFFFFFFF); qword[1] = (int)(data >> 32);
    qword[2] = address;
    qword[3] = 0;
}

static void Gif_SetBitbltbuf(void *qword, unsigned int dbp, unsigned int dbw, unsigned int dpsm) {
    Gif_SetAd((int *)qword, 0x50, (unsigned long long)dbp << 32 | ((unsigned long long)dpsm << 56 | (unsigned long long)dbw << 48));
}

static void Gif_SetTrxpos(void *qword, unsigned int dir, unsigned int dsax, unsigned int dsay) {
    Gif_SetAd((int *)qword, 0x51, (unsigned long long)dsax << 32 | ((unsigned long long)dir << 59 | (unsigned long long)dsay << 48));
}

static void Gif_SetTrxreg(void *qword, unsigned int rrw, unsigned int rrh) {
    Gif_SetAd((int *)qword, 0x52, (unsigned long long)rrh << 32 | rrw);
}

static void Gif_SetTrxdir(void *qword, unsigned int xdir) {
    Gif_SetAd((int *)qword, 0x53, xdir);
}

/* Writes the DMA chain that uploads a decoded frame to the GS one 16x16 PSMCT32 tile at a time,
 * column by column; the image holds each column of tiles contiguously, tileBytes per tile. Wider
 * than 640 pixels only 40 columns go; taller than 448 lines only 28 rows go, skipping as many lines
 * at the top of each column as at the bottom. Returns the chain's size in bytes. */
int CriMovie_BuildTileUpload(void *packet, char *image, int tileBytes, int x, int y, int width, int height, int called) {
    /* matching construct: register order — cursor declared first colours after the frame's shape */
    char *cursor;
    /* matching construct: unsigned copies of x and y keep the tile position as left + column * 16
     * instead of one running induction variable */
    unsigned int left;
    unsigned int top;
    int columns;
    int rows;
    int skippedLines;
    int start;
    int column;
    int row;
    int last;

    if (width > 640) {
        columns = 40;
    } else {
        columns = width >> 4;
    }
    if (height > 448) {
        rows = 28;
        skippedLines = (height - 448) / 2;
    } else {
        rows = height >> 4;
        skippedLines = 0;
    }
    left = x;
    top = y;
    start = ((unsigned int)packet & 0x0FFFFFFF) | 0x20000000;
    cursor = (char *)start;
    Dma_SetTag((unsigned long long *)cursor, 0, 0, 0, 1, 0, 3);
    Gif_SetTag(cursor + 16, 14, 1, 0, 0, 0, 0, 2);
    Gif_SetBitbltbuf(cursor + 32, 0, 10, 0);
    Gif_SetTrxreg(cursor + 48, 16, 16);
    cursor += 64;
    image += skippedLines * 64;
    for (column = 0; column < columns; column++) {
        for (row = 0; row < rows; row++) {
            /* matching construct: `? 1 : 0` makes last an int, so it is passed without another 0xff mask */
            last = (row == rows - 1 && column == columns - 1) ? 1 : 0;
            Dma_SetTag((unsigned long long *)cursor, 0, 0, 0, 1, 0, 4);
            Gif_SetTag(cursor + 16, 14, 1, 0, 0, 0, 0, 2);
            Gif_SetTrxpos(cursor + 32, 0, left + column * 16, top + row * 16);
            Gif_SetTrxdir(cursor + 48, 0);
            Gif_SetTag(cursor + 64, 0, 0, 2, 0, 0, last, 64);
            Dma_SetTag((unsigned long long *)(cursor + 80), 0, (unsigned int)image & 0x0FFFFFFF, 0, 3, 0, 64);
            cursor += 96;
            image += tileBytes;
        }
        image += skippedLines * 128;
    }
    Dma_SetTag((unsigned long long *)cursor, 0, 0, 0, called ? 6 : 7, 0, 0);
    cursor += 16;
    return (int)cursor - start;
}

int CriMovie_BuildFrameUpload(void *packet, void *image, int x, int y, int width, int height, int called) {
    return CriMovie_BuildTileUpload(packet, (char *)image, 0x400, x, y, width, height, called);
}

namespace Gap {

/* Allocates the upload packet for the movie's frame size (six quadwords per 16x16 tile plus the
 * chain's head and tail) and takes a reference to the visual context it is sent through. */
bool igCriMovieCodec::initializeDrawing(igMovieInfo *mi, igSmartPointer<igVisualContext> visualContext) {
    igMemoryPoolView *pool;
    unsigned int columns;
    unsigned int rows;

    columns = (unsigned int)mi->getWidth() >> 4;
    rows = (unsigned int)mi->getHeight() >> 4;
    pool = getMemoryPool();
    pool = g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser0);
    g_criMovieUploadPacket = Memory_AllocateAlignedWithAllocator(((unsigned int)((((columns * rows * 6) + 0xA) * 4) + 0x3F) >> 6) << 8, 0x40, pool);
    g_criMovieVisualContext = Gap::Gfx::igPsx2VisualContext::dynamicCast(visualContext);
    return true;
}

bool igCriMovieCodec::releaseDrawing(igMovieInfo *mi) {
    igMemoryPoolView *pool;

    pool = getMemoryPool();
    pool = g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser0);
    Memory_FreeBufferWithAllocator(g_criMovieUploadPacket, pool);
    return true;
}
}

/* Builds the packet that copies the decoded frame into the frame-buffer half the GS buffer index
 * selects, then hands it to the visual context. */
bool CriMovie_SubmitFrame(Gap::igMovieInfo *mi, void *image) {
    int firstBuffer;
    int width;
    int height;

    firstBuffer = g_criMovieVisualContext->isDisplayingFirstBuffer();
    width = mi->getWidth();
    height = mi->getHeight();
    if (g_criMovieUploadPacket == 0) {
        IG_REPORT_ALWAYS(ERROR, ("You probably didn't open the DMA transfert! use igMovieManagerNoInsight::openDirectDMATransfer()"));
    }
    g_criMovieUploadPacketSize = CriMovie_BuildFrameUpload(g_criMovieUploadPacket, image, 0, (firstBuffer != 0) ? 448 : 0, width, height, 1);
    g_criMovieVisualContext->callDmaChain(g_criMovieUploadPacket, g_criMovieUploadPacketSize, 1);
    return true;
}

namespace Gap {

void igCriMovieData::resetFields(int flags) {
    Gap::Core::igObject::resetFields(flags);
    _mwply = 0;
    _adxt = 0;
    _macroFunction = 0;
}

/* Routes MWSFD's allocations through the codec's memory pool. */
void igCriMovieCodec::constructFields(int flags) {
    Gap::Core::igObject::constructFields(flags);
    mwPlySetMallocFn(&criMalloc, &criFree, this);
}

void igCriMovieCodec::destructFields()
{
    Gap::Core::igObject::destructFields();
}

bool igCriMovieCodec::isReentrant()
{
    return true;
}

/* Takes the visual and audio contexts the movies play through and, the first time, initialises
 * MWSFD for the display's refresh rate: NTSC 59.94 Hz or PAL 50 Hz, 60 Hz when the context
 * reports neither. */
void igCriMovieCodec::setContext(igVisualContext *visualContext, igAudioContext *audioContext) {
    Gap::Gfx::igVisualContext *display;
    float refreshRate;

    if (_initialized == 0) {
        _visualContext = visualContext;
        _audioContext = audioContext;
        refreshRate = 60.0f;
        display = (Gap::Gfx::igVisualContext *)visualContext;
        if (display != 0) {
            igVideoFormat mode;

            display->getVideoMode(mode);
            if (mode._iVideoType == IG_GFX_VIDEO_FORMAT_NTSC && mode._fRefreshRate == 59.94f) {
                refreshRate = 59.94f;
            } else if (mode._iVideoType == IG_GFX_VIDEO_FORMAT_PAL && mode._fRefreshRate == 50.0f) {
                refreshRate = 50.0f;
            }
        }
        MwsfdInitPrm prm;

        memset(&prm, 0, sizeof(prm));
        prm.vhz = refreshRate;
        prm.dispLatency = 1;
        prm.dispCycle = 1;
        prm.decSvr = 0;
        mwPlyInitSfdFx(&prm);
    }
    _initialized = 1;
}

/* Opens a movie: finds its file (an AFS entry or a plain path), reads the first sectors to tell a
 * Sofdec stream from an ADX one and takes the stream's size, then creates the MWPLY or ADXT player,
 * starts it and keeps the handles in an igCriMovieData in the movie's user data. Returns 0 when the
 * movie cannot be opened. */
bool igCriMovieCodec::loadMovie(igMovieInfo *mi) {
    char *path;
    int afsIndex;
    igMemoryPoolView *pool;
    AdxfHandle *adxFile;
    void *pBuf;
    int stat;
    unsigned char isAdx;
    MwsfdCreInf cprm;
    MwsfdHdrInf hdrInfo;
    AdxtHdrInfo adxhinfo;
    igAdxAfsFile *afsFile;

    if (igMovieInfo::getUseExactPath()) {
        path = (char *)mi->getPath();
    } else {
        pool = getMemoryPool();
        pool = g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
        igSmartPointer<Gap::Core::igFile> file(Gap::Core::igFile::_instantiateFromPool(pool));
        path = (char *)file->generateFilename(mi->getPath());
    }
    afsIndex = igAdx::findAfsFile(path);
    pool = getMemoryPool();
    pool = g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
    igSmartPointer<igCriMovieData> md(igCriMovieData::_instantiateRefFromPool(pool));
    if (afsIndex != -1) {
        afsFile = g_adxAfsFileList.p->get(afsIndex);
        adxFile = ADXF_OpenAfs(afsFile->_ptNumber, afsFile->_fileNumber);
    } else {
        adxFile = ADXF_Open(path, 0);
    }
    if (adxFile == 0) {
        IG_REPORT_ALWAYS(ERROR, ("Could not open \"%s\".", path));
        return false;
    }
    const int sectorSize = 2048; /* CRI's */
    const int nBufSize = sectorSize * 10;
    const int alignment = 64;

    pBuf = criMallocAligned(this, nBufSize, alignment);
    if (pBuf == 0) {
        IG_REPORT_ALWAYS(ERROR, ("Aligned malloc failed (%d bytes).", nBufSize));
        return false;
    }
    memset(pBuf, 0, nBufSize);
    ADXF_ReadNw(adxFile, 10, pBuf);
    stat = ADXF_GetStat(adxFile);
    while (stat != ADXF_STAT_READEND) {
        if (stat == ADXF_STAT_ERROR) {
            IG_REPORT_ALWAYS(ERROR, ("Read failure in \"%s\".", path));
            break;
        }
        ADXM_ExecVsyncFrame();
        ADXM_ExecMain();
        stat = ADXF_GetStat(adxFile);
    }
    ADXF_Close(adxFile);
    mwPlyGetHdrInf((char *)pBuf, nBufSize, &hdrInfo);
    if (hdrInfo.valid == 0) {
        ADXT_GetHdrInfo(pBuf, 0x1000, &adxhinfo);
        criFree(this, pBuf);
        if (adxhinfo.fmt == 1) {
            isAdx = 1;
            mi->setType(igMovieInfo::IG_MOVIE_TYPE_AUDIO);
        } else if (adxhinfo.fmt == 2) {
            IG_REPORT_ALWAYS(ERROR, ("AHX files aren't supported yet. (\"%s\")", path));
            return false;
        } else {
            IG_REPORT_ALWAYS(ERROR, ("Got a file of unknown type.  (\"%s\")", path));
            return false;
        }
    } else {
        criFree(this, pBuf);
        if (hdrInfo.width == 0 && mi->getWidth() == -1) {
            IG_REPORT_ALWAYS(ERROR, ("Could not determine size of video."));
            return false;
        }
        if (hdrInfo.height == 0 && mi->getHeight() == -1) {
            IG_REPORT_ALWAYS(ERROR, ("Could not determine size of video."));
            return false;
        }
        if (mi->getWidth() != -1 && hdrInfo.width != mi->getWidth()) {
            IG_REPORT_ALWAYS(NOTICE, ("Movie width doesn't match info width (info: %d, movie: %d) - setting the width to the CRI value.", mi->getWidth(), hdrInfo.width));
        }
        if (mi->getHeight() != -1 && hdrInfo.height != mi->getHeight()) {
            IG_REPORT_ALWAYS(NOTICE, ("Movie height doesn't match info height (info: %d, movie: %d) - setting the height to the CRI value.", mi->getHeight(), hdrInfo.height));
        }
        mi->setWidth(hdrInfo.width);
        isAdx = 0;
        mi->setHeight(hdrInfo.height);
    }
    if (!isAdx && (mi->getWidth() % 16 != 0 || mi->getHeight() % 16 != 0)) {
        IG_REPORT_ALWAYS(WARNING, ("On PS2, the width and height of a movie must be divisible by 16 because of macroblocking. (%d,%d)", mi->getWidth(), mi->getHeight()));
    }
    mwPlySetTimerCh(0);
    memset(&cprm, 0, sizeof(cprm));
    cprm.addInfMode = 0; /* asks for the additional-information stream; the store survives the memset above */
    cprm.type = 1;
    cprm.maxBps = (mi->getBitrate() == -1) ? 0x5B8D80 : mi->getBitrate();
    cprm.maxWidth = hdrInfo.width;
    cprm.maxHeight = hdrInfo.height;
    cprm.nfrmPoolWk = 2;
    cprm.nfrm = 1;
    cprm.workSize = mwPlyCalcWorkCprmSfd(&cprm);
    cprm.work = (char *)criMalloc(this, cprm.workSize);
    md->_mwply = mwPlyCreateSofdec(&cprm);
    md->_cprmbuf = cprm.work;
    if (_audioContext != 0) {
        if (mi->getAudioChannel() != -1) {
            mwPlySetAudioCh(md->_mwply, mi->getAudioChannel());
        }
        if (mi->getAudioVolume() != -1) {
            float level;
            if (mi->getAudioVolume() != 0) {
                level = log10f((float)mi->getAudioVolume()) / 2.0f;
            } else {
                level = 0.0f;
            }
            md->_mwply->vtbl->setOutVol(md->_mwply, (int)(796.0f * level - 796.0f));
        }
    }
    if (!isAdx) {
        if (afsIndex != -1) {
            afsFile = g_adxAfsFileList.p->get(afsIndex);
            if (mi->getLoop() != 0) {
                mwPlyStartAfsLp(md->_mwply, afsFile->_ptNumber, afsFile->_fileNumber);
            } else {
                mwPlyStartAfs(md->_mwply, afsFile->_ptNumber, afsFile->_fileNumber);
            }
        } else if (mi->getLoop() != 0) {
            mwPlyStartFnameLp(md->_mwply, path);
        } else {
            md->_mwply->vtbl->startFname(md->_mwply, path);
        }
    } else {
        md->_adxwork = criMalloc(this, 0x231E4);
        md->_adxt = ADXT_Create(2, (char *)md->_adxwork, 0x231E4);
        if (afsIndex != -1) {
            afsFile = g_adxAfsFileList.p->get(afsIndex);
            ADXT_StartAfs(md->_adxt, afsFile->_ptNumber, afsFile->_fileNumber);
        } else if (mi->getLoop() != 0) {
            ADXT_StartFnameLp(md->_adxt, path);
        } else {
            ADXT_StartFname(md->_adxt, path);
        }
    }
    mi->_userdata = md.p;
    return true;
}

/* Stops the movie and destroys its ADXT and MWPLY handles, returning their work areas. */
bool igCriMovieCodec::unloadMovie(igMovieInfo *mi) {
    igCriMovieData *md;

    md = igCriMovieData::dynamicCast(mi->_userdata);
    if (md != 0) {
        if (md->_adxt != 0) {
            ADXT_Stop(md->_adxt);
            ADXT_Destroy(md->_adxt);
            criFree(this, md->_adxwork);
            md->_adxt = 0;
            md->_adxwork = 0;
        }
        mwPlyDestroy(md->_mwply);
        criFree(this, md->_cprmbuf);
        md->_mwply = 0;
        md->_cprmbuf = 0;
        return true;
    }
    return false;
}

bool igCriMovieCodec::playMovie(igMovieInfo *mi) {
    igCriMovieData *md;

    md = igCriMovieData::dynamicCast(mi->_userdata);
    if (md != 0) {
        mi->setState(igMovieInfo::IG_MOVIE_PLAY);
        if (mi->getType() == igMovieInfo::IG_MOVIE_TYPE_AUDIO) {
            if (ADXT_GetStatPause(md->_adxt) != 0) {
                ADXT_Pause(md->_adxt, 0);
            }
        } else if (mwPlyIsPause(md->_mwply) == 1) {
            mwPlyPause(md->_mwply, 0);
        }
        return true;
    }
    return false;
}

bool igCriMovieCodec::pauseMovie(igMovieInfo *mi, igMovieInfo::IG_MOVIE_STATE state) {
    igCriMovieData *md;

    md = igCriMovieData::dynamicCast(mi->_userdata);
    if (md != 0) {
        mi->setState(state);
        if (mi->getType() == igMovieInfo::IG_MOVIE_TYPE_AUDIO) {
            if (ADXT_GetStatPause(md->_adxt) == 0) {
                ADXT_Pause(md->_adxt, 1);
            }
        } else if (mwPlyIsPause(md->_mwply) == 0) {
            mwPlyPause(md->_mwply, 1);
        }
        return true;
    }
    return false;
}

/* Brings the player's pause state in line with the movie's requested state. */
bool igCriMovieCodec::checkState(igMovieInfo *mi) {
    igCriMovieData *md = igCriMovieData::dynamicCast(mi->_userdata);
    if (md != 0) {
        bool paused;
        if (mi->getType() == igMovieInfo::IG_MOVIE_TYPE_AUDIO) {
            paused = ADXT_GetStatPause(md->_adxt) == 1;
        } else {
            paused = mwPlyIsPause(md->_mwply) == 1;
        }
        if (mi->getState() == igMovieInfo::IG_MOVIE_PAUSE && !paused) {
            return pauseMovie(mi);
        }
        if (mi->getState() == igMovieInfo::IG_MOVIE_PLAY && paused) {
            return playMovie(mi);
        }
    }
    return false;
}

/* Per-frame update: keeps the pause state in step, runs the CRI servers, hands a decoded frame to
 * the display and pauses the movie once the stream ends or fails. Returns whether a frame went out. */
bool igCriMovieCodec::nextFrame(igMovieInfo *mi) {
    igCriMovieData *md;
    bool ans;
    MwsfdFrmObj frm;
    int tileWidth;
    int tileHeight;
    int tilesAcross;
    int tilesDown;
    int stat;

    md = igCriMovieData::dynamicCast(mi->_userdata);
    ans = false;
    if (md != 0) {
        checkState(mi);
        if (mi->getState() != igMovieInfo::IG_MOVIE_PAUSE) {
            mwPlySwitchToIdle();
            mwPlySwitchToIdle();
            ADXM_ExecMain();
            mwPlyGetCurFrm(md->_mwply, (struct MwsfdFrm *)&frm); /* MwsfdFrmObj: this unit's view of the frm (only bufadr read) */
            if (frm.bufadr != 0) {
                if (md->_macroFunction == 0) {
                    igMovieInfo::getTiles(mi, tileWidth, tileHeight, tilesAcross, tilesDown);
                    md->_macroFunction = (int)&CriMovie_SubmitFrame;
                }
                ans = ((CriMovieFrameFunction)md->_macroFunction)(mi, frm.bufadr);
                mwPlyRelCurFrm(md->_mwply);
            }
            stat = mwPlyGetStat(md->_mwply);
            if (stat == kMwPlyStatPlayEnd || stat == kMwPlyStatError) {
                pauseMovie(mi, igMovieInfo::IG_MOVIE_ENDED);
            }
        }
    }
    return ans;
}

void *igCriMovieCodec::criMalloc(void *userObj, unsigned int size) {
    return ((igCriMovieCodec *)userObj)->getMemoryPool()->Allocate(size);
}

void *igCriMovieCodec::criMallocAligned(void *userObj, unsigned int size, unsigned char alignment) {
    return ((igCriMovieCodec *)userObj)->getMemoryPool()->AllocateAligned(size, alignment);
}

void igCriMovieCodec::criFree(void *userObj, void *block) {
    ((igCriMovieCodec *)userObj)->getMemoryPool()->Free(block);
}
}

