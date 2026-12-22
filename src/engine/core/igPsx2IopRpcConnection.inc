extern "C" {
#include "dw4/support/eekernel.h"
#include "dw4/sony/sif.h"
}
#include "dw4/sony/libkernl.h"

namespace Gap {
namespace Core {

/* What callWithData sends, and what it receives: _dataMemory holds one behind the other. */
enum { kRpcBufferSize = 16 };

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

/* Polls until the server answers. */
igResult igPsx2IopRpcConnection::bind(int serverId)
{
    while (true) {
        if (sceSifBindRpc(_sifData, serverId, 0) < 0) {
            return g_resultFailure;
        }
        if (_sifData->serve != 0) {
            _dataMemory = (char *)mallocAligned(2 * kRpcBufferSize, 16);
            return g_resultSuccess;
        }
    }
}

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

/* Sends the one-word `data` to RPC function `function`; with `reply` the call waits and stores the server's first word
 * there, otherwise `block` chooses between a call that waits and one whose end callback signals the semaphore. */
igResult igPsx2IopRpcConnection::callWithData(int function, int data, int *reply, bool block)
{
    WaitSema(_sema);
    *(int *)_dataMemory = data;
    int status;
    if (reply == 0) {
        SyncDCache(_dataMemory, _dataMemory + kRpcBufferSize - 1);
        if (block) {
            status = sceSifCallRpc(_sifData, function, SIF_RPCM_NOWBDC, _dataMemory, kRpcBufferSize, 0, 0, 0, 0);
            SignalSema(_sema);
        } else {
            status = sceSifCallRpc(_sifData, function, SIF_RPCM_NOWAIT | SIF_RPCM_NOWBDC, _dataMemory, kRpcBufferSize, 0, 0,
                                   rpcEndCallback, (void *)_sema);
        }
    } else {
        char *receive = _dataMemory + kRpcBufferSize;
        status = sceSifCallRpc(_sifData, function, 0, _dataMemory, kRpcBufferSize, receive, kRpcBufferSize, 0, 0);
        *reply = *(int *)receive;
        SignalSema(_sema);
    }
    return status >= 0 ? g_resultSuccess : g_resultFailure;
}

/* Calls RPC function `function` with no data; `block` waits for the server, otherwise the end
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
