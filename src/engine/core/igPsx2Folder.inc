#include "dw4/sony/sifdev.h"

/* sceGetstat's sce_stat and sceDread's sce_dirent (Sony sifdev.h). */
struct FolderFileStat {
    int mode;
    char rest[60];
};
struct FolderEntry {
    FolderFileStat stat;
    char name[256];
    void *reserved;
};
enum { SCE_STM_FMT = 0xF000, SCE_STM_FDIR = 0x1000 };

namespace Gap {
namespace Core {

/* The names of the files in the folder, without the folders. */
igSmartPointer<igStringRefList> igPsx2Folder::getFiles() const
{
    FolderEntry entry;
    int handle = sceDopen(_folderName.p);
    if (handle < 0) {
        return 0;
    }
    igSmartPointer<igStringRefList> list = igStringRefList::_instantiateRefFromPool(getMemoryPool());
    igStringObjRef path = igStringObj::_instantiateRefFromPool(getMemoryPool());
    while (sceDread(handle, &entry) != 0) {
        FolderFileStat stat;
        path->printf("%s/%s", _folderName.p, entry.name);
        const char *full = path->getBuffer();
        if (sceGetstat(full, &stat) != 0) {
            continue;
        }
        if ((stat.mode & SCE_STM_FMT) == SCE_STM_FDIR) {
            continue;
        }
        list->append(entry.name);
    }
    sceDclose(handle);
    return list;
}

/* The same for the folders in it. */
igSmartPointer<igStringRefList> igPsx2Folder::getSubFolders() const
{
    FolderEntry entry;
    int handle = sceDopen(_folderName.p);
    if (handle < 0) {
        return 0;
    }
    igSmartPointer<igStringRefList> list = igStringRefList::_instantiateRefFromPool(getMemoryPool());
    igStringObjRef path = igStringObj::_instantiateRefFromPool(getMemoryPool());
    while (sceDread(handle, &entry) != 0) {
        FolderFileStat stat;
        path->printf("%s/%s", _folderName.p, entry.name);
        const char *full = path->getBuffer();
        if (sceGetstat(full, &stat) != 0) {
            continue;
        }
        if ((stat.mode & SCE_STM_FMT) != SCE_STM_FDIR) {
            continue;
        }
        list->append(entry.name);
    }
    sceDclose(handle);
    return list;
}

igSmartPointer<igStringRefList> igPsx2Folder::getFilesAndSubFolders() const
{
    FolderEntry entry;
    int handle = sceDopen(_folderName.p);
    if (handle < 0) {
        return 0;
    }
    igSmartPointer<igStringRefList> list = igStringRefList::_instantiateRefFromPool(getMemoryPool());
    while (sceDread(handle, &entry) != 0) {
        list->append(entry.name);
    }
    sceDclose(handle);
    return list;
}

void igPsx2Folder::trimPath(igStringObj *path) {
    int last;

    char *text = (char *)path->getBuffer();
    int end = strlen(text) - 1;
    while ((last = text[end]) == ' ' || last == '\t') {
        end--;
    }
    if (last != '\\') {
        if (last != '/') {
            end += 1;
        }
    }
    text[end] = 0;
}
}
}
