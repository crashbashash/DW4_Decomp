#ifndef DW4_CORE_IGPSX2CALLSTACKTRACER_H
#define DW4_CORE_IGPSX2CALLSTACKTRACER_H

#include "dw4/core/igCallStackTracer.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igPsx2CallStackTracer : public igCallStackTracer {
public:
    IG_OBJECT_DEFINE(igPsx2CallStackTracer)
    virtual igCallStack traceCallStack(unsigned int numLevels, unsigned int startLevel);
    virtual bool supportsSymbols();
    virtual igCallStack traceEmptyCallStack();
};
}
}

#endif
