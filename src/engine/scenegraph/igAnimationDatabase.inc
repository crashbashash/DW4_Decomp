namespace Gap {
namespace Sg {

/* The object a file refers to by {key}: the database itself, one of its named objects, or a track's transform source
 * named "__TS__<animation> <track>". */
void *igAnimationDatabase::resolve(const char *key) {
    static igObjectRefMetaField *trackListField;
    int trackIndex;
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
            trackListField = dw4_cast_or_null<igObjectRefMetaField>((igObject *)igMetaObject_FindFieldByName(igAnimation::getClassMeta(), "_trackList"));
        }
        sscanf(key + strlen("__TS__"), "%s %d", animationName, &trackIndex);
        igSmartPointer<igAnimation> animation((igAnimation *)_animationList->search((igStringMetaField *)igNamedObject::k_name, animationName), kRetainReference);
        if (animation.get() != 0) {
            igSmartPointer<igAnimationTrackList> tracks(dw4_cast_or_null<igAnimationTrackList>(*(igObject **)((char *)animation.get() + trackListField->_offset)), kRetainReference);
            if (tracks.get() != 0) {
                igSmartPointer<igAnimationTrack> track(tracks->get(trackIndex), kRetainReference);
                if (track.get() != 0) {
                    found = track->_source;
                }
            }
        }
    }
    igSmartPointer<igObject> held = igSmartPointer<igObject>(found, kRetainReference);
    return found;
}
}
}

/* Gives the object's name to the file when the list holds the object. */
bool igAnimationDatabase_ResolveInList(Gap::Sg::igAnimationDatabase *database, Gap::Core::igObjectList *list, Gap::Core::igDirectory *file, Gap::Core::igObject *object) {
    igSmartPointer<Gap::Core::igObject> held(object, kRetainReference);
    if (list->find(held.get(), 0) != -1) {
        igSmartPointer<Gap::Core::igNamedObject> named(dw4_cast_or_null<Gap::Core::igNamedObject>(held.get()), kRetainReference);
        if (named.get() != 0) {
            return igDirectory_AddExternalInfoRef(file, database, named->getName(), object);
        }
    }
    return false;
}

namespace Gap {
namespace Sg {

/* The reverse of resolve: gives the file the name of an object the database holds. */
bool igAnimationDatabase::attemptResolve(igDirectory *file, void *ref) {
    static igObjectRefMetaField *trackListField;
    char name[4096];
    igObject *object = (igObject *)ref;
    if (object == this) {
        return igDirectory_AddExternalInfoRef(file, this, getName(), object);
    }
    if (igAnimationDatabase_ResolveInList(this, _animationList, file, object) == true) {
        return true;
    }
    if (igAnimationDatabase_ResolveInList(this, _skeletonList, file, object) == true) {
        return true;
    }
    if (igAnimationDatabase_ResolveInList(this, _skinList, file, object) == true) {
        return true;
    }
    if (igAnimationDatabase_ResolveInList(this, _appearanceList, file, object) == true) {
        return true;
    }
    if (igAnimationDatabase_ResolveInList(this, _combinerList, file, object) == true) {
        return true;
    }
    igSmartPointer<igObject> held(object, kRetainReference);
    igSmartPointer<igTransformSource> source(dw4_cast_or_null<igTransformSource>(held.get()), kRetainReference);
    if (source.get() != 0 && _directory->binaryFind((igRefMetaField *)igDirEntry::k_ref, ref) < _directory->_count) {
        if (trackListField == 0) {
            trackListField = dw4_cast_or_null<igObjectRefMetaField>((igObject *)igMetaObject_FindFieldByName(igAnimation::getClassMeta(), "_trackList"));
        }
        int i;
        int animationCount = _animationList->_count;
        for (i = 0; i < animationCount; i++) {
            igSmartPointer<igAnimation> animation(_animationList->get(i), kRetainReference);
            igSmartPointer<igAnimationTrackList> tracks(dw4_cast_or_null<igAnimationTrackList>(*(igObject **)((char *)animation.get() + trackListField->_offset)), kRetainReference);
            igAnimationTrackList *trackList = tracks.get();
            igTransformSource *target = source.get();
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
