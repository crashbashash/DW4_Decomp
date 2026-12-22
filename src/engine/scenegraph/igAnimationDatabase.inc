namespace Gap {
namespace Sg {

/* The object a file refers to by {key}: the database itself, one of its named objects, or a track's transform source
 * named "__TS__ <animation> <track>". */
void *igAnimationDatabase::resolve(const char *key) {
    static igObjectRefMetaField *trackListField;
    char animationName[4096];
    if (strcmp(key, getName()) == 0) {
        return this;
    }
    igObject *found = _skeletonList->search((igStringMetaField *)igNamedObject::k_name, key);
    if (found == 0) {
        found = _skinList->search((igStringMetaField *)igNamedObject::k_name, key);
    }
    if (found == 0) {
        found = _animationList->search((igStringMetaField *)igNamedObject::k_name, key);
    }
    if (found == 0) {
        found = _appearanceList->search((igStringMetaField *)igNamedObject::k_name, key);
    }
    if (found == 0) {
        found = _combinerList->search((igStringMetaField *)igNamedObject::k_name, key);
    }
    if (strncmp(key, "__TS__", strlen("__TS__")) == 0) {
        if (trackListField == 0) {
            trackListField = dw4_cast_or_null<igObjectRefMetaField>(igAnimation::getClassMeta()->getMetaField("_trackList"));
        }
        int trackIndex;
        sscanf(key + strlen("__TS__"), "%s %d", animationName, &trackIndex);
        igSmartPointer<igAnimation> animation(_animationList->search((igStringMetaField *)igNamedObject::k_name, animationName));
        if (animation != 0) {
            igSmartPointer<igAnimationTrackList> tracks(dw4_cast_or_null<igAnimationTrackList>(trackListField->get(animation)));
            if (tracks != 0) {
                igSmartPointer<igAnimationTrack> track(tracks->get(trackIndex));
                if (track != 0) {
                    found = track->_source;
                }
            }
        }
    }
    igSmartPointer<igObject> held = igSmartPointer<igObject>(found);
    return found;
}

/* Gives the object's name to the file when the list holds the object. */
bool igAnimationDatabase::resolveInList(igObjectList *list, igDirectory *file, igObject *object) {
    igSmartPointer<igObject> held(object);
    if (list->find(held, 0) != -1) {
        igSmartPointer<igNamedObject> named(dw4_cast_or_null<igNamedObject>(held));
        if (named != 0) {
            return igDirectory_AddExternalInfoRef(file, this, named->getName(), object);
        }
    }
    return false;
}

/* The reverse of resolve: gives the file the name of an object the database holds. False when it holds no such
 * object. */
bool igAnimationDatabase::attemptResolve(igDirectory *file, void *ref) {
    static igObjectRefMetaField *trackListField;
    char name[4096];
    igObject *object = (igObject *)ref;
    if (object == this) {
        return igDirectory_AddExternalInfoRef(file, this, getName(), object);
    }
    if (resolveInList(_animationList, file, object) == true) {
        return true;
    }
    if (resolveInList(_skeletonList, file, object) == true) {
        return true;
    }
    if (resolveInList(_skinList, file, object) == true) {
        return true;
    }
    if (resolveInList(_appearanceList, file, object) == true) {
        return true;
    }
    if (resolveInList(_combinerList, file, object) == true) {
        return true;
    }
    /* A transform source has no name of its own. If the database's directory knows it, it goes by the animation and the
     * number of the track that uses it. */
    igSmartPointer<igObject> held(object);
    igSmartPointer<igTransformSource> source(dw4_cast_or_null<igTransformSource>(held));
    if (source.get() != 0 && _directory->binaryFind((igRefMetaField *)igDirEntry::k_ref, ref) < _directory->_count) {
        if (trackListField == 0) {
            trackListField = dw4_cast_or_null<igObjectRefMetaField>(igAnimation::getClassMeta()->getMetaField("_trackList"));
        }
        int animationCount = _animationList->getCount();
        for (int i = 0; i < animationCount; i++) {
            igSmartPointer<igAnimation> animation(_animationList->get(i));
            igSmartPointer<igAnimationTrackList> tracks(dw4_cast_or_null<igAnimationTrackList>(trackListField->get(animation)));
            igAnimationTrackList *trackList = tracks;
            igTransformSource *target = source;
            int trackCount = trackList->_count;
            for (int j = 0; j < trackCount; j++) {
                if (trackList->get(j)->_source == target) {
                    sprintf(name, "%s %s %d", "__TS__", animation->getName(), j);
                    return igDirectory_AddExternalInfoRef(file, this, name, object);
                }
            }
        }
    }
    return false;
}
}
}
