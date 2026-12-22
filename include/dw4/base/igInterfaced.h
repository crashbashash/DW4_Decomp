#ifndef DW4_BASE_IGINTERFACED_H
#define DW4_BASE_IGINTERFACED_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* An object that can use the library's services: optimisations, items, listeners, messages, locks and the log.
 * 32 bytes. */
class igInterfaced : public igObject {
public:
    igOptInterface *_optInterface;                 /* +8 */
    igItemInterface *_itemInterface;               /* +12 */
    igListenerInterface *_listenerInterface;       /* +16 */
    igMessageInterface *_messageInterface;         /* +20 */
    igLockInterface *_lockInterface;               /* +24 */
    igLogInterface *_logInterface;                 /* +28 */
    IG_ABSTRACT_OBJECT_DEFINE(igInterfaced)
private:
    static igMetaField *k_optInterface;
public:
    static igMetaField *k_itemInterface;
    static igMetaField *k_listenerInterface;
    static igMetaField *k_messageInterface;
    static igMetaField *k_lockInterface;
    static igMetaField *k_logInterface;
    virtual int printf(const char *format, ...);
    virtual bool fflush(void *stream);
    virtual void setVerbose();
    virtual void setSilent();
protected:
    void setupInterfaced(igInterfaced *interfaced);
};
}
}

#endif
