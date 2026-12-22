/* eeloadfile.c - libkernl's client of the IOP loadfile server: loads, starts, stops and finds IOP
 * modules, loads EE ELF files, and reads and writes IOP memory words. Every call that
 * asks the server binds it first and sends its request from one buffer, which the reply overwrites. */
#include "dw4/sony/sif.h"
#include "dw4/sony/sifdev.h"
#include "dw4/sony/libkernl.h"
#include <string.h>

#define LF_SERVER 0x80000006

/* the loadfile server's RPC functions */
#define LF_SET_ADDR 2
#define LF_GET_ADDR 3
#define LF_LOAD_MODULE_BUFFER 6
#define LF_STOP_MODULE 7
#define LF_UNLOAD_MODULE 8
#define LF_SEARCH_MODULE_BY_NAME 9
#define LF_SEARCH_MODULE_BY_ADDRESS 10
#define LF_VERSION 255

/* _sceSifLoadModule's and _sceSifLoadElfPart's command */
#define LF_LOAD_MODULE 0
#define LF_LOAD_ELF 1

#define LF_PATH_MAX 252
#define LF_ARG_MAX 252

#define LF_ERR_BIND 0xFFFF0000
#define LF_ERR_RPC 0xFFFEFFFF
#define LF_ERR_TYPE 0xFFFEFFFE
#define LF_ERR_LOAD 0xFFFEFFFD
#define LF_ERR_VERSION 0xFFFEFFFC

/* The module and ELF requests. On the way out the first two words carry the call's arguments; the
 * reply puts the server's result and the module's own result there. */
typedef struct {
    int result;
    int modres;
    char path[LF_PATH_MAX];
    char args[LF_ARG_MAX];
} LfModuleRequest;

/* A module argument block copied whole when it fills the request. */
typedef struct {
    char bytes[LF_ARG_MAX];
} LfArgs;

/* the server's version, four characters compared with libkernl's own */
typedef struct {
    char text[4];
} LfVersion;

/* how much of the request the reply overwrites, in bytes: the server's result, that and the module's, or an ELF's four
 * words, of which the entry point and gp are used */
#define LF_REPLY_RESULT 4
#define LF_REPLY_BOTH 8
#define LF_REPLY_ELF 16

typedef union {
    unsigned char b;
    unsigned short h;
    unsigned int w;
} LfWord;

/* the width of a word of IOP memory */
enum { LF_BYTE, LF_HALF, LF_WORD };

/* sceSifGetIopAddr/sceSifSetIopAddr: an IOP address and the width of the word at it */
typedef struct {
    LfWord addr;
    int type;
    LfWord value;
    int pad[5];
} LfAddrRequest;

/* the one send buffer every request shares */
typedef union {
    LfModuleRequest module;
    LfAddrRequest addr;
} LfSendData;

/* negative until the server is bound */
static int _bind_check = -1;
/* the version text that matches any */
static char *_lfwildcard = "....";
static LfSendData _senddata __attribute__((aligned(64)));
static sceSifClientData cd;
static LfVersion _lfversion;

int _lf_bind(void)
{
    if (_bind_check < 0) {
        while (1) {
            if (sceSifBindRpc(&cd, LF_SERVER, 0) < 0) {
                return -1;
            }
            if (cd.serve != 0) {
                _bind_check = 0;
                if (sceSifCallRpc(&cd, LF_VERSION, 0, 0, 0, &_senddata, 4, 0, 0) < 0) {
                    return LF_ERR_RPC;
                }
                _lfversion = *(LfVersion *)&_senddata;
                return 0;
            }
            waitBeforeRetry();
        }
    }
    return 0;
}

/* Nonzero when loadfile's version differs from libkernl's and neither is the wildcard. */
int _lf_version(void)
{
    char *expected = &__ps2_klibinfo__[KLIB_VERSION_AT];
    char *version = _lfversion.text;
    int result = 0;
    if (memcmp(version, expected, sizeof(LfVersion)) != 0 && memcmp(version, _lfwildcard, sizeof(LfVersion)) != 0) {
        result = memcmp(expected, _lfwildcard, sizeof(LfVersion)) != 0;
    }
    return result;
}

int sceSifLoadFileReset(void)
{
    _bind_check = -1;
    memset(&_lfversion, 0, sizeof(LfVersion));
    return 0;
}

/* a call's first step: ends it when the server cannot be bound or is of another version */
#define LF_CHECK_SERVER() \
    if (_lf_bind() < 0) { \
        return LF_ERR_BIND; \
    } \
    if (_lf_version() != 0) { \
        return LF_ERR_VERSION; \
    }

/* Puts the module's arguments in the request, cut to what it holds, and their size in `size`. */
#define LF_COPY_ARGS(size) \
    if (arglen > LF_ARG_MAX) { \
        *(LfArgs *)_senddata.module.args = *(const LfArgs *)args; \
        size = LF_ARG_MAX; \
    } else { \
        memcpy(_senddata.module.args, args, arglen); \
        size = arglen; \
    }

/* Loads and starts a module that lies in the I/O processor's memory at `addr`. */
int _sceSifLoadModuleBuffer(void *addr, int arglen, const char *args, int *modres)
{
    int result;
    LF_CHECK_SERVER();
    _senddata.module.result = (int)addr;
    if (args != 0) {
        LF_COPY_ARGS(_senddata.module.modres);
    } else {
        _senddata.module.modres = 0;
    }
    if (sceSifCallRpc(&cd, LF_LOAD_MODULE_BUFFER, 0, &_senddata, sizeof(LfModuleRequest), &_senddata, LF_REPLY_BOTH,
                      0, 0) < 0) {
        return LF_ERR_RPC;
    }
    result = _senddata.module.result;
    *modres = _senddata.module.modres;
    return result;
}

int sceSifStopModule(int modid, int arglen, const char *args, int *modres)
{
    int result;
    LF_CHECK_SERVER();
    _senddata.module.result = modid;
    if (args != 0) {
        LF_COPY_ARGS(_senddata.module.modres);
    } else {
        _senddata.module.modres = 0;
    }
    if (sceSifCallRpc(&cd, LF_STOP_MODULE, 0, &_senddata, sizeof(LfModuleRequest), &_senddata, LF_REPLY_BOTH, 0,
                      0) < 0) {
        return LF_ERR_RPC;
    }
    result = _senddata.module.result;
    *modres = _senddata.module.modres;
    return result;
}

/* Removes a module; only its id is sent. */
int sceSifUnloadModule(int modid)
{
    LF_CHECK_SERVER();
    _senddata.module.result = modid;
    if (sceSifCallRpc(&cd, LF_UNLOAD_MODULE, 0, &_senddata, sizeof(int), &_senddata, LF_REPLY_RESULT, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return _senddata.module.result;
}

int sceSifSearchModuleByName(const char *name)
{
    LF_CHECK_SERVER();
    strncpy(_senddata.module.path, name, LF_PATH_MAX);
    _senddata.module.path[LF_PATH_MAX - 1] = 0;
    if (sceSifCallRpc(&cd, LF_SEARCH_MODULE_BY_NAME, 0, &_senddata, sizeof(LfModuleRequest), &_senddata,
                      LF_REPLY_RESULT, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return _senddata.module.result;
}

int sceSifSearchModuleByAddress(const void *addr)
{
    LF_CHECK_SERVER();
    _senddata.module.result = (int)addr;
    if (sceSifCallRpc(&cd, LF_SEARCH_MODULE_BY_ADDRESS, 0, &_senddata, sizeof(int), &_senddata, LF_REPLY_RESULT, 0,
                      0) < 0) {
        return LF_ERR_RPC;
    }
    return _senddata.module.result;
}

int sceSifLoadModuleBuffer(void *addr, int arglen, const char *args)
{
    int modres;
    return _sceSifLoadModuleBuffer(addr, arglen, args, &modres);
}

int sceSifLoadStartModuleBuffer(void *addr, int arglen, const char *args, int *modres)
{
    return _sceSifLoadModuleBuffer(addr, arglen, args, modres);
}

/* Loads and starts the module in a file. */
int _sceSifLoadModule(const char *path, int arglen, const char *args, int *modres, int cmd)
{
    int result;
    LF_CHECK_SERVER();
    strncpy(_senddata.module.path, path, LF_PATH_MAX);
    _senddata.module.path[LF_PATH_MAX - 1] = 0;
    if (args != 0) {
        LF_COPY_ARGS(_senddata.module.result);
    } else {
        _senddata.module.args[0] = 0;
        _senddata.module.result = 0;
    }
    if (sceSifCallRpc(&cd, cmd, 0, &_senddata, sizeof(LfModuleRequest), &_senddata, LF_REPLY_BOTH, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    result = _senddata.module.result;
    *modres = _senddata.module.modres;
    return result;
}

int sceSifLoadModule(const char *path, int arglen, const char *args)
{
    int modres;
    return _sceSifLoadModule(path, arglen, args, &modres, LF_LOAD_MODULE);
}

int sceSifLoadStartModule(const char *path, int arglen, const char *args, int *modres)
{
    return _sceSifLoadModule(path, arglen, args, modres, LF_LOAD_MODULE);
}

/* the ELF's entry point and gp */
typedef struct {
    int epc;
    int gp;
} LfElfData;

/* Loads a section of an ELF file into this processor's memory; `data` receives the entry point and gp. */
int _sceSifLoadElfPart(const char *path, const char *section, LfElfData *data, int cmd)
{
    LF_CHECK_SERVER();
    strncpy(_senddata.module.path, path, LF_PATH_MAX);
    _senddata.module.path[LF_PATH_MAX - 1] = 0;
    strncpy(_senddata.module.args, section, LF_ARG_MAX);
    _senddata.module.args[LF_ARG_MAX - 1] = 0;
    if (sceSifCallRpc(&cd, cmd, 0, &_senddata, sizeof(LfModuleRequest), &_senddata, LF_REPLY_ELF, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    if (_senddata.module.result == 0) {
        return LF_ERR_LOAD;
    }
    data->epc = _senddata.module.result;
    data->gp = _senddata.module.modres;
    return 0;
}

int sceSifLoadElfPart(const char *path, const char *section, LfElfData *data)
{
    return _sceSifLoadElfPart(path, section, data, LF_LOAD_ELF);
}

int sceSifLoadElf(const char *path, LfElfData *data)
{
    return _sceSifLoadElfPart(path, "all", data, LF_LOAD_ELF);
}

int sceSifGetIopAddr(unsigned int addr, void *value, unsigned int type)
{
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (type > LF_WORD) {
        return LF_ERR_TYPE;
    }
    _senddata.addr.addr.w = addr;
    _senddata.addr.type = type;
    if (sceSifCallRpc(&cd, LF_GET_ADDR, 0, &_senddata, sizeof(LfAddrRequest), &_senddata, sizeof(LfAddrRequest), 0,
                      0) < 0) {
        return LF_ERR_RPC;
    }
    if (type == LF_BYTE) {
        *(unsigned char *)value = _senddata.addr.addr.b;
    } else if (type == LF_HALF) {
        *(unsigned short *)value = _senddata.addr.addr.h;
    } else if (type == LF_WORD) {
        *(unsigned int *)value = _senddata.addr.addr.w;
    } else {
        return LF_ERR_TYPE;
    }
    return 0;
}

int sceSifSetIopAddr(unsigned int addr, void *value, int type)
{
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    _senddata.addr.addr.w = addr;
    _senddata.addr.type = type;
    if (type == LF_BYTE) {
        _senddata.addr.value.b = *(unsigned char *)value;
    } else if (type == LF_HALF) {
        _senddata.addr.value.h = *(unsigned short *)value;
    } else if (type == LF_WORD) {
        _senddata.addr.value.w = *(unsigned int *)value;
    } else {
        return LF_ERR_TYPE;
    }
    if (sceSifCallRpc(&cd, LF_SET_ADDR, 0, &_senddata, sizeof(LfAddrRequest), &_senddata, 16, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return 0;
}
