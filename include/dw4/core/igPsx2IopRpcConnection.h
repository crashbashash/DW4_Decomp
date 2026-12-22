#ifndef DW4_CORE_IGPSX2IOPRPCCONNECTION_H
#define DW4_CORE_IGPSX2IOPRPCCONNECTION_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"

struct _sif_client_data;

namespace Gap {
namespace Core {
/* The line to one server on the IOP: calls a function there, with data each way, and can wait for the answer.
 * 20 bytes. */
class igPsx2IopRpcConnection : public igObject {
public:
    _sif_client_data *_sifData;                    /* +8 */
    char *_dataMemory;                             /* +12 */
    int _sema;                                     /* +16 */
    IG_OBJECT_DEFINE(igPsx2IopRpcConnection)
private:
    static igMetaField *k_sifData;
public:
    static igMetaField *k_dataMemory;
    static igMetaField *k_sema;
    virtual void initDefaults();
    virtual void releaseDefaults();
    igResult bind(int serverId);
    igResult call(int function, void *send, int sendSize, void *receive, int receiveSize, bool block);
    igResult callWithData(int function, int data, int *reply, bool block);
    igResult callNoData(int function, bool block);
private:
    static void rpcEndCallback(void *sema);
};
}
}

#endif
