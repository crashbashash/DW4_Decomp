namespace Gap {
namespace Sg {

void igTransformSequence1_5::validateKeyframes() {
    int n, i; float *a; float *b; float dot;
    if (getComponentChannels() & 2) {
        n = getKeyFrameCount();
        for (i = 0; i < n - 1; i++) {
            a = (float *)getQuaternion(i);
            b = (float *)getQuaternion(i + 1);
            dot = a[0]*b[0] + a[1]*b[1] + a[2]*b[2] + a[3]*b[3];
            if (dot < -0.999989986f) {
                b[0] = -b[0]; b[1] = -b[1]; b[2] = -b[2]; b[3] = -b[3];
            }
        }
    }
}

/* Address of key {index} in this sequence's quaternion track, or 0 when the sequence does not
 * drive that channel. _drivenChannels is a bitmask (1 = translation, 2 and 4 = the two rotation
 * slots, 8 = scale); the key array starts 16 bytes into the list object and each key is 0x10
 * bytes. */

igVec4f const *igTransformSequence1_5::getQuaternion(int index) const {
    if (_drivenChannels & 2) {
        return (const igVec4f *)_quatList->_data + index;
    }
    return 0;
}

void igTransformSequence1_5::setKeyFrameTimeOffset(long long arg1) {
    _keyframeTimeOffset = arg1;
}

void igTransformSequence1_5::setMatrix(int index, const igMatrix44f *matrix) {
    KeyMatrixView *m = (KeyMatrixView *)matrix;
    KeySequenceView *o = (KeySequenceView *)this;
    int off;
    int i;
    KeyQuatView *q;
    float *s;
    float *pz;
    float *py;
    float z;
    float y;
    float x;
    float euler[3];
    float inv[3];
    float rot[16];
    if (_drivenChannels & 1) {
        igVec3f *t = &o->_xlateList->_data[index];
        t->vec[0] = m->tx;
        t->vec[1] = m->ty;
        t->vec[2] = m->tz;
    }
    igMatrix44f_SetIdentity(rot);
    if (_drivenChannels & 8) {
        s = (float *)&o->_scaleList->_data[index];
        for (i = 0; i < 3; i++) {
            float *r = m->r[i];
            s[i] = sqrtf(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]);
        }
        igMatrix44f_Copy(rot, (const float *)m);
        if (igMatrix44f_Determinant((const float *)m) < 0.0f) {
            s[0] = -s[0];
            s[1] = -s[1];
            s[2] = -s[2];
        }
        {
                        z = 1.0f / s[2];
            x = 1.0f / s[0];
            y = 1.0f / s[1];
            inv[0] = x;
            inv[2] = z;
            inv[1] = y;
        }
        igMatrix44f_PreScale(rot, inv);
    } else {
        igMatrix44f_Copy(rot, (const float *)m);
    }
    if (_drivenChannels & 2) {
        ((igQuaternionf *)&o->_quatList->_data[index])->setMatrix(*(igMatrix44f *)rot);
    } else if (_drivenChannels & 4) {
        off = index * 16;
        ((igQuaternionf *)((char *)o->_quatList->_data + off))->setMatrix(*(igMatrix44f *)rot);
        pz = &euler[2];
        py = &euler[1];
        ((igQuaternionf *)((char *)o->_quatList->_data + off))->getRotationRadians(euler[0], *py, *pz);
        euler[0] = euler[0] * 57.29578f;
        *py = *py * 57.29578f;
        *pz = *pz * 57.29578f;
        q = (KeyQuatView *)((char *)o->_quatList->_data + off);
        {
            float a;
            float b;
            float c;
            c = *pz;
            b = *py;
            a = euler[0];
            q->x = a;
            q->y = b;
            q->z = c;
        }
        q->w = 0.0f;
    }
}

/* matching construct: the list/arena-reference fields are 4-byte handles; the casts give the typed list views (no layout effect).
 * The three interpolation-data lists (+60/+64/+68) are hypothesised to be Vec3f lists (12-byte elements, two per key); kept as igDataList. */
void igTransformSequence1_5::insertKeyFrame(int idx) {
    long long sp216;
    igVec3f sp200;
    igVec3f sp184;
    igVec3f sp168;
    igVec3f sp152;
    igVec3f sp136;
    igVec3f sp120;
    igVec3f sp104;
    igVec3f sp88;
    V4_1dda90 sp64;
    int s0;
    sp216 = _timeListLong->get(idx);
    List_InsertBytes((::igDataList *)_timeListLong.p, idx, 1, &sp216, 8);
    if (_drivenChannels & 1) {
        sp200 = ((igVec3f *)_xlateList->_data)[idx];
        List_InsertBytes((::igDataList *)_xlateList.p, idx, 1, &sp200, 12);
        if (_interpolationDataTranslation != 0) {
            s0 = idx * 2;
            sp184 = ((igVec3f *)_interpolationDataTranslation->_data)[idx * 2];
            sp168 = ((igVec3f *)_interpolationDataTranslation->_data)[s0 + 1];
            List_InsertBytes((::igDataList *)_interpolationDataTranslation.p, s0, 1, &sp168, 12);
            List_InsertBytes((::igDataList *)_interpolationDataTranslation.p, s0, 1, &sp184, 12);
        }
    }
    if (_drivenChannels & 8) {
        sp152 = ((igVec3f *)_scaleList->_data)[idx];
        List_InsertBytes((::igDataList *)_scaleList.p, idx, 1, &sp152, 12);
        if (_interpolationDataScale != 0) {
            s0 = idx * 2;
            sp136 = ((igVec3f *)_interpolationDataScale->_data)[idx * 2];
            sp120 = ((igVec3f *)_interpolationDataScale->_data)[s0 + 1];
            List_InsertBytes((::igDataList *)_interpolationDataScale.p, s0, 1, &sp120, 12);
            List_InsertBytes((::igDataList *)_interpolationDataScale.p, s0, 1, &sp136, 12);
        }
    }
    if ((_drivenChannels & 2) || (_drivenChannels & 4)) {
        sp64 = ((V4_1dda90 *)_quatList->_data)[idx];
        List_InsertBytes((::igDataList *)_quatList.p, idx, 1, &sp64, 16);
        if (_interpolationDataRotation != 0) {
            s0 = idx * 2;
            sp104 = ((igVec3f *)_interpolationDataRotation->_data)[idx * 2];
            sp88 = ((igVec3f *)_interpolationDataRotation->_data)[s0 + 1];
            List_InsertBytes((::igDataList *)_interpolationDataRotation.p, s0, 1, &sp88, 12);
            List_InsertBytes((::igDataList *)_interpolationDataRotation.p, s0, 1, &sp104, 12);
        }
    }
}

/* Builds key {index}'s transform: rotation (quaternion, or Euler angles in degrees) about the centre of
 * rotation, then the translation, then the scale. */
void igTransformSequence1_5::getMatrix(int index, igMatrix44f *matrixOut) const {
    float *matrix = (float *)matrixOut;
    bool rotated = false;
    igMatrix44f_SetIdentity(matrix);
    if (_drivenChannels & 2) {
        ((igQuaternionf *)&((igTDataList<KeyQuatView> *)_quatList.p)->_data[index])->getMatrix(*matrixOut);
        rotated = true;
    } else if (_drivenChannels & 4) {
        KeyQuatView *euler = &((igTDataList<KeyQuatView> *)_quatList.p)->_data[index];
        igMatrix44f_SetEulerRotation(matrix, degToRad(euler->x), degToRad(euler->y), degToRad(euler->z));
        rotated = true;
    }
    if (rotated) {
        float center[3];
        float moved[3];
        center[0] = _centerOfRotation[0];
        center[1] = _centerOfRotation[1];
        center[2] = _centerOfRotation[2];
        Vec3f_TransformDirection(moved, center, matrix);
        center[0] -= moved[0];
        center[1] -= moved[1];
        center[2] -= moved[2];
        matrix[12] = center[0];
        matrix[13] = center[1];
        matrix[14] = center[2];
    }
    if (_drivenChannels & 1) {
        igVec3f translation = ((igTDataList<igVec3f> *)_xlateList.p)->_data[index];
        matrix[12] += translation[0];
        matrix[13] += translation[1];
        matrix[14] += translation[2];
    }
    if (_drivenChannels & 8) {
        igVec3f scale = ((igTDataList<igVec3f> *)_scaleList.p)->_data[index];
        igMatrix44f_PreScale(matrix, (const float *)&scale);
    }
}
}
}

void FUN_001ddfd0(void) {
    int temp_v0;

    if (Gap::Sg::igTransformSequence1_5::getClassMeta() != 0) {
        temp_v0 = (int)igMetaObject_FindFieldByName(Gap::Sg::igTransformSequence1_5::getClassMeta(), "_interpolationMethod");
        if (temp_v0 != 0) {
            ((Gap::Core::igCharArrayMetaField *)temp_v0)->setDefault(0, 1);
            ((Gap::Core::igCharArrayMetaField *)temp_v0)->setDefault(1, 3);
            ((Gap::Core::igCharArrayMetaField *)temp_v0)->setDefault(2, 1);
        }
    }
}

namespace Gap {
namespace Sg {

void igTransformSequence1_5::setInterpolationMethod(int channel, unsigned int mode) {
    TransformSequenceView *s = (TransformSequenceView *)this;
    if ((s->channels & channel) == 0) { return; }
    switch (channel) {
    case 1:
        if (mode < 3) {
            s->translationMode = mode;
            if (mode == 2) {
                assignRef(s->translations, SeqTempRef((SeqData *)Gap::Math::igVec3fList::_instantiateFromPool(((Gap::Core::igObject *)this)->getMemoryPool())));
                setCount_1de040(s->translations, s->keys->count * 2, 12);
            } else {
                releaseRef_1de040(s->translations);
                s->translations = 0;
            }
        }
        break;
    case 2:
        if (mode <= 1 || mode == 3) {
            s->rotationMode = mode;
            releaseRef_1de040(s->rotations);
            s->rotations = 0;
        }
        break;
    case 4:
        if (mode < 3) {
            s->rotationMode = mode;
            if (mode == 2) {
                assignRef(s->rotations, SeqTempRef((SeqData *)Gap::Math::igVec3fList::_instantiateFromPool(((Gap::Core::igObject *)this)->getMemoryPool())));
                setCount_1de040(s->rotations, s->keys->count * 2, 12);
            } else {
                releaseRef_1de040(s->rotations);
                s->rotations = 0;
            }
        }
        break;
    case 8:
        if (mode < 3) {
            s->scaleMode = mode;
            if (mode == 2) {
                assignRef(s->scales, SeqTempRef((SeqData *)Gap::Math::igVec3fList::_instantiateFromPool(((Gap::Core::igObject *)this)->getMemoryPool())));
                setCount_1de040(s->scales, s->keys->count * 2, 12);
            } else {
                releaseRef_1de040(s->scales);
                s->scales = 0;
            }
        }
        break;
    }
}

int igTransformSequence1_5::getInterpolationMethod(int arg1) const {
    if (!(_drivenChannels & arg1)) {
        return -1;
    }
    switch (arg1) {
    case 1:
        return _interpolationMethod[0];
    case 2:
    case 4:
        return *(unsigned char *)((char *)((::igTransformSequence1_5 *)this) + 74);
    case 8:
        return *(unsigned char *)((char *)((::igTransformSequence1_5 *)this) + 75);
    default:
        return -1;
    }
}

void igTransformSequence1_5::setComponentChannels(unsigned char channels) {
    TransformSequenceView *s = (TransformSequenceView *)this;
    unsigned char old;
    if ((channels & 2) != 0 && (channels & 4) != 0) { return; }
    old = s->channels;
    s->channels = channels;
    if ((channels & 1) != 0) {
        s->translationMode = 1;
        if ((old & 1) == 0) {
            assignRef_1de4e0(s->translationKeys, SeqTempRef((SeqData *)Gap::Math::igVec3fList::_instantiateFromPool(((Gap::Core::igObject *)this)->getMemoryPool())));
            setCount_1de4e0(s->translationKeys, s->keys->count, 12);
            releaseRef_1de4e0(s->translations);
            s->translations = 0;
        }
    } else {
        releaseRef_1de4e0(s->translationKeys);
        s->translationKeys = 0;
    }
    releaseRef_1de4e0(s->translations);
    s->translations = 0;
    if ((channels & 2) != 0 || (channels & 4) != 0) {
        if ((old & 2) == 0 && (old & 4) == 0) {
            assignRef_1de4e0(s->rotationKeys, SeqTempRef((SeqData *)Gap::Math::igQuaternionfList::_instantiateFromPool(((Gap::Core::igObject *)this)->getMemoryPool())));
            setCount_1de4e0(s->rotationKeys, s->keys->count, 16);
        }
        if ((channels & 2) != 0) {
            s->rotationMode = 3;
        } else {
            s->rotationMode = 1;
        }
    } else {
        releaseRef_1de4e0(s->rotationKeys);
        s->rotationKeys = 0;
    }
    releaseRef_1de4e0(s->rotations);
    s->rotations = 0;
    if ((channels & 8) != 0) {
        if ((old & 8) == 0) {
            assignRef_1de4e0(s->scaleKeys, SeqTempRef((SeqData *)Gap::Math::igVec3fList::_instantiateFromPool(((Gap::Core::igObject *)this)->getMemoryPool())));
            setCount_1de4e0(s->scaleKeys, s->keys->count, 12);
        }
        s->scaleMode = 1;
    } else {
        releaseRef_1de4e0(s->scaleKeys);
        s->scaleKeys = 0;
    }
    releaseRef_1de4e0(s->scales);
    s->scales = 0;
}

void igTransformSequence1_5::setInterpolationData(int idx, int ch, const igVec3f *bezierControlPoint1, const igVec3f *bezierControlPoint2) {
    igVec3f *p = (igVec3f *)bezierControlPoint1;
    igVec3f *q = (igVec3f *)bezierControlPoint2;
    L_1de9c0 *l;
    int n;
    int i;
    igVec3f *e;
    if (((T_1de9c0 *)this)->flags & ch) {
        l = 0;
        if (ch & 1) {
            l = ((T_1de9c0 *)this)->a;
        } else if ((ch & 2) || (ch & 4)) {
            l = ((T_1de9c0 *)this)->b;
        } else if (ch & 8) {
            l = ((T_1de9c0 *)this)->c;
        }
        if (l->count == 0) {
            n = ((T_1de9c0 *)this)->tl->count * 2;
            if (n >= 0) {
                if (n <= l->cap) {
                    l->count = n;
                } else {
                    ((Gap::Core::igDataList *)l)->resizeAndSetCount(n, 12);
                }
            }
        }
        Set::put(l, idx * 2, p);
        Set::put(l, (idx << 1) + 1, q);
    }
}

/* Address of key {index} in this sequence's quaternion track, or 0 when the sequence does not
 * drive that channel. _drivenChannels is a bitmask (1 = translation, 2 and 4 = the two rotation
 * slots, 8 = scale); the key array starts 16 bytes into the list object and each key is 0x10
 * bytes. */

igVec3f const *igTransformSequence1_5::getEulerRotation(int index) const {
    if (_drivenChannels & 4) {
        return (const igVec3f *)((char *)_quatList->_data + index * 0x10);
    }
    return 0;
}
}
}

typedef igSmartPointer<igTDataList<igVec3f> > Vec3fListRef;
typedef igSmartPointer<igTDataList<igVec4f> > QuaternionListRef;

/* The value between two keys of a translation, Euler or scale channel: the first key alone (method 0), linear
 * (method 1) or a cubic Bezier through the key's two control points. */
template <class T>
static inline void interpolateChannel(int method, const igSmartPointer<igTDataList<T> > &keys, const Vec3fListRef &controlPoints, float *out, int from, int to, float t) {
    if (method == 0) {
        const float *key = (*keys)[from].vec;
        out[0] = key[0];
        out[1] = key[1];
        out[2] = key[2];
        return;
    }
    if (method == 1) {
        ((igVec3f *)out)->lerp(t, *(const igVec3f *)(*keys)[from].vec, *(const igVec3f *)(*keys)[to].vec);
        return;
    }
    ((igVec3f *)out)->bezierInterpolate(t, *(const igVec3f *)(*keys)[from].vec, (*controlPoints)[from * 2],
                                        (*controlPoints)[from * 2 + 1], *(const igVec3f *)(*keys)[to].vec);
}

void igTransformSequence1_5_InterpolateTranslation(igTransformSequence1_5 *self, float *out, int from, int to, float t) {
    interpolateChannel(self->_interpolationMethod[0], (Vec3fListRef &)self->_xlateList,
                       (Vec3fListRef &)self->_interpolationDataTranslation, out, from, to, t);
}

static inline void setTranslationDelta(float *m, const igVec3f &a, const igVec3f &b) {
    float x = a.vec[0] - b.vec[0];
    float y = a.vec[1] - b.vec[1];
    float z = a.vec[2] - b.vec[2];
    m[12] = x;
    m[13] = y;
    m[14] = z;
}

/* The transform between keys {from} and {to}: rotation about the centre of rotation, translation, scale. */
void igTransformSequence1_5_InterpolateMatrix(igTransformSequence1_5 *self, igMatrix44f *matrix, int from, int to, float t) {
    float translation[3];
    float scale[3];
    float euler[3];
    igVec3f center;
    igVec3f moved;
    float quat[4];
    igMatrix44f_SetIdentity(matrix->m);
    if (self->_drivenChannels & 2) {
        igTransformSequence1_5_InterpolateRotation(self, quat, from, to, t);
        ((igQuaternionf *)quat)->getMatrix(*matrix);
    } else if (self->_drivenChannels & 4) {
        interpolateChannel(self->_interpolationMethod[1], (QuaternionListRef &)self->_quatList,
                           (Vec3fListRef &)self->_interpolationDataRotation, euler, from, to, t);
        igMatrix44f_SetEulerRotation(matrix->m, degToRad(euler[0]), degToRad(euler[1]), degToRad(euler[2]));
    } else {
        goto translate;
    }
    center.set(self->_centerOfRotation);
    moved = center;
    Vec3f_TransformDirection(moved.vec, center.vec, matrix->m);
    setTranslationDelta(matrix->m, center, moved);
translate:
    if (self->_drivenChannels & 1) {
        igTransformSequence1_5_InterpolateTranslation(self, translation, from, to, t);
        matrix->m[12] += translation[0];
        matrix->m[13] += translation[1];
        matrix->m[14] += translation[2];
    }
    if (self->_drivenChannels & 8) {
        interpolateChannel(self->_interpolationMethod[2], (Vec3fListRef &)self->_scaleList,
                           (Vec3fListRef &)self->_interpolationDataScale, scale, from, to, t);
        igMatrix44f_PreScale(matrix->m, scale);
    }
}

void igTransformSequence1_5_InterpolateRotation(igTransformSequence1_5 *self, float *out, int from, int to, float t) {
    unsigned char method = self->_interpolationMethod[1];
    if (method == 0) {
        float *key = (float *)(((igQuaternionfList *)self->_quatList)->_data + from * 16);
        out[0] = key[0];
        out[1] = key[1];
        out[2] = key[2];
        out[3] = key[3];
        return;
    }
    if (method == 3) {
        int keys = ((igQuaternionfList *)self->_quatList)->_data;
        ((igQuaternionf *)out)->slerp(t, *(igQuaternionf *)(keys + from * 16), *(igQuaternionf *)(keys + to * 16));
        return;
    }
    {
        int keys = ((igQuaternionfList *)self->_quatList)->_data;
        ((igQuaternionf *)out)->lerp(t, *(igQuaternionf *)(keys + from * 16), *(igQuaternionf *)(keys + to * 16));
    }
}

static inline long long keyTime(igLongList *times, unsigned int index) { return ((long long *)times->_data)[index]; }
static inline igLongList *keyTimes(igTransformSequence1_5 *self) { return (igLongList *)self->_timeListLong; }

/* Finds the keys bracketing {time}: walks {lastKey} forward or back from the previous search, returns the
 * pair in {key0}/{key1} and the fraction of the way from one to the other in {t}. The two loop tests read the
 * list through the cast and the other reads through keyTimes() (matching construct: the mix decides which
 * register holds the first list pointer). */
void igTransformSequence1_5_FindKeys(igTransformSequence1_5 *self, long long time, int *key0, int *key1, float *t, int *lastKey) {
    float elapsed;
    float span;
    if (time > keyTime(keyTimes(self), *lastKey)) {
        do {
            (*lastKey)++;
        } while (time > keyTime((igLongList *)self->_timeListLong, *lastKey));
    } else if (time < keyTime(keyTimes(self), *lastKey - 1)) {
        do {
            (*lastKey)--;
        } while (time < keyTime((igLongList *)self->_timeListLong, *lastKey - 1));
    }
    *key1 = *lastKey;
    *key0 = *lastKey - 1;
    elapsed = (float)(unsigned int)(int)((time - keyTime(keyTimes(self), *key0)) >> 18);
    span = (float)(unsigned int)(int)((keyTime(keyTimes(self), *key1) - keyTime(keyTimes(self), *key0)) >> 18);
    if (span < 9.99999997e-07f) {
        *t = 0.0f;
    } else {
        *t = elapsed / span;
    }
}

void igTransformSequence1_5_FindUniformKeys(SequenceKeyTimes *arg0, long long arg1, int *arg2, int *arg3, float *arg4) {
    float a = (float)(unsigned int)(arg1 >> 18);
    float b = (float)(unsigned int)(*arg0->_timeListLong->_data >> 18);
    *arg2 = (int)(a / b);
    *arg3 = *arg2 + 1;
    *arg4 = fmodf(a, b) / b;
}

namespace Gap {
namespace Sg {

/* Evaluates the whole transform at {time}: wraps the time by the play mode like evaluateRotation, finds the
 * bracketing keys and builds the interpolated matrix; a key-less or clamped time takes the key's own matrix. */
bool igTransformSequence1_5::getMatrix(igMatrix44f &matrix, long long time) {
    long long first;
    long long end;
    long long last;
    ::igLongList *times;
    long long duration;
    long long rem;
    float t;
    int key1;
    int key0;
    float span;

    long long now = time - _keyframeTimeOffset;
    if (!_uniformTimeEnabled) {
        times = (::igLongList *)_timeListLong.p;
        first = ((long long *)times->_data)[0];
        last = keyTime(times, times->_count - 1);
        duration = _animationDuration;
        end = first + duration;
    } else {
        times = (::igLongList *)_timeListLong.p;
        first = 0;
        last = ((long long *)times->_data)[0] * (long long)(((igQuaternionfList *)_quatList)->_count - 1);
        end = _animationDuration;
        duration = end;
    }
    if (duration == 0) {
        getMatrix(0, &matrix);
        return 1;
    }
    if (end < now) {
        switch (_playMode) {
        case 1:
            getMatrix(times->_count - 1, &matrix);
            return 1;
        case 3:
        case 0:
            getCycleTime(now - first, duration, &rem);
            now = first + rem;
            if (_lastTime != 1 && now < keyTime((::igLongList *)_timeListLong.p, _lastTime - 1)) {
                _lastTime = 1;
            }
            break;
        case 2: {
            unsigned long long cycle = (unsigned long long)(unsigned int)getCycleTime(now - first, duration, &rem);
            if ((int)cycle & 1) {
                now = end - rem;
            } else {
                now = first + rem;
            }
        } break;
        default:
            getMatrix(0, &matrix);
            return 1;
        }
    } else if (now < first) {
        getMatrix(0, &matrix);
        return 1;
    }
    if (last < now) {
        if (_playMode == 3) {
            float elapsed;
            key0 = ((::igLongList *)_timeListLong.p)->_count - 1;
            key1 = 0;
            if (!_uniformTimeEnabled) {
                elapsed = (float)(unsigned int)(int)((now - last) >> 18);
                span = (float)(unsigned int)(int)((end - last) >> 18);
            } else {
                span = (float)(unsigned int)(int)(((long long *)((::igLongList *)_timeListLong.p)->_data)[0] >> 18);
                elapsed = fmodf((float)(unsigned int)(int)(now >> 18), span);
            }
            if (span < 9.99999997e-07f) {
                t = 0.0f;
            } else {
                t = elapsed / span;
            }
        } else {
            getMatrix(getKeyFrameCount() - 1, &matrix);
            return 1;
        }
    } else if (!_uniformTimeEnabled) {
        igTransformSequence1_5_FindKeys((::igTransformSequence1_5 *)this, now, &key0, &key1, &t, &_lastTime);
    } else {
        igTransformSequence1_5_FindUniformKeys((SequenceKeyTimes *)this, now, &key0, &key1, &t);
    }
    igTransformSequence1_5_InterpolateMatrix((::igTransformSequence1_5 *)this, &matrix, key0, key1, t);
    return 1;
}

long long igTransformSequence1_5::getFirstFrameTime() {
    int r = ((O_1df6e0 *)this)->a();
    long long v = 0;
    if (r != 0) {
        v = ((O_1df6e0 *)this)->b(0);
    }
    return ((O_1df6e0 *)this)->f80 + v;
}

long long igTransformSequence1_5::getLastFrameTime() {
    return ((V_1df740 *)this)->f80 + (((V_1df740 *)this)->vA() != 0 ? ((V_1df740 *)this)->f88 + ((V_1df740 *)this)->vB() : 0);
}

}
}

/* The igTransformSequence1_5 virtuals the key evaluators call (vfunc_N sits at vtable offset 4N). */
class TransformSequence1_5Slots {
public:
    virtual void slot2(); virtual void slot3(); virtual void slot4(); virtual void slot5(); virtual void slot6();
    virtual void slot7(); virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15(); virtual void slot16();
    virtual void slot17(); virtual void slot18(); virtual void slot19(); virtual void slot20(); virtual void slot21();
    virtual void slot22(); virtual void slot23(); virtual void slot24(); virtual void slot25(); virtual void slot26();
    virtual void slot27(); virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
    virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35(); virtual void slot36();
    virtual void slot37(); virtual void slot38();
    virtual int getKeyCount();                      /* vfunc_39 */
    virtual void slot40(); virtual void slot41();
    virtual float *getTranslationKey(int index);    /* vfunc_42 */
    virtual void slot43(); virtual void slot44();
    virtual float *getQuaternionKey(int index);     /* vfunc_45 */
};
static inline void copyTranslation(float *dst, const float *src) { dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; }
static inline void copyQuaternion(float *dst, const float *src) { dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; dst[3] = src[3]; }
extern "C" void igTransformSequence1_5_FindKeys(igTransformSequence1_5 *self, long long time, int *key0, int *key1, float *t, int *lastKey);
extern "C" void igTransformSequence1_5_InterpolateTranslation(igTransformSequence1_5 *self, float *out, int from, int to, float t);
extern "C" void igTransformSequence1_5_InterpolateRotation(igTransformSequence1_5 *self, float *out, int from, int to, float t);
extern "C" void igTransformSequence1_5_FindUniformKeys(SequenceKeyTimes *arg0, long long arg1, int *arg2, int *arg3, float *arg4);

namespace Gap {
namespace Sg {

/* Evaluates the translation and rotation tracks at {time}: wraps the time by the play mode, finds the
 * bracketing keys and interpolates between them into {translation} and {quat}. {lastKey} caches the
 * key search position. */
bool igTransformSequence1_5::evaluateRotationAndTranslation(float *quat, float *translation, long long time, int *lastKey, int flags) {
    long long first;
    long long end;
    long long last;
    ::igLongList *times;
    long long duration;
    long long rem;
    float t;
    int key1;
    int key0;
    float span;

    long long now = time - _keyframeTimeOffset;
    if (!_uniformTimeEnabled) {
        times = (::igLongList *)_timeListLong.p;
        first = ((long long *)times->_data)[0];
        last = keyTime(times, times->_count - 1);
        duration = _animationDuration;
        end = first + duration;
    } else {
        times = (::igLongList *)_timeListLong.p;
        first = 0;
        last = ((long long *)times->_data)[0] * (long long)(((igQuaternionfList *)_quatList)->_count - 1);
        end = _animationDuration;
        duration = end;
    }
    if (duration == 0) {
        copyTranslation(translation, ((TransformSequence1_5Slots *)this)->getTranslationKey(0));
        return 1;
    }
    if (end < now) {
        switch (_playMode) {
        case 1: {
            int lastIndex = times->_count - 1;
            copyTranslation(translation, ((TransformSequence1_5Slots *)this)->getTranslationKey(lastIndex));
            copyQuaternion(quat, ((TransformSequence1_5Slots *)this)->getQuaternionKey(lastIndex));
        }
            return 1;
        case 3:
        case 0:
            getCycleTime(now - first, duration, &rem);
            now = first + rem;
            if (*lastKey != 1 && now < keyTime((::igLongList *)_timeListLong.p, *lastKey - 1)) {
                *lastKey = 1;
            }
            break;
        case 2: {
            unsigned long long cycle = (unsigned long long)(unsigned int)getCycleTime(now - first, duration, &rem);
            if ((int)cycle & 1) {
                now = end - rem;
            } else {
                now = first + rem;
            }
        } break;
        default:
            copyTranslation(translation, ((TransformSequence1_5Slots *)this)->getTranslationKey(0));
            copyQuaternion(quat, ((TransformSequence1_5Slots *)this)->getQuaternionKey(0));
            return 1;
        }
    } else if (now < first) {
        copyTranslation(translation, ((TransformSequence1_5Slots *)this)->getTranslationKey(0));
        copyQuaternion(quat, ((TransformSequence1_5Slots *)this)->getQuaternionKey(0));
        return 1;
    }
    if (last < now) {
        if (_playMode == 3) {
            float elapsed;
            key0 = ((::igLongList *)_timeListLong.p)->_count - 1;
            key1 = 0;
            if (!_uniformTimeEnabled) {
                elapsed = (float)(unsigned int)(int)((now - last) >> 18);
                span = (float)(unsigned int)(int)((end - last) >> 18);
            } else {
                span = (float)(unsigned int)(int)(((long long *)((::igLongList *)_timeListLong.p)->_data)[0] >> 18);
                elapsed = fmodf((float)(unsigned int)(int)(now >> 18), span);
            }
            if (span < 9.99999997e-07f) {
                t = 0.0f;
            } else {
                t = elapsed / span;
            }
        } else {
            int lastIndex = ((TransformSequence1_5Slots *)this)->getKeyCount() - 1;
            copyTranslation(translation, ((TransformSequence1_5Slots *)this)->getTranslationKey(lastIndex));
            copyQuaternion(quat, ((TransformSequence1_5Slots *)this)->getQuaternionKey(lastIndex));
            return 1;
        }
    } else if (!_uniformTimeEnabled) {
        igTransformSequence1_5_FindKeys((::igTransformSequence1_5 *)this, now, &key0, &key1, &t, lastKey);
    } else {
        igTransformSequence1_5_FindUniformKeys((SequenceKeyTimes *)this, now, &key0, &key1, &t);
    }
    igTransformSequence1_5_InterpolateTranslation((::igTransformSequence1_5 *)this, translation, key0, key1, t);
    igTransformSequence1_5_InterpolateRotation((::igTransformSequence1_5 *)this, quat, key0, key1, t);
    return 1;
}


/* Evaluates the rotation track at {time}: wraps the time by the play mode, finds the bracketing keys
 * and interpolates between them into {quat}. {lastKey} caches the key search position. */
bool igTransformSequence1_5::evaluateRotation(float *quat, long long time, int *lastKey, int flags) {
    long long first;
    long long end;
    long long last;
    ::igLongList *times;
    long long duration;
    long long rem;
    float t;
    int key1;
    int key0;
    float span;

    long long now = time - _keyframeTimeOffset;
    if (!_uniformTimeEnabled) {
        times = (::igLongList *)_timeListLong.p;
        first = ((long long *)times->_data)[0];
        last = keyTime(times, times->_count - 1);
        duration = _animationDuration;
        end = first + duration;
    } else {
        times = (::igLongList *)_timeListLong.p;
        first = 0;
        last = ((long long *)times->_data)[0] * (long long)(((igQuaternionfList *)_quatList)->_count - 1);
        end = _animationDuration;
        duration = end;
    }
    if (duration == 0) {
        copyQuaternion(quat, ((TransformSequence1_5Slots *)this)->getQuaternionKey(0));
        return 1;
    }
    if (end < now) {
        switch (_playMode) {
        case 1:
            copyQuaternion(quat, ((TransformSequence1_5Slots *)this)->getQuaternionKey(times->_count - 1));
            return 1;
        case 3:
        case 0:
            getCycleTime(now - first, duration, &rem);
            now = first + rem;
            if (*lastKey != 1 && now < keyTime((::igLongList *)_timeListLong.p, *lastKey - 1)) {
                *lastKey = 1;
            }
            break;
        case 2: {
            unsigned long long cycle = (unsigned long long)(unsigned int)getCycleTime(now - first, duration, &rem);
            if ((int)cycle & 1) {
                now = end - rem;
            } else {
                now = first + rem;
            }
        } break;
        default:
            copyQuaternion(quat, ((TransformSequence1_5Slots *)this)->getQuaternionKey(0));
            return 1;
        }
    } else if (now < first) {
        copyQuaternion(quat, ((TransformSequence1_5Slots *)this)->getQuaternionKey(0));
        return 1;
    }
    if (last < now) {
        if (_playMode == 3) {
            float elapsed;
            key0 = ((::igLongList *)_timeListLong.p)->_count - 1;
            key1 = 0;
            if (!_uniformTimeEnabled) {
                elapsed = (float)(unsigned int)(int)((now - last) >> 18);
                span = (float)(unsigned int)(int)((end - last) >> 18);
            } else {
                span = (float)(unsigned int)(int)(((long long *)((::igLongList *)_timeListLong.p)->_data)[0] >> 18);
                elapsed = fmodf((float)(unsigned int)(int)(now >> 18), span);
            }
            if (span < 9.99999997e-07f) {
                t = 0.0f;
            } else {
                t = elapsed / span;
            }
        } else {
            copyQuaternion(quat, ((TransformSequence1_5Slots *)this)->getQuaternionKey(((TransformSequence1_5Slots *)this)->getKeyCount() - 1));
            return 1;
        }
    } else if (!_uniformTimeEnabled) {
        igTransformSequence1_5_FindKeys((::igTransformSequence1_5 *)this, now, &key0, &key1, &t, lastKey);
    } else {
        igTransformSequence1_5_FindUniformKeys((SequenceKeyTimes *)this, now, &key0, &key1, &t);
    }
    igTransformSequence1_5_InterpolateRotation((::igTransformSequence1_5 *)this, quat, key0, key1, t);
    return 1;
}


bool igTransformSequence1_5::isTransformable() const {
    if (_centerOfRotation != g_vec3Zero) {
        return false;
    }
    if (_interpolationDataTranslation != 0 || _interpolationDataRotation != 0 || _interpolationDataScale != 0) {
        return false;
    }
    return true;
}
}
}
