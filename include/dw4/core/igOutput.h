#ifndef DW4_CORE_IGOUTPUT_H
#define DW4_CORE_IGOUTPUT_H

#include <stdarg.h>
#include "dw4/core/igReportHandler.h"

namespace Gap {
namespace Core {
class igFile;

/* Where the engine prints (alchemy-kit_202309 igCore/igOutput.h): standard output and error, each to a file when one
 * is set, to the console, or to both. */
class igOutput {
private:
    static igFile *_StdOut;
    static igFile *_StdErr;
    static bool _FileForStdOut;
    static bool _PrintfForStdOut;
    static bool _FileForStdErr;
    static bool _FprintfForStdErr;

public:
    enum ReturnType {
        kContinue = IG_REPORT_RETURN_CONTINUE,
        kDebug = IG_REPORT_RETURN_DEBUG,
        kNotAgain = IG_REPORT_RETURN_NOT_AGAIN
    };
    static void setStandardOutFile(igFile *file);
    static void setStandardErrorFile(igFile *file);
    static void toStandardOut(const char *format, ...);
    static void toStandardOutVaList(const char *format, va_list ap);
    static void toStandardError(const char *format, ...);
    static void toStandardErrorVaList(const char *format, va_list ap);
    static void flushStandardOut();
    static void flushStandardError();
    static inline void setUsePrintfForStandardOut(bool usePrintf) { _PrintfForStdOut = usePrintf; }
};
}
}

#define IG_PRINTF(string) \
    { \
        Gap::Core::igOutput::toStandardOut string; \
        Gap::Core::igOutput::flushStandardOut(); \
    }

#endif
