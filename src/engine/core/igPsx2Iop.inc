extern "C" {
#include "dw4/sony/sif.h"
}
#include "dw4/sony/sifdev.h"
#include "dw4/sony/libdma.h"
#include "dw4/sony/libcdvd_calls.h"

static inline igMemoryPool *currentAllocator(void) {
    if (g_useOwnerAllocator) {
        return igGetMemoryPool(kIGMemoryPoolHandleCurrent);
    }
    return igGetMemoryPool(kIGMemoryPoolHandleTemporary);
}

/* What the IOP takes of a module's path, and of its arguments. */
enum { kLoadFileLength = 251 };

/* How many directories of the development host a module is looked for in. */
enum { MODULE_DIRS = 3 };

/* The complete path of a module, null when it is too long or none of the usual directories has it. */
static char *resolveModulePath(const char *name, int kind) {
    char *joined = 0;
    char *resolved = 0;
    if (kind == kIopModulePath) {
        joined = Gap::Core::igMemory::igStrdupFromPool(name, currentAllocator());
    } else {
        char *dirs[MODULE_DIRS];
        const char *key;
        igStringObjRef path = igStringObj::_instantiateRefFromPool(currentAllocator());
        if (kind == kIopModuleSony) {
            key = "sonyModulePath";
        } else {
            key = "intrinsicModulePath";
        }
        if (ArkCore->getRegistry()->getValue(igRegistry::SECTION_CORE, key, path, "", 0)) {
            igPsx2Folder::trimPath(path);
            const char *dir = path->getBuffer();
            igMemoryPool *allocator = currentAllocator();
            joined = (char *)allocator->malloc(strlen(dir) + strlen(name) + 2); /* the slash and the end */
            sprintf(joined, "%s/%s", dir, name);
        } else if (g_igPsx2_useCdrom != 0) {
            igMemoryPool *allocator = currentAllocator();
            joined = (char *)allocator->malloc(strlen(name) + sizeof("\\MODULES\\"));
            sprintf(joined, "\\MODULES\\%s", name);
        } else {
            igMemoryPool *allocator = currentAllocator();
            char *candidate = (char *)allocator->malloc(strlen(name) + 40); /* the longest directory below has 35 characters */
            int i;
            if (kind == kIopModuleSony) {
                dirs[0] = "/usr/local/sce/iop/modules";
                dirs[1] = "c:/usr/local/sce/iop/modules";
                dirs[2] = "c:/cygwin/usr/local/sce/iop/modules";
            } else {
                dirs[0] = "/usr/local/Alchemy/iop/modules";
                dirs[1] = "c:/Alchemy/iop/modules";
                dirs[2] = 0;
            }
            for (i = 0; i < MODULE_DIRS; i++) {
                if (dirs[i] != 0) {
                    sprintf(candidate, "%s/%s", dirs[i], name);
                    resolved = igPsx2File::makeCompletePath(candidate);
                    int file = sceOpen(resolved, SCE_RDONLY);
                    if (file < 0) {
                        Gap::Core::igMemory::igFree(resolved);
                        continue;
                    }
                    sceClose(file);
                    break;
                }
            }
            Gap::Core::igMemory::igFree(candidate);
            if (i == MODULE_DIRS) {
                return 0;
            }
        }
    }
    if (resolved == 0) {
        resolved = igPsx2File::makeCompletePath(joined);
        Gap::Core::igMemory::igFree(joined);
    }
    if (strlen(resolved) > kLoadFileLength) {
        Gap::Core::igMemory::igFree(resolved);
        return 0;
    }
    return resolved;
}

extern "C" igResult igPsx2_LoadIopModuleEx(const char *name, int kind, int argLength, const char *args, int *moduleId);

igResult igPsx2_LoadIopModule(const char *name, int kind, int argLength, const char *args) {
    int moduleId;
    return igPsx2_LoadIopModuleEx(name, kind, argLength, args, &moduleId);
}

/* Resolves the module path, loads it over SIF (retrying cdrom loads until they succeed) and
 * returns the IOP module id through moduleId. */
igResult igPsx2_LoadIopModuleEx(const char *name, int kind, int argLength, const char *args, int *moduleId) {
    int id;

    if (argLength > kLoadFileLength) {
        return g_resultFailure;
    }
    char *path = resolveModulePath(name, kind);
    if (path == 0) {
        return g_resultFailure;
    }
    if (*path == 'c') {
        do {
            id = sceSifLoadModule(path, argLength, args);
        } while (id < 0);
    } else {
        id = sceSifLoadModule(path, argLength, args);
    }
    if (id < 0) {
        Gap::Core::igMemory::igFree(path);
        return g_resultFailure;
    }
    *moduleId = id;
    Gap::Core::igMemory::igFree(path);
    return g_resultSuccess;
}

/* Empty in retail. */
static void beforeRebootIop()
{
}

int g_igPsx2_sifCmdBufferCount = 5;
bool g_igPsx2_resetIopServices = true;
const char *g_igPsx2_iopImagePath;
char *g_igPsx2_loadFileModule;
char *g_alchemyIniPath;
char *g_igPsx2_atfilePrefix;

static void rebootIop() {
    sceDmaReset(1);
    if (g_igPsx2_iopImagePath != 0) {
        sceSifInitRpc(0);
        if (g_igPsx2_useCdrom != 0) {
            sceCdInit(0);
        }
        if (g_igPsx2_loadFileModule != 0) {
            while (sceSifLoadModule(g_igPsx2_loadFileModule, 0, 0) < 0) {
            }
        }
        while (!sceSifRebootIop(g_igPsx2_iopImagePath)) {
        }
        while (!sceSifSyncIop()) {
        }
        g_igPsx2_resetIopServices = true;
    }
    if (g_igPsx2_resetIopServices) {
        sceSifInitRpc(0);
        if (g_igPsx2_loadFileModule != 0) {
            sceSifLoadFileReset();
        }
        sceFsReset();
        int device = g_igPsx2_useCdrom; /* 1 a CD, 2 a DVD */
        if (device == 1 || device == 0) {
            sceCdInit(0);
            sceCdMmode(SCECdCD);
        } else if (device == 2) {
            sceCdInit(0);
            sceCdMmode(SCECdDVD);
        }
        sceSifInitCmd();
        int count = g_igPsx2_sifCmdBufferCount;
        sceSifSetCmdBuffer((sceSifCmdData *)Gap::Core::igSystemMalloc(count * sizeof(sceSifCmdData)), count);
    }
}

void igPsx2_InitializeIop(void) {
    beforeRebootIop();
    rebootIop();
}

static inline igMemoryPool *fileAllocator(void) {
    igMemoryPool *current = Memory_GetCurrentAllocator();
    return g_useOwnerAllocator ? current : igGetMemoryPool(kIGMemoryPoolHandleSystem);
}

void igPsx2_SetupOutputFiles(void) {
    bool enabled;
    ArkCore->getRegistry()->getValue(igRegistry::SECTION_CORE, "useOutputFilesForAtmon", enabled, 1, 0);
    if (enabled) {
        Gap::Core::igOutput::setStandardOutFile(0);
        Gap::Core::igOutput::setStandardErrorFile(0);
        igSmartPointer<igPsx2File> out = igPsx2File::_instantiateRefFromPool(fileAllocator());
        igSmartPointer<igPsx2File> error = igPsx2File::_instantiateRefFromPool(fileAllocator());
        if (g_igPsx2_useCdrom != 0) {
            out->setPrefix(g_igPsx2_atfilePrefix);
            error->setPrefix(g_igPsx2_atfilePrefix);
        }
        if (out->fopen("stdout.txt", "wb") != 0) {
            Gap::Core::igOutput::setStandardOutFile(out);
        }
        if (error->fopen("stderr.txt", "wb") != 0) {
            Gap::Core::igOutput::setStandardErrorFile(error);
        }
    }
}

igResult igPsx2_SetAtfilePrefix(const char *text) {
    if (text != 0 && strncasecmp(text, "atfile:", 7) == 0) {
        const char *cursor = text + 7;
        do {
            cursor += 1;
        } while (*cursor != ',');
        int length = cursor - text + 1;
        g_igPsx2_atfilePrefix = (char *)Gap::Core::igSystemMalloc(length + 1);
        strncpy(g_igPsx2_atfilePrefix, text, length);
        g_igPsx2_atfilePrefix[length] = 0;
        igPsx2File::defaultPrefix = g_igPsx2_atfilePrefix;
        igPsx2Media::setDevicePrefix(g_igPsx2_atfilePrefix);
        return g_resultSuccess;
    } else {
        return g_resultFailure;
    }
}
