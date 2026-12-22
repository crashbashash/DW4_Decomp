#ifndef DW4_IGREPORT_H
#define DW4_IGREPORT_H

#ifdef __cplusplus
extern "C" {
#endif

extern unsigned char g_reportEchoToStdout;

/* Reports an informational message; returns the report handler's answer (2: ignore further ones). */
int igReport_Info(const char *format, ...);
int igReportError(const char *format, ...);
int igReportNotice(const char *format, ...);
int igReport_Warning(const char *format, ...);
void igReport_Printf(const char *format, ...);
void igReport_Flush(void);

#ifdef __cplusplus
}
#endif

/* What a report answers: go on, break in the debugger (this build has none to break in), or report it no more. */
#define IG_REPORT_RETURN_CONTINUE 0
#define IG_REPORT_RETURN_DEBUG 1
#define IG_REPORT_RETURN_NOT_AGAIN 2

/* The kit's report macros (alchemy-kit_202309 igCore/igReportHandlerMacros.h): IG_REPORT_ALWAYS(WARNING, ("%d tiles", n))
 * reports until the answer is not to report this place again. */
#define IG_PRIVATE_REPORT_MACRO(function, X) \
    { \
        static bool igonce; \
        if (!igonce) { \
            int igret = function X; \
            if (igret == IG_REPORT_RETURN_DEBUG) { \
            } else if (igret == IG_REPORT_RETURN_NOT_AGAIN) { \
                igonce = true; \
            } \
        } \
    }
#define IG_PRIVATE_REPORT_ERROR(X) IG_PRIVATE_REPORT_MACRO(igReportError, X)
#define IG_PRIVATE_REPORT_WARNING(X) IG_PRIVATE_REPORT_MACRO(igReport_Warning, X)
#define IG_PRIVATE_REPORT_NOTICE(X) IG_PRIVATE_REPORT_MACRO(igReportNotice, X)
#define IG_PRIVATE_REPORT_INFO(X) IG_PRIVATE_REPORT_MACRO(igReport_Info, X)
#define IG_REPORT_ALWAYS(reportType, string) IG_PRIVATE_REPORT_##reportType(string)

#endif
