/* libmtap.c - the multitap calls, each an RPC to mtapman.irx on the IOP (libmtap.a). The game's controller code uses it
 * for four players. */
#include "dw4/sony/sif.h"
#include "dw4/sony/libkernl.h"
#include "dw4/sony/libmtap.h"

/* mtapman.irx's RPC servers, one per call, each with the one function 1 */
#define MTAP_PORT_OPEN 0x80000901
#define MTAP_PORT_CLOSE 0x80000902
#define MTAP_GET_CONNECTION 0x80000903
#define MTAP_CHANGE_THREAD_PRIORITY 0x80000904
#define MTAP_GET_MOD_VERSION 0x80000905

#define MTAP_CALL 1

#define LIBMTAP_VERSION_MAJOR 3
#define LIBMTAP_VERSION_MINOR 0

static sceSifClientData open_client;
static sceSifClientData close_client;
static sceSifClientData connection_client;
static sceSifClientData priority_client;
static sceSifClientData version_client;
static int sif_buffer[32] __attribute__((aligned(64)));

/* Sony's debug library prints here */
static void debug_printf(const char *format, ...)
{
}

/* Binds one of mtapman's servers, trying until it is there; sceMtapInit fails when the bind itself does. */
#define BIND_SERVER(client, server) \
    while (1) { \
        if (sceSifBindRpc(&(client), server, 0) < 0) { \
            debug_printf("libmtap: bind failed\n"); \
            return 0; \
        } \
        if ((client).serve != 0) break; \
        spins = 0x10000; \
        while (spins--); \
    }

int sceMtapInit(void)
{
    int spins;
    int version;

    sceSifInitRpc(0);
    BIND_SERVER(open_client, MTAP_PORT_OPEN)
    BIND_SERVER(close_client, MTAP_PORT_CLOSE)
    BIND_SERVER(connection_client, MTAP_GET_CONNECTION)
    BIND_SERVER(priority_client, MTAP_CHANGE_THREAD_PRIORITY)
    BIND_SERVER(version_client, MTAP_GET_MOD_VERSION)
    version = sceMtapGetModVersion();
    if (version >> 8 != LIBMTAP_VERSION_MAJOR) {
        scePrintf("libmtap: Module version mismatch ");
        scePrintf("[libmtap.a = %d.%d, mtapman.irx = %d.%d]\n", LIBMTAP_VERSION_MAJOR,
                     LIBMTAP_VERSION_MINOR, version >> 8, version & 0xff);
        return 0;
    }
    return 1;
}

/* Sends sif_buffer's words and takes the answer into them. */
static __inline__ int mtapCall(sceSifClientData *client)
{
    return sceSifCallRpc(client, MTAP_CALL, 0, sif_buffer, sizeof(sif_buffer), sif_buffer, sizeof(sif_buffer), 0, 0);
}

int sceMtapPortOpen(int port)
{
    sif_buffer[0] = port;
    if (mtapCall(&open_client) < 0) {
        debug_printf("sceMtapPortOpen: rpc error\n");
        return 0;
    }
    return sif_buffer[1];
}

int sceMtapPortClose(int port)
{
    sif_buffer[0] = port;
    if (mtapCall(&close_client) < 0) {
        debug_printf("sceMtapPortClose: rpc error\n");
        return 0;
    }
    return sif_buffer[1];
}

int sceMtapGetConnection(int port)
{
    sif_buffer[0] = port;
    if (mtapCall(&connection_client) < 0) {
        debug_printf("sceMtapGetConnection: rpc error\n");
        return 0;
    }
    return sif_buffer[1];
}

int sceMtapChangeThreadPriority(int high_priority, int low_priority)
{
    sif_buffer[0] = high_priority;
    sif_buffer[1] = low_priority;
    if (mtapCall(&priority_client) < 0) {
        debug_printf("sceMtapChangeThreadPriority: rpc error\n");
        return 0;
    }
    return sif_buffer[2];
}

int sceMtapGetModVersion(void)
{
    if (mtapCall(&version_client) < 0) {
        debug_printf("sceMtapGetModVersion: rpc error\n");
        return 0;
    }
    return sif_buffer[0];
}
