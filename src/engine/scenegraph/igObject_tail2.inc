bool FUN_001d08d0(Self *arg0, int arg1) {
    bool r = false;
    int n;
    int i;
    int j;
    if (arg0->f48 == 0) {
        n = arg0->f44->f20;
        setFloats(arg0->f48, igSmartPointer<igFloatList>((igFloatList *)igFloatList_Create((int)((Gap::Core::igObject *)arg0)->getMemoryPool())));
        setFloats(arg0->f52, igSmartPointer<igFloatList>((igFloatList *)igFloatList_Create((int)((Gap::Core::igObject *)arg0)->getMemoryPool())));
        setBytes(arg0->f56, igSmartPointer<igUnsignedCharList>((igUnsignedCharList *)igUnsignedCharList_Create((int)((Gap::Core::igObject *)arg0)->getMemoryPool())));
        { igFloatList *l = arg0->f48; if (n >= 0) { if (n <= l->_capacity) l->_count = n; else ((Gap::Core::igDataList *)l)->resizeAndSetCount(n, 4); } }
        { igFloatList *l = arg0->f52; if (n >= 0) { if (n <= l->_capacity) l->_count = n; else ((Gap::Core::igDataList *)l)->resizeAndSetCount(n, 4); } }
        { igUnsignedCharList *l = arg0->f56; if (n >= 0) { if (n <= l->_capacity) l->_count = n; else ((Gap::Core::igDataList *)l)->resizeAndSetCount(n, 1); } }
        for (i = 0; i < n; i++) {
            igFloatList *a = arg0->f48;
            int c = a->_count;
            if (c != 0 && i >= 0 && i < c) ((float *)a->_data)[i] = DAT_0048da38[0];
            igFloatList *b = arg0->f52;
            c = b->_count;
            if (c != 0 && i >= 0 && i < c) ((float *)b->_data)[i] = DAT_0048da40[0];
            igUnsignedCharList *d = arg0->f56;
            c = d->_count;
            if (c != 0 && i >= 0 && i < c) ((unsigned char *)d->_data)[i] = GPR_00554988;
        }
    }
    for (j = 0; j < arg1; j++) {
        if (((float *)arg0->f52->_data)[j] != ((float *)arg0->f48->_data)[j]) { r = true; break; }
    }
    return r;
}

void FUN_001d1550(void *arg0, long long arg1) {
    int temp_a0;

    temp_a0 = *(int *)((char *)arg0 + 68);
    if (temp_a0 != 0) {
        FUN_001d1a80(temp_a0, (int)(arg0), arg1);
    }
    if (*(int *)((char *)arg0 + 64) != 0) {
        FUN_001d0c90(arg0);
    }
}

void FUN_001d15a0(KeyReducer *self) {
    unsigned int n;
    KeyChannelList *channels;
    unsigned int kept;
    int c;
    KeyChannel *channel;
    unsigned int k;
    int index;
    unsigned int i;
    int at;
    KeyIndexList *list;
    self->kept->count = 0;
    n = self->values->count;
    for (i = 0; i < n; i++) {
        KeyFloatBits u;
        u.f = self->values->data[i];
        u.b.sign = 0;
        if (u.f > 4.99999999e-07f) {
            list = self->kept;
            at = list->count;
            if (list->capacity > at) {
                list->count = list->getCount() + 1;
            } else {
                ((Gap::Core::igDataList *)list)->resizeAndSetCount(at + 1, 4);
            }
            list->data[at] = i;
        }
    }
    channels = self->owner->channels;
    kept = self->kept->count;
    for (c = 0; c < channels->count; c++) {
        channel = channels->data[c];
        channel->setKeyCount(kept);
        for (k = 0; k < kept; k++) {
            index = self->kept->data[k];
            channel->setKeyValue(k, self->values->data[index]);
            channel->setKeyIndex(k, index);
        }
    }
}

void FUN_001d1760(void *arg0, long long arg1) {
    int temp_a0;

    temp_a0 = *(int *)((char *)arg0 + 52);
    if (temp_a0 != 0) {
        FUN_001d1a90((KeyAnim *)temp_a0, *(Gap::Core::igFloatList **)((char *)arg0 + 44), arg1);
    }
    FUN_001d15a0((KeyReducer *)arg0);
}

/* Writes the first (last == 0) or the last value of every track to the list. */
void FUN_001d17a0(KeyAnim *self, Gap::Core::igFloatList *out, int last) {
    int i;

    if (last == 0) {
        for (i = 0; i < self->_trackCount; i++) {
            Gap::Core::igFloatList *values = self->_tracks->get(i)->_values;
            if (values->getCount() > 0) {
                out->set(i, values->get(0));
            }
        }
    } else {
        for (i = 0; i < self->_trackCount; i++) {
            Gap::Core::igFloatList *values = self->_tracks->get(i)->_values;
            out->set(i, values->get(values->getCount() - 1));
        }
    }
}

/* Finds the keys on either side of a time and how far between them it falls; past the last key a looping
 * animation (play mode 3) runs towards the first one. */
void FUN_001d18a0(KeyAnim *self, int *key, int *nextKey, float *fraction, Gap::Core::igUnsignedIntList *keyTimes, int keyCount, unsigned int time) {
    unsigned int start;
    if (keyCount <= 0) {
        *key = 0;
        *nextKey = 0;
        *fraction = 0.0f;
        return;
    }
    *nextKey = 0;
    while (*nextKey < keyCount && time > keyTimes->get(*nextKey)) {
        *nextKey += 1;
    }
    if (*nextKey >= keyCount) {
        if (self->_playMode == 3) {
            *key = keyCount - 1;
            *nextKey = 0;
            start = keyTimes->get(*key);
            *fraction = (float)(time - start) / (float)(self->_duration - start);
            return;
        }
        *nextKey = keyCount - 1;
        *key = keyCount - 1;
        *fraction = 0.0f;
        return;
    }
    if (*nextKey == 0) {
        *key = *nextKey;
        *fraction = 0.0f;
        return;
    }
    *key = *nextKey - 1;
    start = keyTimes->get(*key);
    *fraction = (float)(time - start) / (float)(keyTimes->get(*nextKey) - start);
}

void FUN_001d1a80(int a0, int a1, long long time) {
    FUN_001d1a90((KeyAnim *)a0, *(Gap::Core::igFloatList **)((char *)a1 + 48), time);
}

/* Evaluates every track at a time and writes the values to the list. */
void FUN_001d1a90(KeyAnim *self, Gap::Core::igFloatList *out, long long time) {
    long long elapsed = time - self->_startTime;
    unsigned int t;
    int key;
    int nextKey;
    float fraction;
    int trackKey;
    int trackNextKey;
    float trackFraction;
    if (elapsed <= 0) {
        FUN_001d17a0(self, out, 0);
        return;
    }
    t = (int)(elapsed >> 18);
    if (self->_playMode == 1 && self->_duration < t) {
        FUN_001d17a0(self, out, 1);
        return;
    }
    if (self->_playMode == 4 && t >= self->_duration * 2) {
        FUN_001d17a0(self, out, 0);
        return;
    }
    if (self->_playMode == 2 || self->_playMode == 4) {
        unsigned int duration = self->_duration;
        unsigned int period = duration * 2;
        t = t % period;
        if (duration < t) {
            t = period - t;
        }
    } else {
        t = t % self->_duration;
    }
    FUN_001d18a0(self, &key, &nextKey, &fraction, self->_keyTimes, self->_keyCount, t);
    for (int i = 0; i < self->_trackCount; i++) {
        KeyAnimTrack *track = self->_tracks->get(i);
        if (track->_values->getCount() > 0) {
            float value;
            if (track->_keyCount > 0) {
                FUN_001d18a0(self, &trackKey, &trackNextKey, &trackFraction, track->_keyTimes, track->_keyCount, t);
            } else {
                trackKey = key;
                trackFraction = fraction;
                trackNextKey = nextKey;
            }
            if (self->_interpolation == 2) {
                value = keyBezier(track->_values->get(trackKey), track->_tangents->get(trackKey * 2), track->_tangents->get(trackKey * 2 + 1), track->_values->get(trackNextKey), trackFraction);
            } else if (self->_interpolation == 1) {
                value = keyLerp(track->_values->get(trackKey), track->_values->get(trackNextKey), trackFraction);
            } else {
                value = track->_values->get(trackKey);
            }
            out->set(i, value);
        }
    }
}

void FUN_001d1da0(MorphLevelState *self, float t) {
    MorphShortList *steps;
    MorphBaseIndices *base;
    unsigned int count;
    unsigned int first;
    unsigned short *indices;
    unsigned int i;
    unsigned short j;
    unsigned short *parents;
    unsigned int last;
    unsigned short *from;
    unsigned short *walk;
    unsigned int done;
    unsigned short *src;
    int w;
    unsigned int bits;
    unsigned int v;
    MorphWordList *c;
    int n;
    unsigned int bit;
    unsigned int *word;
    unsigned int diff;
    unsigned int end;
    MorphTarget *target;
    MorphTables *tables;
    target = self->targets->data[0];
    tables = self->tables;
    first = tables->firstFrame;
    last = tables->lastFrame;
    steps = tables->steps;
    self->frame = (unsigned int)((float)first + t * (float)(last - first));
    if (self->frame != first) {
        unsigned int previous = self->frame - 1;
        self->level = steps->data[previous];
        if (self->frame < last) {
            if (self->level == steps->data[self->frame]) {
                self->frame = self->frame + 1;
            }
        }
    } else {
        self->level = self->tables->leafCount - 1;
    }
    if (self->shownFrame != self->frame) {
        base = self->tables->base;
        indices = self->indices->lock(0, 0, -1);
        parents = self->tables->parents->data;
        if (self->shownLevel > self->level) {
            count = self->frame * 3;
            for (i = 0; i < count; i++, indices++) {
                if (*indices > self->level) {
                    do {
                        *indices = parents[*indices];
                    } while (*indices > self->level);
                }
            }
            self->shownLevel = self->level;
        } else if (self->level > self->shownLevel) {
            diff = self->level - self->shownLevel;
            walk = indices;
            from = &parents[self->shownLevel];
            for (j = 0; j <= diff; j++) {
                v = *from;
                c = self->changed;
                w = v >> 5;
                bit = 1 << (v & 0x1f);
                word = &c->data[w];
                n = c->count;
                bits = bit | *word;
                if (n != 0 && w >= 0 && w < n) {
                    *word = bits;
                }
                from++;
            }
            done = self->shownFrame * 3;
            src = base->data;
            for (i = 0; i < done; i++, walk++, src++) {
                unsigned int v = *walk;
                if ((1 << (v & 0x1f)) & self->changed->data[v >> 5]) {
                    int level;
                    unsigned short x;
                    x = *src;
                    level = self->level;
                    while (x > level) {
                        x = parents[x];
                    }
                    *walk = x;
                }
            }
            end = self->frame * 3;
            memcpy(walk, src, (end - done) * 2);
            for (; done < end; done++, walk++) {
                int level;
                unsigned short x;
                x = *walk;
                level = self->level;
                while (x > level) {
                    x = parents[x];
                }
                *walk = x;
            }
            ((Gap::Core::igBitMask *)self->changed)->clearAll();
            self->shownLevel = self->level;
        }
        self->indices->unlock(indices, 0, 0, -1);
        self->shownFrame = self->frame;
        target->setRange(3, self->frame, 0);
    }
}

int FUN_001d2230(int a0, S_1d2230 *src, S_1d2230 *dst, O_1d2230 *obj, int flag) {
    int r;
    dst->t = src->t;
    switch (src->t) {
    case 1:
        r = 2;
        if (flag == 0) { dst->t = 0; obj->v128(6); obj->v132(0); }
        break;
    case 2:
        r = 1;
        if (flag == 0) { dst->t = 0; obj->v128(1); obj->v132(1); }
        break;
    case 3:
        dst->t = 0; r = 9; obj->f20 = 1;
        break;
    case 4:
        dst->t = 0; r = 9; obj->f20 = 2;
        break;
    case 11:
        r = 9;
        if (flag == 0) { dst->t = 0; obj->v128(4); obj->v132(5); }
        break;
    default:
        dst->t = 0; r = 9; obj->v128(4); obj->v132(5);
        break;
    }
    return r;
}

namespace Gap {
namespace Sg {

int igNode::getParentCount() const
{
    if (_parentList != 0) {
        return _parentList->getCount();
    }
    return 0;
}

igNode *igNode::getParent(int i) const
{
    return _parentList->get(i);
}

static inline int count_of(const ::igTDataList< ::igObject *> *list) { return list->_count; }

bool igNode::addParent(igNode *parent)
{
    /* matching construct: igTNonRefCountedObjectList::append open-coded over the flat list — count is read first
     * and again for the increment (the kit's inline append takes the other register order) */
    int count;
    ::igTDataList< ::igObject *> *list = (::igTDataList< ::igObject *> *)_parentList.p;
    if (list != 0) {
        count = list->_count;
        if (count < list->_capacity) {
            list->_count = 1 + count_of(list);
        } else {
            ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, 4);
        }
        list->_data[count] = (::igObject *)parent;
    }
    return true;
}

bool igNode::removeParent(igNode *parent)
{
    if (_parentList != 0) {
        /* matching construct: the flat list's find, whose by-value key lives in a stack slot (the kit's inline
         * find takes it by reference and keeps it in a register) */
        ::igTDataList< ::igObject *> *list;
        int index = (list = (::igTDataList< ::igObject *> *)_parentList.p)->find((::igObject *)parent);
        igResult result;
        if (index >= 0) {
            List_RemoveWordAt((::igDataList *)list, index);
            result = g_resultSuccess;
        } else {
            result = g_resultFailure;
        }
        return result == g_resultSuccess;
    }
    return false;
}

void igNode::propagateFlagsUp(unsigned int flags)
{
    flags = flags & flagMask;
    if (flags != (flags & _flags)) {
        _flags = _flags | flags;
        for (int i = 0; i < getParentCount(); i++) {
            getParent(i)->propagateFlagsUp(_flags);
        }
    }
}
}
}

