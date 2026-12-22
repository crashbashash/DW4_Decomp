/* libmc.c - the memory card calls, each an RPC to mcserv.irx on the IOP (libmc.a). A call returns once it is sent;
 * sceMcSync tells when it is done and gives its result. The game's save code uses it. */
#include "dw4/sony/eeregs.h"
#include "dw4/support/eekernel.h"
#include "dw4/sony/libkernl.h"
#include "dw4/sony/sif.h"
#include "dw4/sony/libmc.h"
#include <string.h>

/* mcserv.irx's RPC function numbers; also the value of mcRunCmdNo while a call is outstanding */
#define sceMcFuncNoCardInfo (1)
#define sceMcFuncNoOpen (2)
#define sceMcFuncNoClose (3)
#define sceMcFuncNoSeek (4)
#define sceMcFuncNoRead (5)
#define sceMcFuncNoWrite (6)
#define sceMcFuncNoFlush (10)
#define sceMcFuncNoMkdir (11)
#define sceMcFuncNoChDir (12)
#define sceMcFuncNoGetDir (13)
#define sceMcFuncNoFileInfo (14)
#define sceMcFuncNoDelete (15)
#define sceMcFuncNoFormat (16)
#define sceMcFuncNoUnformat (17)
#define sceMcFuncNoEntSpace (18)
#define sceMcFuncNoRename (19)
#define sceMcFuncChgPrior (20)
#define sceMcFuncSlotMax (21)
#define sceMcFuncNoUdCheckNewCard 53
#define sceMcFuncNoInit 254

#define sceMcFileInfoCreate 0x01
#define sceMcFileInfoModify 0x02
#define sceMcFileInfoAttr 0x04
#define sceMcFileInfoName 0x10 /* sceMcRename's */

#define sceMcErrUnbind (-100)
#define sceMcErrSemapho (-200)
#define sceMcErrNullStr (-210)
#define sceMcIniOldMcserv (-120)
#define sceMcIniOldMcman (-121)

#define MC_SERVER_ID 0x80000400
/* the oldest modules this library works with: 2.10 and 2.14 */
#define MCSERV_VERSION 0x20a
#define MCMAN_VERSION 0x20e

#define MC_PATH_MAX 1024
/* sceMcOpen's mode for a directory */
#define MC_OPEN_MKDIR 0x40

/* Parameter block for every RPC that names no path. Which of the words are used depends on the call. */
typedef struct McCommand {
    int fd;
    int port;
    int slot;
    int size;
    int offset;
    unsigned int count;
    unsigned char *buffer;
    void *apdx;
    unsigned char head[16];
} McCommand;

/* Parameter block for the RPCs that name a path. */
typedef struct McPathCommand {
    int port;
    int slot;
    int flags;
    int maxent;
    void *table;
    char path[MC_PATH_MAX];
} McPathCommand;

/* What the IOP writes back for sceMcGetInfo. */
typedef struct McInfoApdx {
    int type;
    int free;
    int reserved[34];
    int format;
} McInfoApdx;

/* What the IOP writes back for sceMcRead: the unaligned head and tail of the transfer. */
typedef struct McReadApdx {
    int head_size;
    int tail_size;
    unsigned char *head_dest;
    unsigned char *tail_dest;
    unsigned char head[64];
    unsigned char tail[64];
} McReadApdx;

typedef union McApdx {
    McInfoApdx info;
    McReadApdx read;
    unsigned char raw[192];
} McApdx;

static char __ps2_libinfo__[16] = "PsIIlibmc   2810";
static int mcRunCmdNo = 0;
static int semaidRegFunc = -1; /* held from a call until sceMcSync has seen its end */
static int semaid_timerfunc = -1; /* signalled when a call has ended */

static sceSifClientData mcClientID;
static int *typeAddr;
static int *freeAddr;
static int *formAddr;
static sceMcTblGetDir buffFileInfo __attribute__((aligned(64)));
static McCommand sifParamOrd;
static McPathCommand sifParamFname;
static McApdx sifParamNext __attribute__((aligned(64)));
static char currentDir[4096] __attribute__((aligned(64)));
static int retval[16] __attribute__((aligned(64)));

/* the empty loop between two tries to bind the server */
#define BIND_SPINS 0x100000
/* what the first call answers: its result, then the versions of the two modules on the I/O processor */
enum { INIT_RESULT, INIT_MCSERV_VERSION, INIT_MCMAN_VERSION, INIT_REPLY_WORDS };

/* Creates the two semaphores, waits for a call still under way, binds mcserv.irx and checks that both modules are new
 * enough. Returns the server's result or an error of its own. */
int sceMcInit(void)
{
    struct SemaParam sema;
    int result;
    int retry;

    if (semaidRegFunc < 0) {
        sema.initCount = 1;
        sema.maxCount = 1;
        sema.option = 0;
        semaidRegFunc = CreateSema(&sema);
        sema.initCount = 0;
        sema.maxCount = 1;
        sema.option = 0;
        semaid_timerfunc = CreateSema(&sema);
    }
    sceMcSync(0, 0, 0);
    WaitSema(semaidRegFunc);
    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&mcClientID, MC_SERVER_ID, 0) < 0) {
            scePrintf("bind error libmc \n");
            while (1);
        }
        if (mcClientID.serve != 0) break;
        retry = BIND_SPINS;
        while (--retry);
    }
    result = sceSifCallRpc(&mcClientID, sceMcFuncNoInit, 0, &sifParamOrd, sizeof(sifParamOrd), retval,
                           INIT_REPLY_WORDS * sizeof(int), 0, 0);
    SignalSema(semaidRegFunc);
    if (result < 0) {
        mcClientID.serve = 0;
        return result + sceMcErrUnbind;
    }
    if (retval[INIT_MCSERV_VERSION] < MCSERV_VERSION) {
        scePrintf("libmc: too old release of mcserv.irx\n");
        mcClientID.serve = 0;
        return sceMcIniOldMcserv;
    }
    if (retval[INIT_MCMAN_VERSION] < MCMAN_VERSION) {
        scePrintf("libmc: too old release of mcman.irx\n");
        mcClientID.serve = 0;
        return sceMcIniOldMcman;
    }
    return retval[INIT_RESULT];
}

int sceMcEnd(void)
{
    if (semaidRegFunc >= 0) {
        DeleteSema(semaidRegFunc);
        semaidRegFunc = -1;
        DeleteSema(semaid_timerfunc);
    }
    return 1;
}

/* Hands out the library's insides: the answer buffer, with the semaphore's id in its last word, the number of the
 * command under way, and the RPC client. Nothing in the game calls it, and kit 3.0.3 does not have it, so the name
 * is ours. */
void *mceGetClientState(int **result, int **cmd)
{
    *result = retval;
    *cmd = &mcRunCmdNo;
    retval[15] = semaidRegFunc;
    return &mcClientID;
}

static void mceSifRpcEndFunc(void *param)
{
    iSignalSema(semaid_timerfunc);
}

/* Ends a call's sending: notes the call for sceMcSync, or on an error lets the next one through. */
static __inline__ int callSent(int result, int function)
{
    if (result == 0) {
        mcRunCmdNo = function;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* The two ways a call goes out: with sifParamOrd, or with sifParamFname when it names a path. `end` runs when the IOP
 * has answered. */
#define SEND_COMMAND(function, end, arg) \
    callSent(sceSifCallRpc(&mcClientID, function, SIF_RPCM_NOWAIT, &sifParamOrd, sizeof(sifParamOrd), retval, 4, end, \
                           arg), \
             function)
#define SEND_PATH_COMMAND(function, end, arg) \
    callSent(sceSifCallRpc(&mcClientID, function, SIF_RPCM_NOWAIT, &sifParamFname, sizeof(sifParamFname), retval, 4, \
                           end, arg), \
             function)

int sceMcChangeThreadPriority(int priority)
{
    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    sifParamOrd.count = priority;
    return SEND_COMMAND(sceMcFuncChgPrior, mceSifRpcEndFunc, 0);
}

int sceMcGetSlotMax(int port)
{
    int result;

    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    sifParamOrd.port = port;
    result = sceSifCallRpc(&mcClientID, sceMcFuncSlotMax, 0, &sifParamOrd, sizeof(sifParamOrd), retval, 4, 0, 0);
    if (result != 0) {
        SignalSema(semaidRegFunc);
        return result;
    }
    SignalSema(semaidRegFunc);
    return retval[0];
}

int sceMcOpen(int port, int slot, char *name, int mode)
{
    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return sceMcErrNullStr;
    }
    strncpy(sifParamFname.path, name, MC_PATH_MAX - 1);
    sifParamFname.port = port;
    sifParamFname.flags = mode;
    sifParamFname.slot = slot;
    sifParamFname.path[MC_PATH_MAX - 1] = 0;
    return SEND_PATH_COMMAND(sceMcFuncNoOpen, mceSifRpcEndFunc, 0);
}

int sceMcMkdir(int port, int slot, char *name)
{
    int result;

    result = sceMcOpen(port, slot, name, MC_OPEN_MKDIR);
    if (result == 0) {
        mcRunCmdNo = sceMcFuncNoMkdir;
    }
    return result;
}

int sceMcClose(int fd)
{
    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    sifParamOrd.fd = fd;
    return SEND_COMMAND(sceMcFuncNoClose, mceSifRpcEndFunc, 0);
}

int sceMcSeek(int fd, int offset, int origin)
{
    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    sifParamOrd.fd = fd;
    sifParamOrd.offset = offset;
    sifParamOrd.count = origin;
    return SEND_COMMAND(sceMcFuncNoSeek, mceSifRpcEndFunc, 0);
}

static void mceIntrReadFixAlign(void *apdx)
{
    McReadApdx *read;
    unsigned char *dest;
    int i;

    read = UNCACHED(apdx);
    if (read->head_size != 0) {
        dest = read->head_dest;
        for (i = 0; i < read->head_size; i++) *dest++ = read->head[i];
    }
    if (read->tail_size != 0) {
        dest = read->tail_dest;
        for (i = 0; i < read->tail_size; i++) *dest++ = read->tail[i];
    }
    iSignalSema(semaid_timerfunc);
}

int sceMcRead(int fd, void *buffer, int size)
{
    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    sifParamOrd.fd = fd;
    sifParamOrd.buffer = buffer;
    sifParamOrd.size = size;
    sifParamOrd.apdx = &sifParamNext;
    sceSifWriteBackDCache(buffer, size);
    sceSifWriteBackDCache(&sifParamNext, sizeof(sifParamNext));
    return SEND_COMMAND(sceMcFuncNoRead, mceIntrReadFixAlign, &sifParamNext);
}

int sceMcWrite(int fd, void *buffer, int size)
{
    unsigned char *src;
    unsigned int head;
    unsigned int i;

    src = buffer;
    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    sifParamOrd.fd = fd;
    if (size <= 16) {
        sifParamOrd.count = size;
        sifParamOrd.size = 0;
        sifParamOrd.buffer = 0;
    } else {
        head = (((int)src - 1) & 0xfffffff0) + 16 - (int)src;
        sifParamOrd.count = head;
        sifParamOrd.size = size - head;
        sifParamOrd.buffer = src + head;
    }
    for (i = 0; i < sifParamOrd.count; i++) sifParamOrd.head[i] = src[i];
    FlushCache(0);
    return SEND_COMMAND(sceMcFuncNoWrite, mceSifRpcEndFunc, 0);
}

int sceMcSync(int mode, int *cmd, int *result)
{
    /* matching construct: until it is turned round it says that the call still runs; as two variables
     * 4 bytes are missing */
    int finished;

    if (mcRunCmdNo == 0) return -1;
    finished = 0;
    if (PollSema(semaid_timerfunc) < 0) finished = 1;
    if (mode == 0 && finished) {
        WaitSema(semaid_timerfunc);
        finished = 0;
    }
    finished = !finished;
    if (cmd) *cmd = mcRunCmdNo;
    if (finished) {
        mcRunCmdNo = 0;
        if (result) *result = retval[0];
        SignalSema(semaidRegFunc);
    }
    return finished;
}

static void mceGetInfoApdx(void *apdx)
{
    McInfoApdx *info;

    info = UNCACHED(apdx);
    if (typeAddr) *typeAddr = info->type;
    if (freeAddr) *freeAddr = info->free;
    if (formAddr) *formAddr = info->format;
    iSignalSema(semaid_timerfunc);
}

/* Asks what card is in a slot: its type, the free clusters and whether it is formatted, each only if its pointer is
 * not 0. The call only starts the question. The I/O processor writes the answer into sifParamNext, and
 * mceGetInfoApdx puts it where the pointers say when it has come; sceMcSync tells. */
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format)
{
    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    sifParamOrd.apdx = &sifParamNext;
    /* the command's fields are used as flags here: which of the three are wanted */
    if (type) sifParamOrd.count = 1; else sifParamOrd.count = 0;
    if (free) sifParamOrd.offset = 1; else sifParamOrd.offset = 0;
    if (format) sifParamOrd.size = 1; else sifParamOrd.size = 0;
    typeAddr = type;
    freeAddr = free;
    formAddr = format;
    sceSifWriteBackDCache(&sifParamNext, sizeof(sifParamNext));
    return SEND_COMMAND(sceMcFuncNoCardInfo, mceGetInfoApdx, &sifParamNext);
}

int sceMcUdCheckNewCard(void)
{
    if (sceSifCallRpc(&mcClientID, sceMcFuncNoUdCheckNewCard, 0, &sifParamOrd, sizeof(sifParamOrd), retval, 4,
                      mceSifRpcEndFunc, 0)) {
        scePrintf("sceMcUdCheckNewCard RPC faild\n");
        return -1;
    }
    return retval[0];
}

int sceMcGetDir(int port, int slot, char *name, int mode, int maxent, sceMcTblGetDir *table)
{
    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return sceMcErrNullStr;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.flags = mode;
    sifParamFname.maxent = maxent;
    sifParamFname.table = table;
    strncpy(sifParamFname.path, name, MC_PATH_MAX - 1);
    sifParamFname.path[MC_PATH_MAX - 1] = 0;
    if (maxent >= 0) sceSifWriteBackDCache(table, maxent * sizeof(sceMcTblGetDir));
    return SEND_PATH_COMMAND(sceMcFuncNoGetDir, mceSifRpcEndFunc, 0);
}

static void mceStorePwd(void *arg)
{
    char *dir = arg;
    unsigned int length;

    if (dir) {
        if (strlen((char *)UNCACHED(currentDir)) < MC_PATH_MAX) {
            length = strlen((char *)UNCACHED(currentDir));
        } else {
            length = MC_PATH_MAX - 1;
        }
        memcpy(dir, (char *)UNCACHED(currentDir), length);
        dir[length] = 0;
    }
    iSignalSema(semaid_timerfunc);
}

int sceMcChdir(int port, int slot, char *name, char *dir)
{
    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return sceMcErrNullStr;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.table = currentDir;
    strncpy(sifParamFname.path, name, MC_PATH_MAX - 1);
    sifParamFname.path[MC_PATH_MAX - 1] = 0;
    sceSifWriteBackDCache(currentDir, MC_PATH_MAX);
    return SEND_PATH_COMMAND(sceMcFuncNoChDir, mceStorePwd, dir);
}

int sceMcFormat(int port, int slot)
{
    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    return SEND_COMMAND(sceMcFuncNoFormat, mceSifRpcEndFunc, 0);
}

int sceMcDelete(int port, int slot, char *name)
{
    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return sceMcErrNullStr;
    }
    strncpy(sifParamFname.path, name, MC_PATH_MAX - 1);
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.path[MC_PATH_MAX - 1] = 0;
    sifParamFname.flags = 0;
    return SEND_PATH_COMMAND(sceMcFuncNoDelete, mceSifRpcEndFunc, 0);
}

int sceMcFlush(int fd)
{
    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    sifParamOrd.fd = fd;
    return SEND_COMMAND(sceMcFuncNoFlush, mceSifRpcEndFunc, 0);
}

int sceMcSetFileInfo(int port, int slot, char *name, sceMcTblGetDir *info, unsigned int flags)
{
    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return sceMcErrNullStr;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    flags &= sceMcFileInfoCreate | sceMcFileInfoModify | sceMcFileInfoAttr;
    sifParamFname.flags = flags;
    buffFileInfo = *info;
    sifParamFname.table = &buffFileInfo;
    strncpy(sifParamFname.path, name, MC_PATH_MAX - 1);
    sifParamFname.path[MC_PATH_MAX - 1] = 0;
    FlushCache(0);
    return SEND_PATH_COMMAND(sceMcFuncNoFileInfo, mceSifRpcEndFunc, 0);
}

int sceMcRename(int port, int slot, char *name, char *newname)
{
    int result;

    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    if (name == 0 || *name == 0 || newname == 0) {
        SignalSema(semaidRegFunc);
        return sceMcErrNullStr;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.flags = sceMcFileInfoName;
    strncpy(sifParamFname.path, name, MC_PATH_MAX - 1);
    sifParamFname.path[MC_PATH_MAX - 1] = 0;
    strncpy((char *)buffFileInfo.EntryName, newname, sizeof(buffFileInfo.EntryName));
    buffFileInfo.EntryName[sizeof(buffFileInfo.EntryName) - 1] = 0;
    sifParamFname.table = &buffFileInfo;
    FlushCache(0);
    result = sceSifCallRpc(&mcClientID, sceMcFuncNoFileInfo, SIF_RPCM_NOWAIT, &sifParamFname, sizeof(sifParamFname),
                           retval, 4, mceSifRpcEndFunc, 0);
    return callSent(result, sceMcFuncNoRename);
}

int sceMcUnformat(int port, int slot)
{
    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    return SEND_COMMAND(sceMcFuncNoUnformat, mceSifRpcEndFunc, 0);
}

int sceMcGetEntSpace(int port, int slot, char *name)
{
    if (mcClientID.serve == 0) return sceMcErrUnbind;
    if (PollSema(semaidRegFunc) < 0) return sceMcErrSemapho;
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return sceMcErrNullStr;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    strncpy(sifParamFname.path, name, MC_PATH_MAX - 1);
    sifParamFname.path[MC_PATH_MAX - 1] = 0;
    return SEND_PATH_COMMAND(sceMcFuncNoEntSpace, mceSifRpcEndFunc, 0);
}
