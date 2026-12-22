#ifndef DW4_INSIGHT_IGVIEWERDEFAULTS_H
#define DW4_INSIGHT_IGVIEWERDEFAULTS_H

#include "dw4/core/igStringRef.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec4f.h"

namespace Gap {
namespace Insight {

/* The viewer's options as the registry sets them, one counted object that everything reading them shares
 * (alchemy-kit_202309 igInsight/igViewerDefaults.h). */
class igViewerDefaults {
public:
#define DEFAULT_FIELD(TYPE, NAME, VALUE, REG, CL, COMM) TYPE NAME;
#include "dw4/insight/DefaultFields.h"
#undef DEFAULT_FIELD
private:
    /* Constructs in memory already allocated: the units built with exceptions have no clean-up around it. */
    static void *operator new(unsigned int size, void *memory) { return memory; }
    static igViewerDefaults *_instance;
    int _count;
    igStringRef _extraCommandLine;
public:
    igViewerDefaults();
    static igViewerDefaults *getInstance()
    {
        if (!_instance)
            _instance = new (::operator new(sizeof(igViewerDefaults))) igViewerDefaults();
        ++_instance->_count;
        return _instance;
    }
    static void releaseInstance()
    {
        if (!_instance)
            return;
        if (--_instance->_count <= 0) {
            delete _instance;
            _instance = 0;
        }
    }
    void loadFromRegistry();
};
}
}

#endif
