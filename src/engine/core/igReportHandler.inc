int igReportNotice(const char *format, ...) {
    va_list args;
    va_start(args, format);
    return Gap::Core::igReportHandler::reportVaList(Gap::Core::igReportHandler::kNotice, format, args);
}

int igReportDetail(const char *format, ...) {
    va_list args;
    va_start(args, format);
    return Gap::Core::igReportHandler::reportVaList(Gap::Core::igReportHandler::kDetail, format, args);
}

int igReportInfo(const char *format, ...) {
    va_list args;
    va_start(args, format);
    return Gap::Core::igReportHandler::reportVaList(Gap::Core::igReportHandler::kInfo, format, args);
}

int igReportError(const char *format, ...) {
    va_list args;
    va_start(args, format);
    return Gap::Core::igReportHandler::reportVaList(Gap::Core::igReportHandler::kError, format, args);
}

int igReportWarning(const char *format, ...) {
    va_list args;
    va_start(args, format);
    return Gap::Core::igReportHandler::reportVaList(Gap::Core::igReportHandler::kWarning, format, args);
}

namespace Gap {
namespace Core {

igReportHandler::ReportType igReportHandler::_ReportLevel = igReportHandler::kInfo;
bool igReportHandler::_AssertOnErrors = true;

/* Prints a report the level lets through: the first four kinds to standard error, the rest to standard output. */
int igReportHandler::defaultReportHandler(ReportType reportType, const char *reportString) {
    const char *typeName;
    if (_ReportLevel < reportType) {
        return IG_REPORT_RETURN_CONTINUE;
    }
    typeName = "UNKNOWN";
    switch (reportType) {
    case kInternalError: typeName = "INTERNAL ERROR"; break;
    case kError: typeName = "ERROR"; break;
    case kWarning: typeName = "WARNING"; break;
    case kDeprecated: typeName = "DEPRECATION"; break;
    case kNotice: typeName = "NOTICE"; break;
    case kInfo: typeName = "INFO"; break;
    case kDetail: typeName = "DETAIL"; break;
    }
    if (reportType < kNotice) {
        igOutput::toStandardError("%s: %s\n", typeName, reportString);
        igOutput::flushStandardError();
    } else {
        IG_PRINTF(("%s: %s\n", typeName, reportString));
        return IG_REPORT_RETURN_CONTINUE;
    }
    igOutput::toStandardError("No stack trace available in this build.\n");
    igOutput::flushStandardError();
    if (_AssertOnErrors) {
        if (reportType == kInternalError || reportType == kError) return IG_REPORT_RETURN_DEBUG;
    }
    return IG_REPORT_RETURN_CONTINUE;
}

igReportHandler::igReportHandlerFunction *igReportHandler::_Handler = igReportHandler::defaultReportHandler;

int igReportHandler::reportVaList(ReportType reportType, const char *format, va_list ap) {
    char message[4096];
    int length;

    if (_Handler == 0) {
        return IG_REPORT_RETURN_CONTINUE;
    }
    length = vsnprintf(message, sizeof(message), format, ap);
    if (length < 0 || length >= (int)sizeof(message)) {
        message[sizeof(message) - 1] = 0;
    }
    return _Handler(reportType, message);
}

static inline igMemoryPool *stringPool() {
    igMemoryPool *current = Memory_GetCurrentAllocator();
    if (g_useOwnerAllocator != 0) {
        return current;
    }
    return igGetMemoryPool(kIGMemoryPoolHandleString);
}

bool igReportHandler::_CoreInited;

/* Reads the two settings the registry file has for the reports. */
void igReportHandler::checkIniFile() {
    _CoreInited = true;
    igRegistry *registry = ArkCore->getRegistry();
    if (registry != 0) {
        registry->getValue(igRegistry::SECTION_CORE, "assertOnErrors", _AssertOnErrors, true, false);
        igStringObjRef level = igStringObj::_instantiateRefFromPool(stringPool());
        if (registry->getValue(igRegistry::SECTION_CORE, "defaultReportLevel", level, "", false)) {
            const char *name = level->getBuffer();
            if (strcmp(name, "kDetail") == 0) {
                _ReportLevel = kDetail;
            } else if (strcmp(name, "kInfo") == 0) {
                _ReportLevel = kInfo;
            } else if (strcmp(name, "kNotice") == 0) {
                _ReportLevel = kNotice;
            } else if (strcmp(name, "kWarning") == 0) {
                _ReportLevel = kWarning;
            } else if (strcmp(name, "kError") == 0) {
                _ReportLevel = kError;
            }
        }
    }
}

void igReportHandler::arkCoreExit() {
    _Handler = defaultReportHandler;
    _CoreInited = false;
    _ReportLevel = kInfo;
}
}
}
