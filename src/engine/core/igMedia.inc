namespace Gap {
namespace Core {
igMedia *igMedia::gDefaultMedia;
igSmartPointer<igMediaList> igMedia::gRegisteredMedia;

igMedia *igMedia::findMedia(const char *filename) {
    const char *colon = strchr(filename, ':');
    if (colon != 0) {
        int prefixLength = colon - filename;
        /* A bug of the original: the test is the wrong way round. With one medium the loop looks at it and then in front
         * of the list, with more it does not run at all. */
        for (int i = gRegisteredMedia->getCount() - 1; i <= 0; i--) {
            igMedia *media = gRegisteredMedia->get(i);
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
