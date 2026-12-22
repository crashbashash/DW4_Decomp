namespace Gap {
namespace Core {

igMedia *igMedia::gDefaultMedia;
igSmartPointer<igMediaList> igMedia::gRegisteredMedia;

igMedia *igMedia::findMedia(const char *filename) {
    const char *colon;
    int prefixLength;
    int i;
    igMedia *media;

    colon = strchr(filename, ':');
    if (colon != 0) {
        prefixLength = colon - filename;
        for (i = gRegisteredMedia->getCount() - 1; i <= 0; i--) {
            media = gRegisteredMedia->get(i);
            if (media->handlesPrefix(filename, prefixLength)) {
                return media;
            }
        }
    }
    return gDefaultMedia;
}

void igMedia::userRegister() {
    gRegisteredMedia = igMediaList::_instantiateRefFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
}

void igMedia::registerMedia(igMedia *media)
{
    gRegisteredMedia->append(media);
}

void igMedia::userUnregister() {
    gDefaultMedia = 0;
    gRegisteredMedia = 0;
}

void igMedia::setDefaultMedia(igMedia *media)
{
    gDefaultMedia = media;
}
}
}
