#ifndef DW4_INSIGHT_IGCOMMANDLINE_H
#define DW4_INSIGHT_IGCOMMANDLINE_H
#include "dw4/core/igIntList.h"
#include "dw4/core/igStringRefList.h"

#include "dw4/core/igSmartPointer.h"
#include "dw4/insight/igViewerDefaults.h"

namespace Gap {
namespace Insight {

/* The viewer's command line: the options, which it also writes to the shared defaults, then the files to load with how
 * many instances of each (alchemy-kit_202309 igInsight/igCommandLine.h). */
class igCommandLine {
    void setup(igStringRefList *args);
public:
#define DEFAULT_FIELD(TYPE, NAME, VALUE, REG, CL, COMM) TYPE NAME;
#include "dw4/insight/DefaultFields.h"
#undef DEFAULT_FIELD
    igSmartPointer<igIntList> instanceNumberList;
    igSmartPointer<igStringRefList> fileList;
    igViewerDefaults *vd;

    igCommandLine();
    ~igCommandLine();
    void parse(int argc, char **argv);
    void parse(const char *line);

    static bool getOption(igStringRefList *args, int &index, const char *option);
    static bool getOptionInt(igStringRefList *args, int &index, const char *option, int &value);
    static bool getOptionFloat(igStringRefList *args, int &index, const char *option, double &value);
    static bool getOptionString(igStringRefList *args, int &index, const char *option, const char *&value);

    static bool getDefaultValue(igStringRefList *args, int &index, const char *option, igStringRef &value);
    static bool getDefaultValue(igStringRefList *args, int &index, const char *option, bool &value);
    static bool getDefaultValue(igStringRefList *args, int &index, const char *option, int &value);
    static bool getDefaultValue(igStringRefList *args, int &index, const char *option, float &value);
    static bool getDefaultValue(igStringRefList *args, int &index, const char *option, igVec3f &value);
    static bool getDefaultValue(igStringRefList *args, int &index, const char *option, igVec4f &value);

    static void printOption(const char *command, const char *comment, bool value);
    static void printOption(const char *command, const char *comment, int value);
    static void printOption(const char *command, const char *comment, float value);
    static void printOption(const char *command, const char *comment, const igVec3f &value);
    static void printOption(const char *command, const char *comment, const igVec4f &value);
};
}
}

#endif
