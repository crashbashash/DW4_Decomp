#ifndef DW4_CORE_IGREPORTHANDLER_H
#define DW4_CORE_IGREPORTHANDLER_H

#include <stdarg.h>

/* What a report answers: go on, break in the debugger (this build has none to break in), or report it no more. */
#define IG_REPORT_RETURN_CONTINUE 0
#define IG_REPORT_RETURN_DEBUG 1
#define IG_REPORT_RETURN_NOT_AGAIN 2

/* One function per kind of report (alchemy-kit_202309 igCore/igCReportHandler.h). */
extern "C" {
int igReportError(const char *format, ...);
int igReportWarning(const char *format, ...);
int igReportNotice(const char *format, ...);
int igReportInfo(const char *format, ...);
int igReportDetail(const char *format, ...);
}

/* The kit's report macros (alchemy-kit_202309 igCore/igReportHandlerMacros.h): IG_REPORT_ALWAYS(WARNING, ("%d tiles", n))
 * reports until the answer is not to report this place again. */
#define IG_PRIVATE_REPORT_MACRO(Type, X) \
    { \
        static bool igonce; \
        if (!igonce) { \
            int igret = ::igReport##Type X; \
            if (igret == IG_REPORT_RETURN_DEBUG) { \
            } else if (igret == IG_REPORT_RETURN_NOT_AGAIN) { \
                igonce = true; \
            } \
        } \
    }
#define IG_PRIVATE_REPORT_ERROR(X) IG_PRIVATE_REPORT_MACRO(Error, X)
#define IG_PRIVATE_REPORT_WARNING(X) IG_PRIVATE_REPORT_MACRO(Warning, X)
#define IG_PRIVATE_REPORT_NOTICE(X) IG_PRIVATE_REPORT_MACRO(Notice, X)
#define IG_PRIVATE_REPORT_INFO(X) IG_PRIVATE_REPORT_MACRO(Info, X)
#define IG_PRIVATE_REPORT_DETAIL(X) IG_PRIVATE_REPORT_MACRO(Detail, X)
#define IG_REPORT_ALWAYS(reportType, string) IG_PRIVATE_REPORT_##reportType(string)

namespace Gap {
namespace Core {

/* The reports' one way out (alchemy-kit_202309 igCore/igReportHandler.h): a handler, by default one that prints the
 * reports up to a level. */
class igReportHandler {
public:
    enum ReportType { kInternalError, kError, kWarning, kDeprecated, kNotice, kInfo, kDetail };
    typedef int(igReportHandlerFunction)(ReportType reportType, const char *reportMessage);
    static int reportVaList(ReportType reportType, const char *format, va_list ap);
    static void checkIniFile();
    static void arkCoreExit();

private:
    static int defaultReportHandler(ReportType reportType, const char *reportString);
    static bool _AssertOnErrors;
    static ReportType _ReportLevel;
    static igReportHandlerFunction *_Handler;
    static bool _CoreInited;
};
}
}

#endif
