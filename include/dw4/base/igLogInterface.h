#ifndef DW4_BASE_IGLOGINTERFACE_H
#define DW4_BASE_IGLOGINTERFACE_H

#include "dw4/base/igInterface.h"
#include "dw4/core/igObjectMacros.h"
#include <stdarg.h>

namespace Gap {
namespace Opt {
/* Prints messages, or keeps silent. 36 bytes. */
class igLogInterface : public igInterface {
public:
    bool _verbose;                                 /* +32 */
    char _pad33[3];
    IG_OBJECT_DEFINE(igLogInterface)
private:
    static igMetaField *k_verbose;
public:
    virtual bool fflush(void *stream);
    virtual int vprintf(const char *format, va_list args);
};
}
}

#endif
