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

SharedViewerOptions *g_sharedViewerOptions;

static inline int countOf(const IntList *list) { return list->count; }

/* The Alchemy viewer's usage / option help printer: prints the banner and then one help entry per
 * command-line option (name, description and default value) through five typed helpers (bool, int,
 * float, vec3, vec4) that format the entry with printf. Each entry is guarded by `if (name)`: the
 * literal's address is tested against zero, so the guard comes from the option macro, not from the
 * data. Argument: the program name for the USAGE line. */




void igCommandLine_PrintUsage(const char *programName)
{
    /* matching construct: variant search — declaration order of the local arrays; b52 gives the first-declared array the highest stack slot */
    float defaultUpVector[3];
    float defaultNormalsColor[4];
    float defaultInvalidNormalsColor[4];
    float defaultScaledNormalsColor[4];
    float defaultHeadLightDiffuse[4];
    float defaultHeadLightSpecular[4];
    float defaultHeadLightAmbient[4];
    float defaultClearColor[4];
    printf("USAGE: %s [option1 [option2 ...]] [[-n number] filename1] [[-n number] filename2 ...]\n\n", programName);
    printf("-n number\n\tloads n instances of the next file\n\n");
    printf("Possible options are :\n");
    printf("--help\n\tPrints this message.\n\n");
    printf("--nologo\n\tremoves the logo display\n\n");
    OPTION_BOOL("--show-bbox", "show bounding box on selected object", 1);
    OPTION_BOOL("--show-normals", "show normals on selected object", 0.0f);
    {
        const char *optionName = "--normals-color";
        if (optionName) {
            defaultNormalsColor[0] = 0.0f;
            defaultNormalsColor[1] = 1.0f;
            defaultNormalsColor[2] = 0.0f;
            defaultNormalsColor[3] = 1.0f;
            igCommandLine_PrintOptionVec4f(optionName, "sets the normals color", defaultNormalsColor);
        }
    }
    {
        const char *optionName = "--invalid-stored-normals-color";
        if (optionName) {
            defaultInvalidNormalsColor[0] = 1.0f;
            defaultInvalidNormalsColor[1] = 0.5f;
            defaultInvalidNormalsColor[2] = 0.0f;
            defaultInvalidNormalsColor[3] = 1.0f;
            igCommandLine_PrintOptionVec4f(optionName, "sets the non-normalized stored normals color", defaultInvalidNormalsColor);
        }
    }
    {
        const char *optionName = "--scaled-normals-color";
        if (optionName) {
            defaultScaledNormalsColor[0] = 1.0f;
            defaultScaledNormalsColor[1] = 0.0f;
            defaultScaledNormalsColor[2] = 0.0f;
            defaultScaledNormalsColor[3] = 1.0f;
            igCommandLine_PrintOptionVec4f(optionName, "sets the scaled normals color", defaultScaledNormalsColor);
        }
    }
    OPTION_FLOAT("--invalid-normals-precision", "sets the precision on the normals norm", 0.00100000005f);
    OPTION_BOOL("--auto-select-camera", "select the first camera if any in the scene", 1);
    OPTION_FLOAT("--hfov", "sets the horizontal field of view", 45.0f);
    OPTION_BOOL("--auto-planes", "find automatically near and far clipping planes", 1);
    OPTION_FLOAT("--near-plane", "sets the default near clipping plane", 0.100000001f);
    OPTION_FLOAT("--far-plane", "sets the default far clipping plane", 1000.0f);
    {
        const char *optionName = "--up-vector";
        if (optionName) {
            defaultUpVector[0] = g_vec3Zero[0];
            defaultUpVector[1] = g_vec3Zero[1];
            defaultUpVector[2] = g_vec3Zero[2];
            igCommandLine_PrintOptionVec3f(optionName, "sets the default up vector (<0,0,0> means use scene up vector)", defaultUpVector);
        }
    }
    OPTION_BOOL("--auto-scene-lights", "sets automatic usage of scene lights", 1);
    OPTION_BOOL("--auto-head-light", "sets automatic usage of head light", 0.0f);
    OPTION_BOOL("--use-scene-lights", "use scene lights (if not automatic)", 0.0f);
    OPTION_BOOL("--use-head-light", "enable head light (if not automatic)", 0.0f);
    OPTION_BOOL("--use-head-light-specular", "use specular head light", 0.0f);
    {
        const char *optionName = "--head-light-diffuse";
        if (optionName) {
            defaultHeadLightDiffuse[0] = 1.0f;
            defaultHeadLightDiffuse[1] = 1.0f;
            defaultHeadLightDiffuse[2] = 1.0f;
            defaultHeadLightDiffuse[3] = 1.0f;
            igCommandLine_PrintOptionVec4f(optionName, "sets the diffuse color for the head light", defaultHeadLightDiffuse);
        }
    }
    {
        const char *optionName = "--head-light-specular";
        if (optionName) {
            defaultHeadLightSpecular[0] = 1.0f;
            defaultHeadLightSpecular[1] = 1.0f;
            defaultHeadLightSpecular[2] = 1.0f;
            defaultHeadLightSpecular[3] = 1.0f;
            igCommandLine_PrintOptionVec4f(optionName, "sets the specular color for the head light", defaultHeadLightSpecular);
        }
    }
    {
        const char *optionName = "--head-light-ambient";
        if (optionName) {
            defaultHeadLightAmbient[0] = g_vec4Zero[0];
            defaultHeadLightAmbient[1] = g_vec4Zero[1];
            defaultHeadLightAmbient[2] = g_vec4Zero[2];
            defaultHeadLightAmbient[3] = g_vec4Zero[3];
            igCommandLine_PrintOptionVec4f(optionName, "sets the ambient color for the head light", defaultHeadLightAmbient);
        }
    }
    {
        const char *optionName = "--clear-color";
        if (optionName) {
            defaultClearColor[0] = 0.200000003f;
            defaultClearColor[1] = 0.200000003f;
            defaultClearColor[2] = 0.200000003f;
            defaultClearColor[3] = 1.0f;
            igCommandLine_PrintOptionVec4f(optionName, "sets the clear color", defaultClearColor);
        }
    }
    OPTION_BOOL("--wireframe-mode", "sets wireframe mode", 0.0f);
    OPTION_BOOL("--force-wireframe", "force wireframe on all geometries", 0.0f);
    OPTION_BOOL("--backface-culling-mode", "sets back-face culling mode", 0.0f);
    OPTION_BOOL("--force-backface-culling", "force back-face culling on all geometries", 0.0f);
    OPTION_BOOL("--alpha-test", "sets alpha test state", 0.0f);
    OPTION_BOOL("--force-alpha-test", "force alpha test on all geometries", 0.0f);
    OPTION_FLOAT("--alpha-test-reference", "sets alpha test reference value", 0.100000001f);
    OPTION_FLOAT("--maximum-frame-rate", "sets the maximum frame rate (0 means no maximum)", 0.0f);
    OPTION_BOOL("--optimize-textures", "share textures at load time", 1);
    OPTION_BOOL("--half-buffer", "sets PSX2 half-buffer mode", 0.0f);
    OPTION_BOOL("--pal-video-mode", "sets PAL video mode", 0.0f);
    OPTION_INT("--width", "viewer window width", 640);
    OPTION_INT("--height", "viewer window height", 448);
    OPTION_INT("--swap-interval", "sets the swap interval (0 means no vsync)", 0.0f);
    OPTION_INT("--color-bits", "sets color buffer bits (-1 means default)", -1);
    OPTION_INT("--alpha-bits", "sets alpha buffer bits (-1 means default)", -1);
    OPTION_INT("--depth-bits", "sets depth buffer bits (-1 means default)", -1);
    OPTION_INT("--stencil-bits", "sets stencil buffer bits (-1 means default)", -1);
    OPTION_BOOL("--report-video-format", "if set, reports requested and actual video format", 1);
    OPTION_BOOL("--show-logo", "shows Alchemy logo", 1);
    OPTION_BOOL("--show-ui", "sets initial GUI visibility", 1);
    OPTION_BOOL("--enable-maya-controls", "enables or disable maya controls", 0.0f);
    OPTION_BOOL("--benchmark", "enables or disable the benchmark mode", 0.0f);
    OPTION_INT("--benchmark-skip-frames", "sets the number of frames to skip before benchmarking", 5);
    OPTION_INT("--benchmark-frames", "sets the number of frames to benchmark", 30);
    OPTION_BOOL("--column-statistics", "Output statistics to console in comma-separated column form", 0.0f);
    OPTION_BOOL("--allocate-visual-context-in-scratchpad", "Allocate visual context from scratchpad (effect on PS2 only)", 0.0f);
}

void igCommandLine_PrintOptionBool(const char *command, const char *comment, int value) {
    const char *boolText;

    if (value != 0) {
        boolText = "true";
    } else {
        boolText = "false";
    }
    printf("%s on|off|true|false\n\t%s\n\tdefault: %s\n\n", command, comment, boolText);
}

void igCommandLine_PrintOptionInt(const char *command, const char *comment, int value) {
    printf("%s int\n\t%s\n\tdefault: %d\n\n", command, comment, value);
}

void igCommandLine_PrintOptionFloat(const char *command, const char *comment, float value) {
    printf("%s float\n\t%s\n\tdefault: %f\n\n", command, comment, fptodp(value));
}

void igCommandLine_PrintOptionVec3f(const char *command, const char *comment, float *value) {
    /* matching construct: variant search — declaration order of the locals; b52 gives the last-declared local s0 */
    double x;
    double y;

    x = fptodp(value[0]);
    y = fptodp(value[1]);
    printf("%s <3-vector>\n\t%s\n\tdefault: <%f,%f,%f>\n\n", command, comment, x, y, fptodp(value[2]));
}

/* The fourth component is printed third and the third last. */
void igCommandLine_PrintOptionVec4f(const char *command, const char *comment, float *value) {
    /* matching construct: variant search — declaration order of the locals; b52 gives the last-declared local s0 */
    double x;
    double y;
    double w;
    x = fptodp(value[0]);
    y = fptodp(value[1]);
    w = fptodp(value[3]);
    printf("%s <4-vector>\n\t%s\n\tdefault: <%f,%f,%f,%f>\n\n", command, comment, x, y, w, fptodp(value[2]));
}

int igCommandLine_GetOption(igStringRefList *args, int *index, const char *option) {
    int matched;

    if (option != 0) {
        matched = strcmp(StringList_CopyRetained(args, *index).p, option) == 0;
        if (matched != 0) {
            *index += 1;
            return 1;
        }
    }
    return 0;
}

int igCommandLine_GetOptionInt(igStringRefList *args, int *index, const char *option, int *value) {
    const char *param;

    if (igCommandLine_GetOptionString(args, index, option, &param) != 0) {
        *value = atoi(param);
        return 1;
    }
    return 0;
}

int igCommandLine_GetOptionFloat(igStringRefList *args, int *index, const char *option, double *value) {
    const char *param;

    if (igCommandLine_GetOptionString(args, index, option, &param) != 0) {
        *value = atof(param);
        return 1;
    }
    return 0;
}

int igCommandLine_GetOptionString(igStringRefList *args, int *index, const char *option, const char **value) {
    int matched;
    int next;
    if (option != 0) {
        matched = strcmp(StringList_CopyRetained(args, *index).p, option) == 0;
        if (matched != 0) {
            next = *index + 1;
            if (next < args->_count) {
                *index = next;
                *value = StringList_CopyRetained(args, *index).p;
                next = *index;
                *index = next + 1;
                return 1;
            }
        }
    }
    return 0;
}

int igCommandLine_GetDefaultValueStringRef(igStringRefList *args, int *index, const char *option, char **value) {
    const char *param;
    const char *text;
    char *interned;

    param = 0;
    if (igCommandLine_GetOptionString(args, index, option, &param) != 0) {
        text = param;
        interned = (char *)StringPool_Intern(InternedStrings::get(), text);
        releaseString(*value);
        *value = interned;
        return 1;
    }
    return 0;
}

int igCommandLine_GetDefaultValueBool(igStringRefList *args, int *index, const char *option, unsigned char *value) {
    const char *param;
    if (igCommandLine_GetOptionString(args, index, option, &param) == 0) {
        return 0;
    }
    *value = 0;
    if (strcmp(param, "on") == 0) {
        *value = 1;
    } else if (strcmp(param, "true") == 0) {
        *value = 1;
    }
    return 1;
}

int igCommandLine_GetDefaultValueInt(igStringRefList *args, int *index, const char *option, int *value)
{
    return igCommandLine_GetOptionInt(args, index, option, value);
}

int igCommandLine_GetDefaultValueFloat(igStringRefList *args, int *index, const char *option, float *value) {
    double param;

    if (igCommandLine_GetOptionFloat(args, index, option, &param) != 0) {
        *value = dptofp(param);
        return 1;
    }
    return 0;
}

int igCommandLine_GetDefaultValueVec3f(igStringRefList *args, int *index, const char *option, float *value) {
    const char *param;

    if (igCommandLine_GetOptionString(args, index, option, &param) != 0) {
        return igConvertString_Vec3f(param, value, " < %f , %f , %f > ");
    }
    return 0;
}

int igCommandLine_GetDefaultValueVec4f(igStringRefList *args, int *index, const char *option, float *value) {
    const char *param;
    if (igCommandLine_GetOptionString(args, index, option, &param) != 0) {
        return igConvertString_Vec4f(param, value, " < %f , %f , %f , %f > ");
    }
    return 0;
}

/* The allocator new objects come from: the current pool when the owner allocator is in use, the temporary one
 * otherwise. Each branch names the pool it got before converting it: the compiler then keeps a store of the
 * result in each branch (igCommandLine_ParseLine holds it in a saved register across a release, set once per
 * branch), where converting the call's result directly leaves one copy after the two branches join. */
static inline int renderAllocator(void) {
    if (g_useOwnerAllocator != 0) {
        igMemoryPoolView *pool = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleCurrent);
        return (int)pool;
    } else {
        igMemoryPoolView *pool = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleTemporary);
        return (int)pool;
    }
}

struct FlushSettings *igCommandLine_Construct(struct FlushSettings *s) {
    s->f0 = 0;
    s->b4 = 1;
    s->b5 = 0;
    s->f8 = 0;
    s->f12 = 1.0f;
    s->f16 = 0.0f;
    s->f20 = 1.0f;
    s->f24 = 1.0f;
    s->f28 = 0.5f;
    s->f32 = 0.0f;
    s->f36 = 1.0f;
    s->f40 = 1.0f;
    s->f44 = 0.0f;
    s->f48 = 0.0f;
    s->f52 = 1.0f;
    s->f56 = 0.001f;
    s->b60 = 1;
    s->f64 = 45.0f;
    s->b68 = 1;
    s->f72 = 0.1f;
    s->f76 = 1000.0f;
    s->f80[0] = g_vec3Zero[0];
    s->f80[1] = g_vec3Zero[1];
    s->f80[2] = g_vec3Zero[2];
    s->b92 = 1;
    s->b93 = 0;
    s->b94 = 0;
    s->b95 = 0;
    s->b96 = 0;
    s->f100[0] = 1.0f;
    s->f100[1] = 1.0f;
    s->f100[2] = 1.0f;
    s->f100[3] = 1.0f;
    s->f100[4] = 1.0f;
    s->f100[5] = 1.0f;
    s->f100[6] = 1.0f;
    s->f100[7] = 1.0f;
    s->f132[0] = g_vec4Zero[0];
    s->f132[1] = g_vec4Zero[1];
    s->f132[2] = g_vec4Zero[2];
    s->f132[3] = g_vec4Zero[3];
    s->f148 = 0.2f;
    s->f152 = 0.2f;
    s->f156 = 0.2f;
    s->f160 = 1.0f;
    s->b164 = 0;
    s->b165 = 0;
    s->b166 = 0;
    s->b167 = 0;
    s->b168 = 0;
    s->b169 = 0;
    s->f172 = 0.1f;
    s->f176 = 0;
    s->b180 = 1;
    s->b181 = 0;
    s->b182 = 0;
    s->width = 640;
    s->height = 448;
    s->f192 = 0;
    s->f196 = -1;
    s->f200 = -1;
    s->f204 = -1;
    s->f208 = -1;
    s->b212 = 1;
    s->b213 = 1;
    s->b214 = 1;
    s->b215 = 0;
    s->b216 = 0;
    s->f220 = 5;
    s->f224 = 30;
    s->b228 = 0;
    s->b229 = 0;
    s->f232 = igIntList_Create(renderAllocator());
    s->f236 = igStringRefList_Create(renderAllocator());
    if (g_sharedViewerOptions == 0) {
        SharedViewerOptions *shared = (SharedViewerOptions *)operator new(sizeof(SharedViewerOptions));
        if (shared) {
            shared = igViewerDefaults_Construct(shared);
        }
        g_sharedViewerOptions = shared;
    }
    g_sharedViewerOptions->useCount++;
    s->shared = g_sharedViewerOptions;
    igCommandLine_ParseLine(s, s->shared->extraCommandLine);
    return s;
}

void *igCommandLine_Destruct(struct App *arg0, short arg1) {
    igObject *p;
    void *q;
    int *h;
    int rc;

    if (arg0 != 0) {
        igViewerDefaults_ReleaseInstance();
        if (&arg0->f236) {
            p = arg0->f236;
            if (p != 0) {
                rc = p->_refCount - 1;
                p->_refCount = rc;
                if (((unsigned long long) ((long long) (int) p->_refCount << 0x29) >> 0x29) == 0) {
                    igObject_Destroy(p);
                }
            }
        }
        if (&arg0->f232) {
            p = arg0->f232;
            if (p != 0) {
                rc = p->_refCount - 1;
                p->_refCount = rc;
                if (((unsigned long long) ((long long) (int) p->_refCount << 0x29) >> 0x29) == 0) {
                    igObject_Destroy(p);
                }
            }
        }
        if (arg0 != 0) {
            q = arg0->f0;
            if (q != 0) {
                h = (int *)((char *)(q) - 8);
                rc = *(int *)((char *)(q) - 4) - 1;
                *(int *)((char *)(q) - 4) = rc;
                if (rc == 0) {
                    StringChunk_ReleaseHeader((StringChunk *)(*h), (StringTokenHeader *)h);
                }
            }
        }
        if (arg1 > 0) {
            operator delete(arg0);
        }
    }
    return arg0;
}

/* Drops a reference to the shared viewer options, freeing them with the last one. */
static inline void releaseSharedOptions(void) {
    SharedViewerOptions *f;
    void *p;
    int *h;
    int rc;

    if (g_sharedViewerOptions != 0) {
        if (--g_sharedViewerOptions->useCount <= 0) {
            f = g_sharedViewerOptions;
            if (f != 0) {
                if (&f->internedString) {
                    p = (void *)f->internedString;
                    if (p != 0) {
                        h = (int *)((char *)(p) - 8);
                        rc = *(int *)((char *)(p) - 4) - 1;
                        *(int *)((char *)(p) - 4) = rc;
                        if (rc == 0) {
                            StringChunk_ReleaseHeader((StringChunk *)(*h), (StringTokenHeader *)h);
                        }
                    }
                }
                if (f != 0) {
                    p = f->extraCommandLine;
                    if (p != 0) {
                        h = (int *)((char *)(p) - 8);
                        rc = *(int *)((char *)(p) - 4) - 1;
                        *(int *)((char *)(p) - 4) = rc;
                        if (rc == 0) {
                            StringChunk_ReleaseHeader((StringChunk *)(*h), (StringTokenHeader *)h);
                        }
                    }
                }
                operator delete(f);
            }
            g_sharedViewerOptions = 0;
        }
    }
}

void igViewerDefaults_ReleaseInstance(void) {
    releaseSharedOptions();
}

void igCommandLine_ParseArgs(App *self, int count, char **names) {
    int allocator;
    int i;
    if (g_useOwnerAllocator != 0) {
        allocator = (int)(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleCurrent));
    } else {
        allocator = (int)(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleTemporary));
    }
    igSmartPointer<InternedStringList> list((InternedStringList *)igStringRefList_Create(allocator));
    for (i = 0; i < count; i++) {
        int text = (int)names[i];
        StringRef name(text);
        StringList_AppendRetained((igStringRefList *)(list.get()), (char *const *)&name);
    }
    igCommandLine_Setup((ViewerOptions *)self, (igStringRefList *)list.get());
}

/* Appends `text` to the argument list as an interned string. */
static inline void appendString(const igSmartPointer<InternedStringList> &list, const char *text) {
    igStringRef ref(text);
    StringList_AppendRetained((igStringRefList *)list.get(), ref.ref());
}

static inline const char *tokenText(const igStringObj *token) {
    const char *s = (const char *)token->_buffer;
    s = (s == 0) ? g_stringObjEmptyText : s;
    return s;
}

/* igCommandLine::parse: splits `line` into blank-separated tokens (a double quote groups blanks, a
 * backslash escapes a following quote and stays literal otherwise), puts an empty program name first
 * and runs the option parser over the list. */
void igCommandLine_ParseLine(struct FlushSettings *settings, const char *line) {
    bool inToken;
    bool escaped;
    bool quoted;
    if (line == 0) {
        return;
    }
    igSmartPointer<InternedStringList> list((InternedStringList *)igStringRefList_Create(renderAllocator()));
    appendString(list, "");
    igSmartPointer<igStringObj> token((igStringObj *)igStringObj_Create(renderAllocator()));
    inToken = false;
    escaped = false;
    quoted = false;
    for (; *line != 0; line++) {
        char c = *line;
        switch (c) {
        case ' ':
        case '\t':
            if (!quoted) {
                if (inToken) {
                    appendString(list, tokenText(token.get()));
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
            /* The allocator is chosen before the finished string is let go. */
            int allocator = renderAllocator();
            token.release();
            token.p = (igStringObj *)igStringObj_Create(allocator);
        }
        if (escaped) {
            escaped = false;
            if (*line != '"') {
                char backslash = '\\';
                igStringObj_Insert(token.get(), &backslash, token->_length, 1);
            }
        }
        {
            char ch = *line;
            igStringObj_Insert(token.get(), &ch, token->_length, 1);
        }
    }
    if (inToken) {
        appendString(list, tokenText(token.get()));
    }
    igCommandLine_Setup((ViewerOptions *)settings, (igStringRefList *)list.get());
}

/* Command-line parser of an Alchemy model-viewer style application. Each recognised '--option
 * value' is parsed into `opts` and echoed into the block `opts->applied` points at. '--help'
 * prints the usage text and exits, '--' or '-n' ends the option scan, any other '-x' token is
 * reported as unrecognised. The second loop collects the remaining tokens as model files, each
 * with its '-n N' repeat count. */
void igCommandLine_Setup(ViewerOptions *opts, igStringRefList *args)
{
    StringRef modelFile;
    int repeat;
    int index;
    int argc;
    ViewerOptions *applied;
    int slot;
    IntList *repeats;

    repeat = 1;
    argc = args->_count;
    index = 1;

    while (index < argc) {
        if (igCommandLine_GetOption(args, &index, "--help")) {
            {
                igStringRef helpRef = StringList_CopyRetained(args, 0);
                igCommandLine_PrintUsage(helpRef.p);
            }
            ReleaseObject(opts->intList);
            opts->intList = 0;
            ReleaseObject(opts->stringList);
            opts->stringList = 0;
            exit(0);
        } else if (igCommandLine_GetDefaultValueStringRef(args, &index, 0, &opts->modelName)) {
            char *name;
            name = opts->modelName;
            applied = opts->applied;
            if (name != 0) {
                ((int *)name)[-1]++;
            }
            ReleaseString(applied->modelName);
            applied->modelName = opts->modelName;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--show-bbox", &opts->showBbox)) {
            opts->applied->showBbox = opts->showBbox;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--show-normals", &opts->showNormals)) {
            opts->applied->showNormals = opts->showNormals;
        } else if (igCommandLine_GetDefaultValueVec4f(args, &index, "--normals-color", &opts->normalsColor[0])) {
            applied = opts->applied;
            applied->normalsColor[0] = opts->normalsColor[0];
            applied->normalsColor[1] = opts->normalsColor[1];
            applied->normalsColor[2] = opts->normalsColor[2];
            applied->normalsColor[3] = opts->normalsColor[3];
        } else if (igCommandLine_GetDefaultValueVec4f(args, &index, "--invalid-stored-normals-color", &opts->invalidStoredNormalsColor[0])) {
            applied = opts->applied;
            applied->invalidStoredNormalsColor[0] = opts->invalidStoredNormalsColor[0];
            applied->invalidStoredNormalsColor[1] = opts->invalidStoredNormalsColor[1];
            applied->invalidStoredNormalsColor[2] = opts->invalidStoredNormalsColor[2];
            applied->invalidStoredNormalsColor[3] = opts->invalidStoredNormalsColor[3];
        } else if (igCommandLine_GetDefaultValueVec4f(args, &index, "--scaled-normals-color", &opts->scaledNormalsColor[0])) {
            applied = opts->applied;
            applied->scaledNormalsColor[0] = opts->scaledNormalsColor[0];
            applied->scaledNormalsColor[1] = opts->scaledNormalsColor[1];
            applied->scaledNormalsColor[2] = opts->scaledNormalsColor[2];
            applied->scaledNormalsColor[3] = opts->scaledNormalsColor[3];
        } else if (igCommandLine_GetDefaultValueFloat(args, &index, "--invalid-normals-precision", &opts->invalidNormalsPrecision)) {
            opts->applied->invalidNormalsPrecision = opts->invalidNormalsPrecision;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--auto-select-camera", &opts->autoSelectCamera)) {
            opts->applied->autoSelectCamera = opts->autoSelectCamera;
        } else if (igCommandLine_GetDefaultValueFloat(args, &index, "--hfov", &opts->hfov)) {
            opts->applied->hfov = opts->hfov;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--auto-planes", &opts->autoPlanes)) {
            opts->applied->autoPlanes = opts->autoPlanes;
        } else if (igCommandLine_GetDefaultValueFloat(args, &index, "--near-plane", &opts->nearPlane)) {
            opts->applied->nearPlane = opts->nearPlane;
        } else if (igCommandLine_GetDefaultValueFloat(args, &index, "--far-plane", &opts->farPlane)) {
            opts->applied->farPlane = opts->farPlane;
        } else if (igCommandLine_GetDefaultValueVec3f(args, &index, "--up-vector", &opts->upVector[0])) {
            applied = opts->applied;
            applied->upVector[0] = opts->upVector[0];
            applied->upVector[1] = opts->upVector[1];
            applied->upVector[2] = opts->upVector[2];
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--auto-scene-lights", &opts->autoSceneLights)) {
            opts->applied->autoSceneLights = opts->autoSceneLights;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--auto-head-light", &opts->autoHeadLight)) {
            opts->applied->autoHeadLight = opts->autoHeadLight;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--use-scene-lights", &opts->useSceneLights)) {
            opts->applied->useSceneLights = opts->useSceneLights;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--use-head-light", &opts->useHeadLight)) {
            opts->applied->useHeadLight = opts->useHeadLight;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--use-head-light-specular", &opts->useHeadLightSpecular)) {
            opts->applied->useHeadLightSpecular = opts->useHeadLightSpecular;
        } else if (igCommandLine_GetDefaultValueVec4f(args, &index, "--head-light-diffuse", &opts->headLightDiffuse[0])) {
            applied = opts->applied;
            applied->headLightDiffuse[0] = opts->headLightDiffuse[0];
            applied->headLightDiffuse[1] = opts->headLightDiffuse[1];
            applied->headLightDiffuse[2] = opts->headLightDiffuse[2];
            applied->headLightDiffuse[3] = opts->headLightDiffuse[3];
        } else if (igCommandLine_GetDefaultValueVec4f(args, &index, "--head-light-specular", &opts->headLightSpecular[0])) {
            applied = opts->applied;
            applied->headLightSpecular[0] = opts->headLightSpecular[0];
            applied->headLightSpecular[1] = opts->headLightSpecular[1];
            applied->headLightSpecular[2] = opts->headLightSpecular[2];
            applied->headLightSpecular[3] = opts->headLightSpecular[3];
        } else if (igCommandLine_GetDefaultValueVec4f(args, &index, "--head-light-ambient", &opts->headLightAmbient[0])) {
            applied = opts->applied;
            applied->headLightAmbient[0] = opts->headLightAmbient[0];
            applied->headLightAmbient[1] = opts->headLightAmbient[1];
            applied->headLightAmbient[2] = opts->headLightAmbient[2];
            applied->headLightAmbient[3] = opts->headLightAmbient[3];
        } else if (igCommandLine_GetDefaultValueVec4f(args, &index, "--clear-color", &opts->clearColor[0])) {
            applied = opts->applied;
            applied->clearColor[0] = opts->clearColor[0];
            applied->clearColor[1] = opts->clearColor[1];
            applied->clearColor[2] = opts->clearColor[2];
            applied->clearColor[3] = opts->clearColor[3];
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--wireframe-mode", &opts->wireframeMode)) {
            opts->applied->wireframeMode = opts->wireframeMode;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--force-wireframe", &opts->forceWireframe)) {
            opts->applied->forceWireframe = opts->forceWireframe;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--backface-culling-mode", &opts->backfaceCullingMode)) {
            opts->applied->backfaceCullingMode = opts->backfaceCullingMode;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--force-backface-culling", &opts->forceBackfaceCulling)) {
            opts->applied->forceBackfaceCulling = opts->forceBackfaceCulling;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--alpha-test", &opts->alphaTest)) {
            opts->applied->alphaTest = opts->alphaTest;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--force-alpha-test", &opts->forceAlphaTest)) {
            opts->applied->forceAlphaTest = opts->forceAlphaTest;
        } else if (igCommandLine_GetDefaultValueFloat(args, &index, "--alpha-test-reference", &opts->alphaTestReference)) {
            opts->applied->alphaTestReference = opts->alphaTestReference;
        } else if (igCommandLine_GetDefaultValueFloat(args, &index, "--maximum-frame-rate", &opts->maximumFrameRate)) {
            opts->applied->maximumFrameRate = opts->maximumFrameRate;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--optimize-textures", &opts->optimizeTextures)) {
            opts->applied->optimizeTextures = opts->optimizeTextures;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--half-buffer", &opts->halfBuffer)) {
            opts->applied->halfBuffer = opts->halfBuffer;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--pal-video-mode", &opts->palVideoMode)) {
            opts->applied->palVideoMode = opts->palVideoMode;
        } else if (igCommandLine_GetDefaultValueInt(args, &index, "--width", &opts->width)) {
            opts->applied->width = opts->width;
        } else if (igCommandLine_GetDefaultValueInt(args, &index, "--height", &opts->height)) {
            opts->applied->height = opts->height;
        } else if (igCommandLine_GetDefaultValueInt(args, &index, "--swap-interval", &opts->swapInterval)) {
            opts->applied->swapInterval = opts->swapInterval;
        } else if (igCommandLine_GetDefaultValueInt(args, &index, "--color-bits", &opts->colorBits)) {
            opts->applied->colorBits = opts->colorBits;
        } else if (igCommandLine_GetDefaultValueInt(args, &index, "--alpha-bits", &opts->alphaBits)) {
            opts->applied->alphaBits = opts->alphaBits;
        } else if (igCommandLine_GetDefaultValueInt(args, &index, "--depth-bits", &opts->depthBits)) {
            opts->applied->depthBits = opts->depthBits;
        } else if (igCommandLine_GetDefaultValueInt(args, &index, "--stencil-bits", &opts->stencilBits)) {
            opts->applied->stencilBits = opts->stencilBits;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--report-video-format", &opts->reportVideoFormat)) {
            opts->applied->reportVideoFormat = opts->reportVideoFormat;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--show-logo", &opts->showLogo)) {
            opts->applied->showLogo = opts->showLogo;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--show-ui", &opts->showUi)) {
            opts->applied->showUi = opts->showUi;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--enable-maya-controls", &opts->enableMayaControls)) {
            opts->applied->enableMayaControls = opts->enableMayaControls;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--benchmark", &opts->benchmark)) {
            opts->applied->benchmark = opts->benchmark;
        } else if (igCommandLine_GetDefaultValueInt(args, &index, "--benchmark-skip-frames", &opts->benchmarkSkipFrames)) {
            opts->applied->benchmarkSkipFrames = opts->benchmarkSkipFrames;
        } else if (igCommandLine_GetDefaultValueInt(args, &index, "--benchmark-frames", &opts->benchmarkFrames)) {
            opts->applied->benchmarkFrames = opts->benchmarkFrames;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--column-statistics", &opts->columnStatistics)) {
            opts->applied->columnStatistics = opts->columnStatistics;
        } else if (igCommandLine_GetDefaultValueBool(args, &index, "--allocate-visual-context-in-scratchpad", &opts->allocateVisualContextInScratchpad)) {
            opts->applied->allocateVisualContextInScratchpad = opts->allocateVisualContextInScratchpad;
        } else if (igCommandLine_GetOption(args, &index, "-n")) {
            index = index - 1;
            break;
        } else if (igCommandLine_GetOption(args, &index, "--")) {
            break;
        } else {
            int isOption;
            {
                igStringRef optionRef = StringList_CopyRetained(args, index);
                isOption = optionRef.p[0] == '-';
            }
            if (!isOption) {
                break;
            }
            {
                igStringRef printRef = StringList_CopyRetained(args, index);
                printf("Unrecognized option : %s\n", printRef.p);
            }
            {
                igStringRef helpRef2 = StringList_CopyRetained(args, 0);
                igCommandLine_PrintUsage(helpRef2.p);
            }
            ReleaseObject(opts->intList);
            opts->intList = 0;
            ReleaseObject(opts->stringList);
            opts->stringList = 0;
            exit(0);
        }
    }

    while (index < argc) {
        if (!igCommandLine_GetOptionInt(args, &index, "-n", &repeat)) {
            {
                igStringRef current = StringList_CopyRetained(args, index);
                if (current.p != 0) {
                    ((int *)current.p)[-1]++;
                }
                ReleaseString(modelFile.p);
                modelFile.p = current.p;
            }
            {
                StringRef argument(modelFile);
                StringList_AppendRetained((igStringRefList *)opts->stringList, &argument.p);
            }
            repeats = (IntList *)opts->intList;
            slot = repeats->count;
            if (slot < repeats->capacity) {
                repeats->count = countOf(repeats) + 1;
            } else {
                ((Gap::Core::igDataList *)repeats)->resizeAndSetCount(slot + 1, 4);
            }
            repeats->data[slot] = repeat;
            repeat = 1;
            index = index + 1;
        }
    }
}

namespace Gap {
namespace Insight {

void igFlushRenderer::draw()
{
    _visualContext->flushDraw();
}
}
}

static inline int internedPool(void) {
    if (g_stringPool == 0) {
        int v = (int)(StringPool_Allocate(0x10));
        if (v != 0) { v = (int)StringPool_Construct((StringPool *)v); }
        g_stringPool = (StringPool *)v;
    }
    return (int)g_stringPool;
}

void igInsightCore_UserRegister(void) {
    igSmartPointer<NamedObject> r((NamedObject *)Gap::Core::igFolder::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem)));
    NamedObject *s0 = r.get();
    int *s1 = (int *)StringPool_Intern((StringPool *)(internedPool()), "plugins");
    int *old = (int *)s0->name;
    if (old != 0) {
        int *hdr = old - 2;
        int c = old[-1] - 1;
        old[-1] = c;
        if (c == 0) {
            StringChunk_ReleaseHeader((StringChunk *)(*hdr), (StringTokenHeader *)hdr);
        }
    }
    s0->name = (int)s1;
    ((Gap::Core::igFolder *)(r.get()))->appendRelativePath("insight");
    igPluginHelper_AddRepository((igPluginHelper *)(((G *)g_objectSystem)->f76), (int)("Insight"), r->name, 1);
}

static inline void describe(const igSmartPointer<TextValue> &text, int value) {
    if (value < 0) {
        igStringObj_Set((igStringObj *)text.p, "default");
    } else {
        igStringObj_SetInt((int)text.p, value, "%d");
    }
}

static inline const char *textOf(const TextValue *value) {
    const char *s = value->text;
    s = (s == 0) ? g_stringObjEmptyText : s;
    return s;
}

igRenderDestinationFormat igInsightCore_CreateRenderDestinationFormat(SharedViewerOptions *options) {
    igSmartPointer<TextValue> text((TextValue *)igStringObj_Create((int)(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleString))));
    igRenderDestinationFormat format;
    format._iType = IG_GFX_RENDERDESTINATION_DOUBLE_BUFFERED_VISUAL;
    format._iWidth = options->width;
    format._iHeight = options->height;
    if (options->reportVideoFormat) {
        printf("Requested format: ");
    }
    describe(text, options->colorBits);
    if (options->reportVideoFormat) {
        printf("color=%s, ", textOf(text.p));
    }
    describe(text, options->alphaBits);
    if (options->reportVideoFormat) {
        printf("alpha=%s, ", textOf(text.p));
    }
    describe(text, options->depthBits);
    if (options->reportVideoFormat) {
        printf("depth=%s, ", textOf(text.p));
    }
    describe(text, options->stencilBits);
    if (options->reportVideoFormat) {
        printf("stencil=%s\n", textOf(text.p));
    }
    format._iColorBitsPerPixel = options->colorBits;
    format._iAlphaBitsPerPixel = options->alphaBits;
    format._iDepthBitsPerPixel = options->depthBits;
    format._iStencilBitsPerPixel = options->stencilBits;
    format._fPixelAspectRatio = 1.0f;
    return format;
}

unsigned char g_displayErrorIgnored;

/* Creates the display from the shared viewer options: a window and a visual context (in the
 * scratchpad allocator when the options ask for it) set to the NTSC or PAL video mode, with a
 * frame buffer of the requested format and the options' clear colour. A window that cannot be
 * created ends the program. */
igSmartPointer<igWindow> igInsightCore_CreateWindow(int allocator) {
    int windowAllocator;
    int frameBuffer;
    SharedViewerOptions *options;
    int contextAllocator;
    const Gap::Gfx::igVisualContext *context;
    int colorBits;
    int alphaBits;
    int depthBits;
    if (allocator == 0) allocator = (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleCurrent);
    windowAllocator = allocator;
    if (g_sharedViewerOptions == 0) {
        SharedViewerOptions *shared = (SharedViewerOptions *)operator new(sizeof(SharedViewerOptions));
        if (shared != 0) shared = igViewerDefaults_Construct(shared);
        g_sharedViewerOptions = shared;
    }
    g_sharedViewerOptions->useCount++;
    options = g_sharedViewerOptions;
    igSmartPointer<igWindow> window(igWindow_CreateInstance(windowAllocator));
    if (window.p == 0) {
        if (g_displayErrorIgnored == 0) {
            int answer = igReportError("Failed to create display. Aborting\n");
            if (answer != 1 && answer == 2) g_displayErrorIgnored = 1;
        }
        exit(1);
    }
    if (options->allocateVisualContextInScratchPad != 0) {
        int scratchpad;
        if (g_useOwnerAllocator != 0) scratchpad = (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleCurrent);
        else scratchpad = (int)(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleFast));
        contextAllocator = scratchpad;
        if (scratchpad == 0) contextAllocator = windowAllocator;
    } else {
        contextAllocator = windowAllocator;
    }
    igSmartPointer<Gap::Gfx::igVisualContext> visualContext(Gap::Gfx::igVisualContext::_instantiateFromPool((igMemoryPoolView *)contextAllocator));
    igVideoFormat mode;
    mode._bFullScreen = true;
    mode._iSwapInterval = options->swapInterval;
    mode._bInterlaced = false;
    mode._fRefreshRate = 59.9399986f;
    mode._iFieldCount = 2;
    mode._iFieldSize = 1;
    mode._iVideoType = 0;
    mode._bInterlaced = true;
    if (options->palVideoMode != 0) {
        mode._fRefreshRate = 50.0f;
        mode._iVideoType = 1;
    }
    if (options->halfBuffer != 0) mode._iFieldSize = 0;
    visualContext->setVideoMode(mode);
    igRenderDestinationFormat requested = igInsightCore_CreateRenderDestinationFormat(options);
    frameBuffer = visualContext->createRenderDestination(&requested);
    ((igWindowView *)window.p)->setVisualContext(visualContext);
    if (((igWindowView *)window.p)->open("", options->width, options->height) == 0) {
        return igSmartPointer<igWindow>(0, kRetainReference);
    }
    if (options->reportVideoFormat != 0) {
        context = visualContext.p;
        colorBits = context->getColorBitsPerPixel(frameBuffer);
        alphaBits = context->getAlphaBitsPerPixel(frameBuffer);
        depthBits = context->getDepthBitsPerPixel(frameBuffer);
        printf("Actual format: color=%d, alpha=%d, depth=%d, stencil=%d\n", colorBits, alphaBits, depthBits, context->getStencilBitsPerPixel(frameBuffer));
    }
    fflush(stdout);
    visualContext->setClearColor(*(const igVec4f *)options->clearColor);
    visualContext->setDepthTestState(true);
    releaseSharedOptions();
    return window;
}

