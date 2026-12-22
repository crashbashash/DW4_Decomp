extern "C" {
#include "dw4/support/eekernel.h"
#include "dw4/sony/sif.h"
}
#include "dw4/sony/libkernl.h"

namespace Gap {
namespace Core {

/* Allocate the SIF client block and create the connection's semaphore, initially free. */
/* The semaphore is free at first. */
void igPsx2IopRpcConnection::initDefaults()
{
    _sifData = (sceSifClientData *)malloc(sizeof(sceSifClientData));
    SemaParam param = { 0, 1, 1, 0, 0, 0 };
    _sema = CreateSema(&param);
}

void igPsx2IopRpcConnection::releaseDefaults()
{
    if (_dataMemory != 0) {
        WaitSema(_sema);
        free(_dataMemory);
    }
    free(_sifData);
    DeleteSema(_sema);
}

/* Binds the SIF client to RPC server `serverId`, polling until the server answers. */
/* Polls until the server answers. */
igResult igPsx2IopRpcConnection::bind(int serverId)
{
    while (true) {
        if (sceSifBindRpc(_sifData, serverId, 0) < 0) {
            return g_resultFailure;
        }
        if (_sifData->serve != 0) {
            _dataMemory = (char *)mallocAligned(0x20, 0x10);
            return g_resultSuccess;
        }
    }
}

/* Calls RPC function `function` with the 16-byte-aligned send and receive buffers; a call with
 * neither a receive buffer nor `wait` returns at once and its end callback releases the
 * semaphore. */
/* Both buffers and their sizes are multiples of 16 bytes. A call that neither blocks nor receives anything returns at
 * once, and its end releases the semaphore. */
igResult igPsx2IopRpcConnection::call(int function, void *send, int sendSize, void *receive, int receiveSize, bool block)
{
    if ((int)send & 0xF) {
        return g_resultFailure;
    }
    if (sendSize & 0xF) {
        return g_resultFailure;
    }
    if ((int)receive & 0xF) {
        return g_resultFailure;
    }
    if (receiveSize & 0xF) {
        return g_resultFailure;
    }
    WaitSema(_sema);
    int status;
    if (receive == 0 && !block) {
        status = sceSifCallRpc(_sifData, function, SIF_RPCM_NOWAIT, send, sendSize, 0, 0, rpcEndCallback, (void *)_sema);
    } else {
        status = sceSifCallRpc(_sifData, function, 0, send, sendSize, receive, receiveSize, 0, 0);
        SignalSema(_sema);
    }
    return status >= 0 ? g_resultSuccess : g_resultFailure;
}

/* Sends the one-word `data` to RPC function `function`; with `reply` the call waits and stores the
 * server's first word there, otherwise `noWait` chooses between a fire-and-forget call and one
 * whose end callback signals the semaphore. */
/* Sends one word; with `reply` the call waits for the server's word. */
igResult igPsx2IopRpcConnection::callWithData(int function, int data, int *reply, bool block)
{
    WaitSema(_sema);
    *(int *)_dataMemory = data;
    int status;
    if (reply == 0) {
        SyncDCache(_dataMemory, _dataMemory + 0xF);
        if (block) {
            status = sceSifCallRpc(_sifData, function, SIF_RPCM_NOWBDC, _dataMemory, 0x10, 0, 0, 0, 0);
            SignalSema(_sema);
        } else {
            status = sceSifCallRpc(_sifData, function, SIF_RPCM_NOWAIT | SIF_RPCM_NOWBDC, _dataMemory, 0x10, 0, 0,
                                   rpcEndCallback, (void *)_sema);
        }
    } else {
        char *receive = _dataMemory + 0x10;
        status = sceSifCallRpc(_sifData, function, 0, _dataMemory, 0x10, receive, 0x10, 0, 0);
        *reply = *(int *)receive;
        SignalSema(_sema);
    }
    return status >= 0 ? g_resultSuccess : g_resultFailure;
}

/* Calls RPC function `function` with no data; `blocking` waits for the server, otherwise the end
 * callback releases the semaphore. */
igResult igPsx2IopRpcConnection::callNoData(int function, bool block)
{
    WaitSema(_sema);
    int status;
    if (block) {
        status = sceSifCallRpc(_sifData, function, SIF_RPCM_NOWBDC, 0, 0, 0, 0, 0, 0);
        SignalSema(_sema);
    } else {
        status = sceSifCallRpc(_sifData, function, SIF_RPCM_NOWAIT | SIF_RPCM_NOWBDC, 0, 0, 0, 0, rpcEndCallback, (void *)_sema);
    }
    return status >= 0 ? g_resultSuccess : g_resultFailure;
}

/* The SIF end function of a call that does not wait: its parameter is the connection's semaphore. */
void igPsx2IopRpcConnection::rpcEndCallback(void *sema)
{
    iSignalSema((int)sema);
}
}
}
