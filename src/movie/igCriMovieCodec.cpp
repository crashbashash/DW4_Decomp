#include "dw4/audio/igAdxAfsFileList.h"
#include "dw4/core/igFile.h"
#include "dw4/movie/igCriMovieCodec.h"
#include "dw4/movie/igCriMovieData.h"
#include "dw4/core/igSmartPointer.h"
extern "C" {
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/cri_adxt.h"
#include <string.h>
}

#include "dw4/core/igObject.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igMemory.h"
#include "dw4/gfx/igPsx2VisualContext.h"
#include "dw4/audio/igAdx.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/core/igOutput.h"
#include "dw4/p2/p2dma.h"
#include "dw4/support/eekernel.h"
#include "dw4/support/version.h"
#include <math.h>

/* mwPlyGetStat: the player ran to the end of the stream, or failed. */
enum { kMwPlyStatPlayEnd = 3, kMwPlyStatError = 4 };

/* The GS registers of an upload from memory, as a GIF packet names them beside their data. */
enum { kGsBitbltbuf = 0x50, kGsTrxpos = 0x51, kGsTrxreg = 0x52, kGsTrxdir = 0x53 };

/* What a GIF tag announces: registers by address and data, or image data. */
enum { kGifPacked = 0, kGifImage = 2, kGifAddressAndData = 14 };

/* A tile: a macroblock of 32-bit pixels, moved in quadwords. The largest picture shown, in tiles. */
enum { kPixelBytes = 4, kTileShift = 4, kTileSize = 1 << kTileShift };
enum { kTileBytes = kTileSize * kTileSize * kPixelBytes, kMaxColumns = 40, kMaxRows = 28 };
/* What a tile takes in the chain that uploads a frame, and the room for the chain's head and tail. */
enum { kTileQuadwords = 6, kChainQuadwords = 10, kQuadword = 16 };
/* What follows the DMA tag of the chain's head and of a tile: a GIF tag with its registers, and for a tile the GIF
 * tag of the pixels. */
enum { kRegistersPerTag = 2, kHeadDataQuadwords = 1 + kRegistersPerTag, kTileDataQuadwords = 1 + kRegistersPerTag + 1 };
/* The words of a quadword; the packet begins on a cache line. */
enum { kQuadwordWords = 4, kPacketAlign = 64 };
/* The lines of the European picture. Its movies fill it, so all of their rows are copied. */
enum { kPalLines = 512 };
/* The frame buffer is 640 pixels wide, which the GS counts in 64s. */
enum { kFrameBufferWidth = 640 / 64 };

/* What is read of a file to tell its kind: this many sectors, and as much of that for an ADX header. */
enum { kHeaderSectors = 10, kAdxHeaderBytes = 4096 };
/* From the quietest volume to the loudest, in tenths of a decibel. */
#define VOLUME_RANGE 796.0f

/* The rate a movie is decoded for when it does not say, in bits a second. */
enum { kDefaultBitrate = 6000000 };

/* ADXT_Create's work for a stereo stream with 54 sectors read ahead; the last 64 bytes are for its alignment. */
enum { kAdxChannels = 2, kAdxWorkSize = kAdxChannels * ADXT_CH_WORK + 54 * ADXT_SCT_LEN + ADXT_IBUF_XLEN + 64 };

extern "C" {
int CriMovie_BuildTileUpload(void *packet, char *image, int tileBytes, int x, int y, int width, int height, int called);
static void Dma_SetTag(unsigned long long *tag, unsigned spr, unsigned addr, unsigned irq, unsigned id, unsigned pce, unsigned qwc);
static void Gif_SetTag(void *tag, unsigned long long regs, int nreg, int flg, int prim, int pre, int eop, int nloop);
static void Gif_SetAd(int *qword, int address, unsigned long long data);
static void Gif_SetBitbltbuf(void *qword, unsigned int dbp, unsigned int dbw, unsigned int dpsm);
static void Gif_SetTrxpos(void *qword, unsigned int dir, unsigned int dsax, unsigned int dsay);
static void Gif_SetTrxreg(void *qword, unsigned int rrw, unsigned int rrh);
static void Gif_SetTrxdir(void *qword, unsigned int xdir);
int CriMovie_BuildFrameUpload(void *packet, const unsigned int *image, int x, int y, int width, int height, int called);
bool CriMovie_SubmitFrame(igMovieInfo *mi, const unsigned int *image);

void mwPlySetMallocFn(void *(*allocate)(void *, unsigned int), void (*release)(void *, void *), void *context);

static void *g_criMovieUploadPacket;
static int g_criMovieUploadPacketSize;
}

/* The visual context the movie draws through, released when the program exits. */
extern "C" {
igSmartPointer<igPsx2VisualContext> g_criMovieVisualContext;
}

static inline void mwPlyDestroy(MwsfdPly *ply)
{
    ply->vtbl->destroy(ply);
}

static inline void mwPlyPause(MwsfdPly *ply, int sw)
{
    ply->vtbl->pause(ply, sw);
}

static inline void mwPlySetOutVol(MwsfdPly *ply, int vol)
{
    ply->vtbl->setOutVol(ply, vol);
}

static inline int mwPlyGetStat(MwsfdPly *ply)
{
    return ply->vtbl->getStat(ply);
}

/* Writes a DMA tag: `qwc` quadwords follow, and `id` says where they are and where the chain goes on (P2_DMA_TAG_*).
 * The parameters carry the names of the tag's fields, and each shift is the field's first bit. */
static void Dma_SetTag(unsigned long long *tag, unsigned spr, unsigned addr, unsigned irq, unsigned id, unsigned pce, unsigned qwc) {
    *tag = (unsigned long long)qwc | (((unsigned long long)pce << 26) | (((unsigned long long)id << 28) | (((unsigned long long)irq << 31) | (((unsigned long long)spr << 63) | ((unsigned long long)(addr & ~0xFU) << 32)))));
}

/* Writes a GIF tag, which says what the quadwords after it are: `nloop` times `nreg` registers named by the 4-bit codes in
 * `regs`, as `flg` packs them; `pre` puts `prim` into PRIM first, and `eop` ends the packet. The parameters carry the
 * names of the tag's fields. */
static void Gif_SetTag(void *tag, unsigned long long regs, int nreg, int flg, int prim, int pre, int eop, int nloop) {
    int *words = (int *)tag;
    words[0] = (eop << 15) | nloop;
    words[1] = (nreg << 28) | ((flg << 26) | ((pre << 14) | (prim << 15)));
    words[2] = (int)(regs & 0xFFFFFFFF);
    words[3] = (int)(regs >> 32);
}

/* Writes `data` for the GS register at `address`, as a GIF packet holds the two (kGifAddressAndData). */
static void Gif_SetAd(int *qword, int address, unsigned long long data) {
    qword[0] = (int)(data & 0xFFFFFFFF); qword[1] = (int)(data >> 32);
    qword[2] = address;
    qword[3] = 0;
}

/* The four registers of an upload: the buffer it goes to, the place in it, its size and its direction. The
 * parameters carry the names of the registers' fields, and each shift is the field's first bit. */
static void Gif_SetBitbltbuf(void *qword, unsigned int dbp, unsigned int dbw, unsigned int dpsm) {
    Gif_SetAd((int *)qword, kGsBitbltbuf, (unsigned long long)dbp << 32 | ((unsigned long long)dpsm << 56 | (unsigned long long)dbw << 48));
}

static void Gif_SetTrxpos(void *qword, unsigned int dir, unsigned int dsax, unsigned int dsay) {
    Gif_SetAd((int *)qword, kGsTrxpos, (unsigned long long)dsax << 32 | ((unsigned long long)dir << 59 | (unsigned long long)dsay << 48));
}

static void Gif_SetTrxreg(void *qword, unsigned int rrw, unsigned int rrh) {
    Gif_SetAd((int *)qword, kGsTrxreg, (unsigned long long)rrh << 32 | rrw);
}

static void Gif_SetTrxdir(void *qword, unsigned int xdir) {
    Gif_SetAd((int *)qword, kGsTrxdir, xdir);
}

/* Writes the DMA chain that uploads a decoded frame to the GS one 16x16 PSMCT32 tile at a time,
 * column by column; the image holds each column of tiles contiguously, tileBytes per tile. Wider
 * than 640 pixels only 40 columns go; taller than 448 lines only 28 rows go, skipping as many lines
 * at the top of each column as at the bottom. With `called` the chain ends with a return, as part of another one.
 * Returns the chain's size in bytes. */
int CriMovie_BuildTileUpload(void *packet, char *image, int tileBytes, int x, int y, int width, int height, int called) {
    /* matching construct: cursor is declared first; declared where it is set, it takes the register of columns */
    char *cursor;
    /* matching construct: unsigned copies of x and y keep the tile position as left + column * 16. The parameters
     * themselves become running variables (24 bytes less); as unsigned parameters they take other registers */
    unsigned int top;
    int columns;

    if (width > kMaxColumns * kTileSize) {
        columns = kMaxColumns;
    } else {
        columns = width >> kTileShift;
    }
    int skippedLines;
    int rows;
    if (VERSION >= VERSION_EUR && height == kPalLines) {
        rows = kPalLines / kTileSize;
        skippedLines = 0;
    } else if (height > kMaxRows * kTileSize) {
        rows = kMaxRows;
        skippedLines = (height - kMaxRows * kTileSize) / 2;
    } else {
        rows = height >> kTileShift;
        skippedLines = 0;
    }
    unsigned int left = x;
    top = y;
    /* written past the cache, as the DMA controller reads memory */
    int start = ((unsigned int)packet & EE_PHYSICAL_ADDRESS) | EE_UNCACHED;
    cursor = (char *)start;
    /* first the registers that stay the same: where to, and the size of a tile */
    Dma_SetTag((unsigned long long *)cursor, 0, 0, 0, P2_DMA_TAG_CNT, 0, kHeadDataQuadwords);
    Gif_SetTag(cursor + kQuadword, kGifAddressAndData, 1, kGifPacked, 0, 0, 0, kRegistersPerTag);
    Gif_SetBitbltbuf(cursor + 2 * kQuadword, 0, kFrameBufferWidth, 0);
    Gif_SetTrxreg(cursor + 3 * kQuadword, kTileSize, kTileSize);
    cursor += (1 + kHeadDataQuadwords) * kQuadword;
    image += skippedLines * kTileSize * kPixelBytes;
    for (int column = 0; column < columns; column++) {
        for (int row = 0; row < rows; row++) {
            /* matching construct: `? 1 : 0` makes last an int; without it last is masked with 0xff before it is passed */
            int last = (row == rows - 1 && column == columns - 1) ? 1 : 0;
            /* a tile: its place, the start of the transfer, then its pixels by reference */
            Dma_SetTag((unsigned long long *)cursor, 0, 0, 0, P2_DMA_TAG_CNT, 0, kTileDataQuadwords);
            Gif_SetTag(cursor + kQuadword, kGifAddressAndData, 1, kGifPacked, 0, 0, 0, kRegistersPerTag);
            Gif_SetTrxpos(cursor + 2 * kQuadword, 0, left + column * kTileSize, top + row * kTileSize);
            Gif_SetTrxdir(cursor + 3 * kQuadword, 0);
            Gif_SetTag(cursor + 4 * kQuadword, 0, 0, kGifImage, 0, 0, last, kTileBytes / kQuadword);
            Dma_SetTag((unsigned long long *)(cursor + 5 * kQuadword), 0, (unsigned int)image & EE_PHYSICAL_ADDRESS, 0, P2_DMA_TAG_REF, 0, kTileBytes / kQuadword);
            cursor += kTileQuadwords * kQuadword;
            image += tileBytes;
        }
        /* the lines left out at the end of this column and at the start of the next */
        image += skippedLines * kTileSize * kPixelBytes * 2;
    }
    Dma_SetTag((unsigned long long *)cursor, 0, 0, 0, called ? P2_DMA_TAG_RET : P2_DMA_TAG_END, 0, 0);
    cursor += kQuadword;
    return (int)cursor - start;
}

int CriMovie_BuildFrameUpload(void *packet, const unsigned int *image, int x, int y, int width, int height, int called) {
    return CriMovie_BuildTileUpload(packet, (char *)image, kTileBytes, x, y, width, height, called);
}

namespace Gap {

/* Allocates the upload packet for the movie's frame size (six quadwords per 16x16 tile plus the
 * chain's head and tail, up to a multiple of 256 bytes) and takes a reference to the visual
 * context it is sent through. */
bool igCriMovieCodec::initializeDrawing(igMovieInfo *mi, igSmartPointer<igVisualContext> visualContext) {
    unsigned int columns = (unsigned int)mi->getWidth() / kTileSize;
    unsigned int rows = (unsigned int)mi->getHeight() / kTileSize;
    igMemoryPool *pool = getMemoryPool();
    pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleUser0);
    /* in words, rounded up to blocks of 64 of them, which are 256 bytes each */
    g_criMovieUploadPacket = Core::igMemory::igMallocAlignedFromPool(
        (((columns * rows * kTileQuadwords + kChainQuadwords) * kQuadwordWords + 63) >> 6) << 8, kPacketAlign, pool);
    g_criMovieVisualContext = igPsx2VisualContext::dynamicCast(visualContext);
    return true;
}

bool igCriMovieCodec::releaseDrawing(igMovieInfo *mi) {
    igMemoryPool *pool = getMemoryPool();
    pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleUser0);
    Core::igMemory::igFreeToPool(g_criMovieUploadPacket, pool);
    return true;
}
}

/* Builds the packet that copies the decoded frame into the frame-buffer half the GS buffer index
 * selects, then hands it to the visual context. */
bool CriMovie_SubmitFrame(igMovieInfo *mi, const unsigned int *image) {
    int firstBuffer = g_criMovieVisualContext->isDisplayingFirstBuffer();
    int width = mi->getWidth();
    int height = mi->getHeight();
    if (g_criMovieUploadPacket == 0) {
        IG_REPORT_ALWAYS(ERROR, ("You probably didn't open the DMA transfert! use igMovieManagerNoInsight::openDirectDMATransfer()"));
    }
    int secondBufferLine = VERSION >= VERSION_EUR ? height : kMaxRows * kTileSize;
    g_criMovieUploadPacketSize = CriMovie_BuildFrameUpload(g_criMovieUploadPacket, image, 0, firstBuffer != 0 ? secondBufferLine : 0, width, height, 1);
    g_criMovieVisualContext->callDmaChain(g_criMovieUploadPacket, g_criMovieUploadPacketSize, 1);
    return true;
}

namespace Gap {

void igCriMovieData::userResetFields(bool resetPersistent) {
    igObject::userResetFields(resetPersistent);
    _mwply = 0;
    _adxt = 0;
    _macroFunction = 0;
}

/* Routes MWSFD's allocations through the codec's memory pool. */
void igCriMovieCodec::userAllocateFields(bool allocatePersistentFields) {
    igObject::userAllocateFields(allocatePersistentFields);
    mwPlySetMallocFn(&criMalloc, &criFree, this);
}

void igCriMovieCodec::userDeallocateFields()
{
    igObject::userDeallocateFields();
}

bool igCriMovieCodec::isReentrant()
{
    return true;
}

/* The first time, takes the visual and audio contexts the movies play through and initialises MWSFD for the display's
 * refresh rate: NTSC 59.94 Hz or PAL 50 Hz, 60 Hz when the context reports neither. Later calls change nothing. */
void igCriMovieCodec::setContext(igVisualContext *visualContext, igAudioContext *audioContext) {
    if (!_initialized) {
        _visualContext = visualContext;
        _audioContext = audioContext;
        float refreshRate = 60.0f;
        igVisualContext *display = visualContext;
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
    _initialized = true;
}

/* Opens a movie: finds its file (an AFS entry or a plain path), reads the first sectors to tell a Sofdec stream from an ADX
 * one and takes the stream's size. Then creates the MWPLY player and, for ADX, an ADXT player as well, starts the one that
 * fits and keeps the handles in an igCriMovieData in the movie's user data. Returns 0 when the movie cannot be opened. */
bool igCriMovieCodec::loadMovie(igMovieInfo *mi) {
    char *path;
    igMemoryPool *pool;
    MwsfdCreInf cprm;

    if (igMovieInfo::getUseExactPath()) {
        path = (char *)mi->getPath();
    } else {
        pool = getMemoryPool();
        pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleUser1);
        igSmartPointer<igFile> file(igFile::_instantiateRefFromPool(pool));
        path = (char *)file->generateFilename(mi->getPath());
    }
    int afsIndex = igAdx::findAfsFile(path);
    pool = getMemoryPool();
    pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleUser1);
    igSmartPointer<igCriMovieData> md(igCriMovieData::_instantiateRefFromPool(pool));
    igAdxAfsFile *afsFile;
    AdxfHandle *adxFile;
    if (afsIndex != -1) {
        afsFile = g_adxAfsFileList->get(afsIndex);
        adxFile = ADXF_OpenAfs(afsFile->_ptNumber, afsFile->_fileNumber);
    } else {
        adxFile = ADXF_Open(path, 0);
    }
    if (adxFile == 0) {
        IG_REPORT_ALWAYS(ERROR, ("Could not open \"%s\".", path));
        return false;
    }
    const int sectorSize = ADXT_SCT_LEN;
    const int nBufSize = sectorSize * kHeaderSectors;
    const int alignment = 64;

    void *pBuf = criMallocAligned(this, nBufSize, alignment);
    if (pBuf == 0) {
        IG_REPORT_ALWAYS(ERROR, ("Aligned malloc failed (%d bytes).", nBufSize));
        return false;
    }
    memset(pBuf, 0, nBufSize);
    ADXF_ReadNw(adxFile, nBufSize / sectorSize, pBuf);
    int stat = ADXF_GetStat(adxFile);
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
    MwsfdHdrInf hdrInfo;
    mwPlyGetHdrInf((char *)pBuf, nBufSize, &hdrInfo);
    bool isAdx;
    if (hdrInfo.valid == 0) {
        AdxtHdrInfo adxhinfo;
        ADXT_GetHdrInfo(pBuf, kAdxHeaderBytes, &adxhinfo);
        criFree(this, pBuf);
        if (adxhinfo.fmt == ADXT_FMT_ADX) {
            isAdx = true;
            mi->setType(igMovieInfo::IG_MOVIE_TYPE_AUDIO);
        } else if (adxhinfo.fmt == ADXT_FMT_AHX) {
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
        isAdx = false;
        mi->setHeight(hdrInfo.height);
    }
    if (!isAdx && (mi->getWidth() % kTileSize != 0 || mi->getHeight() % kTileSize != 0)) {
        IG_REPORT_ALWAYS(WARNING, ("On PS2, the width and height of a movie must be divisible by 16 because of macroblocking. (%d,%d)", mi->getWidth(), mi->getHeight()));
    }
    mwPlySetTimerCh(0);
    memset(&cprm, 0, sizeof(cprm));
    cprm.compoMode = MWSFD_COMPO_AUTO;
    cprm.type = MWSFD_FTYPE_SFD;
    cprm.maxBps = mi->getBitrate() == -1 ? kDefaultBitrate : mi->getBitrate();
    cprm.maxWidth = hdrInfo.width;
    cprm.maxHeight = hdrInfo.height;
    cprm.nfrmPoolWk = 2; /* frames in the work pool */
    cprm.maxStm = 1;
    cprm.workSize = mwPlyCalcWorkCprmSfd(&cprm);
    cprm.work = (char *)criMalloc(this, cprm.workSize);
    md->_mwply = mwPlyCreateSofdec(&cprm);
    md->_cprmbuf = cprm.work;
    if (_audioContext != 0) {
        if (mi->getAudioChannel() != -1) {
            mwPlySetAudioCh(md->_mwply, mi->getAudioChannel());
        }
        if (mi->getAudioVolume() != -1) {
            /* The volume, 1 to 100, as a level of 0 to 1 on a logarithmic scale; the player takes tenths of a decibel below
             * full. 0 is as loud as 1. */
            float level;
            if (mi->getAudioVolume() != 0) {
                level = log10f((float)mi->getAudioVolume()) / 2.0f;
            } else {
                level = 0.0f;
            }
            mwPlySetOutVol(md->_mwply, (int)(VOLUME_RANGE * level - VOLUME_RANGE));
        }
    }
    if (!isAdx) {
        if (afsIndex != -1) {
            afsFile = g_adxAfsFileList->get(afsIndex);
            if (mi->getLoop()) {
                mwPlyStartAfsLp(md->_mwply, afsFile->_ptNumber, afsFile->_fileNumber);
            } else {
                mwPlyStartAfs(md->_mwply, afsFile->_ptNumber, afsFile->_fileNumber);
            }
        } else if (mi->getLoop()) {
            mwPlyStartFnameLp(md->_mwply, path);
        } else {
            md->_mwply->vtbl->startFname(md->_mwply, path);
        }
    } else {
        md->_adxwork = criMalloc(this, kAdxWorkSize);
        md->_adxt = ADXT_Create(kAdxChannels, (char *)md->_adxwork, kAdxWorkSize);
        if (afsIndex != -1) {
            afsFile = g_adxAfsFileList->get(afsIndex);
            ADXT_StartAfs(md->_adxt, afsFile->_ptNumber, afsFile->_fileNumber);
        } else if (mi->getLoop()) {
            ADXT_StartFnameLp(md->_adxt, path);
        } else {
            ADXT_StartFname(md->_adxt, path);
        }
    }
    mi->setUserdata(md);
    return true;
}

/* Stops the movie and destroys its ADXT and MWPLY handles, returning their work areas. */
bool igCriMovieCodec::unloadMovie(igMovieInfo *mi) {
    igCriMovieData *md = igCriMovieData::dynamicCast(mi->getUserdata());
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
    igCriMovieData *md = igCriMovieData::dynamicCast(mi->getUserdata());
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
    igCriMovieData *md = igCriMovieData::dynamicCast(mi->getUserdata());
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
    igCriMovieData *md = igCriMovieData::dynamicCast(mi->getUserdata());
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

    igCriMovieData *md = igCriMovieData::dynamicCast(mi->getUserdata());
    bool ans = false;
    if (md != 0) {
        checkState(mi);
        if (mi->getState() != igMovieInfo::IG_MOVIE_PAUSE) {
            mwPlySwitchToIdle();
            mwPlySwitchToIdle();
            ADXM_ExecMain();
            MwsfdFrm frm;
            mwPlyGetCurFrm(md->_mwply, &frm);
            if (frm.bufadr != 0) {
                if (md->_macroFunction == 0) {
                    int tileWidth;
                    int tileHeight;
                    int tilesAcross;
                    int tilesDown;
                    igMovieInfo::getTiles(mi, tileWidth, tileHeight, tilesAcross, tilesDown);
                    md->_macroFunction = CriMovie_SubmitFrame;
                }
                ans = md->_macroFunction(mi, (const unsigned int *)frm.bufadr);
                mwPlyRelCurFrm(md->_mwply);
            }
            int stat = mwPlyGetStat(md->_mwply);
            if (stat == kMwPlyStatPlayEnd || stat == kMwPlyStatError) {
                pauseMovie(mi, igMovieInfo::IG_MOVIE_ENDED);
            }
        }
    }
    return ans;
}

void *igCriMovieCodec::criMalloc(void *userObj, unsigned int size) {
    return ((igCriMovieCodec *)userObj)->getMemoryPool()->malloc(size);
}

void *igCriMovieCodec::criMallocAligned(void *userObj, unsigned int size, unsigned char alignment) {
    return ((igCriMovieCodec *)userObj)->getMemoryPool()->mallocAligned(size, alignment);
}

void igCriMovieCodec::criFree(void *userObj, void *block) {
    ((igCriMovieCodec *)userObj)->getMemoryPool()->free(block);
}
}

