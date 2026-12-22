#ifndef DW4_CORE_IGCALLSTACKTRACER_H
#define DW4_CORE_IGCALLSTACKTRACER_H

#include "dw4/core/igUnsignedIntListNoClean.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"

namespace Gap {
namespace Core {
/* Reads the current call stack and makes text of its addresses. The platform's subclass does the reading. 20 bytes. */
class igCallStackTracer : public igUnsignedIntListNoClean {
public:
    IG_OBJECT_DEFINE(igCallStackTracer)
    virtual igCallStack traceCallStack(unsigned int numLevels, unsigned int startLevel);
    virtual bool supportsSymbols();
    virtual igResult ConvertAddressToString(igCodeAddress address, const char *format, char *output, int maxLength);
    virtual igResult ConvertAddressToComponents(igCodeAddress address, char *symbolName, int symbolNameMaxLen, int &symbolOffset, char *sourceFileName, int sourceFileNameMaxLen, int &sourceLine);
    virtual igResult FormatLocationString(igCodeAddress address, const char *symbolName, int symbolOffset, const char *sourceFileName, int sourceLine, const char *format, char *output, int maxLength);
    static const char *_DefaultFormat;
    virtual void preExitSetup();
    virtual void inExitSetup();
};
}
}

#endif
