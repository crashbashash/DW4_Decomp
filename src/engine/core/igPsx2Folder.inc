#include "dw4/sony/sifdev.h"

/* sceGetstat's sce_stat and sceDread's sce_dirent (Sony sifdev.h). */
struct FolderFileStat { int mode; char rest[60]; };
struct FolderEntry { FolderFileStat stat; char name[256]; void *reserved; };
enum { SCE_STM_FMT = 0xF000, SCE_STM_FDIR = 0x1000 };

namespace Gap {
namespace Core {

/* Lists the folder's files: each sceDread entry's full path is stat'ed and directories skipped. */
igSmartPointer<igStringRefList> igPsx2Folder::getFiles() const
{
    FolderEntry entry;
    FolderFileStat stat;
    int handle = sceDopen(_folderName.p);
    if (handle < 0) {
        return 0;
    }
    igSmartPointer<igStringRefList> list = igStringRefList::_instantiateRefFromPool(getMemoryPool());
    igStringObjRef path = igStringObj::_instantiateRefFromPool(getMemoryPool());
    while (sceDread(handle, &entry) != 0) {
        /* matching construct: the name is addressed as the byte after the stat here and as entry.name below; one
         * spelling for both is common-subexpression-eliminated into a saved register retail does not use */
        path->printf("%s/%s", _folderName.p, (char *)(&entry.stat + 1));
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

/* Lists the folder's subdirectories, the same walk keeping only S_IFDIR entries. */
igSmartPointer<igStringRefList> igPsx2Folder::getSubFolders() const
{
    FolderEntry entry;
    FolderFileStat stat;
    int handle = sceDopen(_folderName.p);
    if (handle < 0) {
        return 0;
    }
    igSmartPointer<igStringRefList> list = igStringRefList::_instantiateRefFromPool(getMemoryPool());
    igStringObjRef path = igStringObj::_instantiateRefFromPool(getMemoryPool());
    while (sceDread(handle, &entry) != 0) {
        /* matching construct: the name is addressed as the byte after the stat here and as entry.name below; one
         * spelling for both is common-subexpression-eliminated into a saved register retail does not use */
        path->printf("%s/%s", _folderName.p, (char *)(&entry.stat + 1));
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
        /* The empty result is built with the retaining constructor: retail stores the 0 into the
         * result and re-reads it for the reference-count test. */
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
    int i;
    char *s;
    int c;

    s = (char *)path->getBuffer();
    i = strlen(s) - 1;
    while ((c = s[i]) == ' ' || c == '\t') {
        i--;
    }
    if (c != '\\') {
        if (c != '/') {
            i += 1;
        }
    }
    s[i] = 0;
}
}
}
