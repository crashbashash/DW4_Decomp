namespace Gap {
namespace Core {

/* An entry of any kind: igIGBFile and igDirectory call these functions without asking for the kind, and what is empty here is a
 * step that an entry need not have. igObjectDirEntry, igMemoryDirEntry and the entries for other files override the steps they
 * do have.
 *
 * refEntry and releaseEntry count and give up the reference a file holds to the entry's object while it is written or read. */
void igDirEntry::refEntry(void *ref) {

}

void igDirEntry::releaseEntry(void *ref) {

}

/* The entry that stands for this one in the file: an equal one that is already there, or itself. */
igDirEntry *igDirEntry::share(igIGBFile *igb) {
    return this;
}

int igDirEntry::refNeedsEntryForPostFileReadCleanup() {
    return 0;
}

void igDirEntry::setMemoryPoolHandle(int handle) {

}

int igDirEntry::getMemoryPoolHandle() {
    return -1;
}

/* The steps of writing a file, and below them those of reading one. */
void igDirEntry::writeMemorySpecial(igIGBFile *igb) {

}

void igDirEntry::writeWrite(igIGBFile *igb) {

}

void igDirEntry::writeMakeProxy(igIGBFile *igb) {

}

void igDirEntry::writeComputeBufferSize(igIGBFile *igb) {

}

void igDirEntry::readMemorySpecial(igIGBFile *igb) {

}

void igDirEntry::readFinishConstruction(bool doMakeConcrete) {

}

void igDirEntry::readPostRead(igIGBFile *igb) {

}

/* Files older than the version with lists of fields are read with readReadVersion3, all others with readRead. */
void igDirEntry::readReadVersion3(igIGBFile *igb) {

}

void igDirEntry::readRead(igIGBFile *igb) {

}

void igDirEntry::readPreRead(igIGBFile *igb) {

}

/* The first step of reading: an object's entry finds its class and makes the object, an entry for another file loads that file. */
void igDirEntry::readSetup(igIGBFile *igb) {

}

void igDirEntry::initDefaults() {
    igObject::initDefaults();
    setName(0);
}

void igDirEntry::setRef(void *refParam) {
    _ref = refParam;
}

/* Count and give up a reference to the object, for an entry that has one. igDirectory::setRef calls refRef; nothing
 * calls releaseRef. */
void igDirEntry::refRef(void *refParam) {

}

void igDirEntry::releaseRef(void *refParam) {

}
}
}
