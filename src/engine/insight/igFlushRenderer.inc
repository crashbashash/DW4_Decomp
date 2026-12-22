namespace Gap {
namespace Insight {

igMetaObject *igFlushRenderer::_Meta;

igMetaObject *igFlushRenderer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igFlushRenderer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFlushRenderer::retrieveVTablePointer()
{
    igFlushRenderer temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igFlushRenderer::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igFlushRenderer::arkRegisterInternal()
{
    InsightLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gui::igRenderer::arkRegisterInternal,
        Gap::Gui::igRenderer::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igFlushRenderer",
        sizeof(igFlushRenderer),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

namespace Gap {
namespace Insight {

igViewerDefaults *igViewerDefaults::_instance;

static void printUsage(const char *programName)
{
    printf("USAGE: %s [option1 [option2 ...]] [[-n number] filename1] [[-n number] filename2 ...]\n\n", programName);
    printf("-n number\n\tloads n instances of the next file\n\n");
    printf("Possible options are :\n");
    printf("--help\n\tPrints this message.\n\n");
    printf("--nologo\n\tremoves the logo display\n\n");
#define DEFAULT_FIELD(TYPE, NAME, VALUE, REG, CL, COMM) \
    { const char *option = CL; if (option) igCommandLine::printOption(option, COMM, TYPE(VALUE)); }
#include "dw4/insight/DefaultFields.h"
#undef DEFAULT_FIELD
}

void igCommandLine::printOption(const char *command, const char *comment, bool value)
{
    printf("%s on|off|true|false\n\t%s\n\tdefault: %s\n\n", command, comment, value ? "true" : "false");
}

void igCommandLine::printOption(const char *command, const char *comment, int value)
{
    printf("%s int\n\t%s\n\tdefault: %d\n\n", command, comment, value);
}

void igCommandLine::printOption(const char *command, const char *comment, float value)
{
    printf("%s float\n\t%s\n\tdefault: %f\n\n", command, comment, value);
}

void igCommandLine::printOption(const char *command, const char *comment, const igVec3f &value)
{
    printf("%s <3-vector>\n\t%s\n\tdefault: <%f,%f,%f>\n\n", command, comment, value[0], value[1], value[2]);
}

/* The fourth component is printed third and the third last. */
void igCommandLine::printOption(const char *command, const char *comment, const igVec4f &value)
{
    printf("%s <4-vector>\n\t%s\n\tdefault: <%f,%f,%f,%f>\n\n", command, comment, value[0], value[1], value[3], value[2]);
}

bool igCommandLine::getOption(igStringRefList *args, int &index, const char *option)
{
    if (option && strcmp(StringList_CopyRetained(args, index), option) == 0) {
        index++;
        return true;
    }
    return false;
}

bool igCommandLine::getOptionInt(igStringRefList *args, int &index, const char *option, int &value)
{
    const char *param;
    if (getOptionString(args, index, option, param)) {
        value = atoi(param);
        return true;
    }
    return false;
}

bool igCommandLine::getOptionFloat(igStringRefList *args, int &index, const char *option, double &value)
{
    const char *param;
    if (getOptionString(args, index, option, param)) {
        value = atof(param);
        return true;
    }
    return false;
}

bool igCommandLine::getOptionString(igStringRefList *args, int &index, const char *option, const char *&value)
{
    if (option && strcmp(StringList_CopyRetained(args, index), option) == 0 && index + 1 < args->_count) {
        index++;
        value = StringList_CopyRetained(args, index);
        index++;
        return true;
    }
    return false;
}

bool igCommandLine::getDefaultValue(igStringRefList *args, int &index, const char *option, igStringRef &value)
{
    const char *param = 0;
    if (getOptionString(args, index, option, param)) {
        value = param;
        return true;
    }
    return false;
}

bool igCommandLine::getDefaultValue(igStringRefList *args, int &index, const char *option, bool &value)
{
    const char *param;
    if (!getOptionString(args, index, option, param))
        return false;
    value = false;
    if (strcmp(param, "on") == 0)
        value = true;
    else if (strcmp(param, "true") == 0)
        value = true;
    return true;
}

bool igCommandLine::getDefaultValue(igStringRefList *args, int &index, const char *option, int &value)
{
    return getOptionInt(args, index, option, value);
}

bool igCommandLine::getDefaultValue(igStringRefList *args, int &index, const char *option, float &value)
{
    double param;
    if (getOptionFloat(args, index, option, param)) {
        value = param;
        return true;
    }
    return false;
}

bool igCommandLine::getDefaultValue(igStringRefList *args, int &index, const char *option, igVec3f &value)
{
    const char *param;
    if (getOptionString(args, index, option, param))
        return igConvertString_Vec3f(param, value.vec, " < %f , %f , %f > ");
    return false;
}

bool igCommandLine::getDefaultValue(igStringRefList *args, int &index, const char *option, igVec4f &value)
{
    const char *param;
    if (getOptionString(args, index, option, param))
        return igConvertString_Vec4f(param, value.vec, " < %f , %f , %f , %f > ");
    return false;
}

/* The pool what only parsing needs comes from: the owner's when it brings its own, the temporary one otherwise. */
static inline igMemoryPoolView *getTemporaryPool()
{
    if (g_useOwnerAllocator) {
        igMemoryPoolView *pool = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleCurrent);
        return pool;
    } else {
        igMemoryPoolView *pool = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleTemporary);
        return pool;
    }
}

igCommandLine::igCommandLine()
#define DEFAULT_FIELD(TYPE, NAME, VALUE, REG, CL, COMM) NAME(VALUE),
    :
#include "dw4/insight/DefaultFields.h"
#undef DEFAULT_FIELD
      instanceNumberList((Gap::Core::igIntList *)igIntList_Create((int)getTemporaryPool())),
      fileList(igStringRefList_Create((int)getTemporaryPool()))
{
    vd = igViewerDefaults::getInstance();
    parse(vd->extraCommandLine);
}

igCommandLine::~igCommandLine()
{
    vd->releaseInstance();
}

void igCommandLine::parse(int argc, char **argv)
{
    igSmartPointer<igStringRefList> args(igStringRefList_Create((int)getTemporaryPool()));
    for (int i = 0; i < argc; i++) {
        igStringRef arg(argv[i]);
        StringList_AppendRetained(args, arg.ref());
    }
    setup(args);
}

static inline void appendString(const igSmartPointer<igStringRefList> &list, const char *text)
{
    igStringRef ref(text);
    StringList_AppendRetained(list, ref.ref());
}

static inline const char *getText(const igStringObj *string)
{
    const char *text = (const char *)string->_buffer;
    return (text == 0) ? g_stringObjEmptyText : text;
}

/* Splits the line at blanks (a double quote groups blanks, a backslash escapes the quote after it and otherwise stands
 * for itself), puts an empty program name first and reads the options from the list. */
void igCommandLine::parse(const char *line)
{
    if (line == 0)
        return;
    igSmartPointer<igStringRefList> list(igStringRefList_Create((int)getTemporaryPool()));
    appendString(list, "");
    igSmartPointer<igStringObj> token((igStringObj *)igStringObj_Create((int)getTemporaryPool()));
    bool inToken = false;
    bool escaped = false;
    bool quoted = false;
    for (; *line != 0; line++) {
        char c = *line;
        switch (c) {
        case ' ':
        case '\t':
            if (!quoted) {
                if (inToken) {
                    appendString(list, getText(token));
                    token.clear();
                    inToken = false;
                }
                continue;
            }
            break;
        case '\\':
            if (!escaped) {
                escaped = true;
                continue;
            }
            break;
        case '"':
            if (!escaped) {
                quoted = !quoted;
                continue;
            }
            break;
        }
        if (!inToken) {
            inToken = true;
            igMemoryPoolView *pool = getTemporaryPool();
            token.release();
            token.p = (igStringObj *)igStringObj_Create((int)pool);
        }
        if (escaped) {
            escaped = false;
            if (*line != '"') {
                char backslash = '\\';
                igStringObj_Insert(token, &backslash, token->_length, 1);
            }
        }
        char ch = *line;
        igStringObj_Insert(token, &ch, token->_length, 1);
    }
    if (inToken)
        appendString(list, getText(token));
    setup(list);
}

/* Reads the options up to '--', '-n' or the first word that is none, each into its member and the shared defaults, then
 * the file names with the '-n number' before each. '--help' and an unknown option print the usage and end the program. */
void igCommandLine::setup(igStringRefList *args)
{
    igStringRef fileName;
    int instanceNumber = 1;
    int argc = args->_count;
    int index = 1;

    while (index < argc) {
        if (getOption(args, index, "--help")) {
            printUsage(StringList_CopyRetained(args, 0));
            instanceNumberList = 0;
            fileList = 0;
            exit(0);
        }
#define DEFAULT_FIELD(TYPE, NAME, VALUE, REG, CL, COMM) \
        else if (getDefaultValue(args, index, CL, NAME)) { vd->NAME = NAME; }
#include "dw4/insight/DefaultFields.h"
#undef DEFAULT_FIELD
        else if (getOption(args, index, "-n")) {
            index--;
            break;
        } else if (getOption(args, index, "--")) {
            break;
        } else if (((const char *)StringList_CopyRetained(args, index))[0] == '-') {
            printf("Unrecognized option : %s\n", (const char *)StringList_CopyRetained(args, index));
            printUsage(StringList_CopyRetained(args, 0));
            instanceNumberList = 0;
            fileList = 0;
            exit(0);
        } else {
            break;
        }
    }
    while (index < argc) {
        if (!getOptionInt(args, index, "-n", instanceNumber)) {
            fileName = StringList_CopyRetained(args, index);
            StringList_AppendRetained(fileList, igStringRef(fileName).ref());
            instanceNumberList->append(instanceNumber);
            instanceNumber = 1;
            index++;
        }
    }
}

void igFlushRenderer::draw()
{
    _visualContext->flushDraw();
}

void igInsightCore::userRegister()
{
    igSmartPointer<igFolder> folder = igFolder::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    folder->setFolderName("plugins");
    folder->appendRelativePath("insight");
    igPluginHelper_AddRepository(((ObjectSystemView *)g_objectSystem)->pluginHelper, (int)"Insight", (int)folder->getFolderName(), 1);
}

static inline void describeBits(const igSmartPointer<igStringObj> &text, int bits)
{
    if (bits < 0)
        igStringObj_Set(text, "default");
    else
        igStringObj_SetInt((int)text.p, bits, "%d");
}

igRenderDestinationFormat igInsightCore::createRenderDestinationFormat(igViewerDefaults *vd)
{
    igSmartPointer<igStringObj> text((igStringObj *)igStringObj_Create((int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleString)));
    igRenderDestinationFormat format;
    format._iType = IG_GFX_RENDERDESTINATION_DOUBLE_BUFFERED_VISUAL;
    format._iWidth = vd->width;
    format._iHeight = vd->height;
    if (vd->reportVideoFormat)
        printf("Requested format: ");
    describeBits(text, vd->colorBits);
    if (vd->reportVideoFormat)
        printf("color=%s, ", getText(text));
    describeBits(text, vd->alphaBits);
    if (vd->reportVideoFormat)
        printf("alpha=%s, ", getText(text));
    describeBits(text, vd->depthBits);
    if (vd->reportVideoFormat)
        printf("depth=%s, ", getText(text));
    describeBits(text, vd->stencilBits);
    if (vd->reportVideoFormat)
        printf("stencil=%s\n", getText(text));
    format._iColorBitsPerPixel = vd->colorBits;
    format._iAlphaBitsPerPixel = vd->alphaBits;
    format._iDepthBitsPerPixel = vd->depthBits;
    format._iStencilBitsPerPixel = vd->stencilBits;
    format._fPixelAspectRatio = 1.0f;
    return format;
}

/* Set once the report of a window that could not be created is told to stay quiet. */
static unsigned char g_displayErrorIgnored;

/* The window with its visual context, set to the video mode, the frame buffer format and the clear colour of the viewer
 * defaults. Without a window the program ends. */
igSmartPointer<igWindow> igInsightCore::createWindow(igMemoryPoolView *pool)
{
    if (pool == 0)
        pool = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleCurrent);
    igViewerDefaults *vd = igViewerDefaults::getInstance();
    igSmartPointer<igWindow> window = igWindow::_instantiateRefFromPool(pool);
    if (!window) {
        if (g_displayErrorIgnored == 0) {
            int answer = igReportError("Failed to create display. Aborting\n");
            if (answer != 1 && answer == 2)
                g_displayErrorIgnored = 1;
        }
        exit(1);
    }
    igMemoryPoolView *contextPool;
    if (vd->allocateVisualContextInScratchPad) {
        igMemoryPoolView *fastPool;
        if (g_useOwnerAllocator != 0)
            fastPool = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleCurrent);
        else
            fastPool = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleFast);
        contextPool = fastPool;
        if (fastPool == 0)
            contextPool = pool;
    } else {
        contextPool = pool;
    }
    igSmartPointer<igVisualContext> visualContext = igVisualContext::_instantiateRefFromPool(contextPool);
    igVideoFormat mode;
    mode._bFullScreen = true;
    mode._iSwapInterval = vd->swapInterval;
    mode._bInterlaced = false;
    mode._fRefreshRate = 59.94f;
    mode._iFieldCount = 2;
    mode._iFieldSize = 1;
    mode._iVideoType = 0;
    mode._bInterlaced = true;
    if (vd->palVideoMode) {
        mode._fRefreshRate = 50.0f;
        mode._iVideoType = 1;
    }
    if (vd->halfBuffer)
        mode._iFieldSize = 0;
    visualContext->setVideoMode(mode);
    igRenderDestinationFormat requested = createRenderDestinationFormat(vd);
    int destination = visualContext->createRenderDestination(&requested);
    window->setVisualContext(visualContext);
    if (window->open("", vd->width, vd->height) == 0)
        return igSmartPointer<igWindow>(0, kRetainReference);
    if (vd->reportVideoFormat) {
        printf("Actual format: color=%d, alpha=%d, depth=%d, stencil=%d\n",
               visualContext->getColorBitsPerPixel(destination), visualContext->getAlphaBitsPerPixel(destination),
               visualContext->getDepthBitsPerPixel(destination), visualContext->getStencilBitsPerPixel(destination));
    }
    fflush(stdout);
    visualContext->setClearColor(vd->clearColor);
    visualContext->setDepthTestState(true);
    igViewerDefaults::releaseInstance();
    return window;
}
}
}
