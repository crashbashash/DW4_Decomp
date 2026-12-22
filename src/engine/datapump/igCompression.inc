void igCompressVec3fListRange(igVec3fList *list, unsigned short *quantized, float minimum, float range) {
    int count = list->getCount();
    float scale = 65535 / range;
    for (int i = 0; i < count; i++) {
        const igVec3f *vector = &list->get(i);
        float x = vector->vec[0];
        float y = vector->vec[1];
        float z = vector->vec[2];
        *quantized++ = (unsigned int)(scale * (x - minimum));
        *quantized++ = (unsigned int)(scale * (y - minimum));
        *quantized++ = (unsigned int)(scale * (z - minimum));
    }
}

static inline void extend(float value, float *minimum, float *maximum) {
    if (value < *minimum) {
        *minimum = value;
    } else if (!(value <= *maximum)) {
        *maximum = value;
    }
}

void igCompressVec3fList(igVec3fList *list, unsigned short *quantized, float *minimum, float *range) {
    int i;
    float maximum;
    float y;
    float z;

    int count = list->getCount();
    maximum = *minimum = list->get(0).vec[0];
    for (i = 0; i < count; i++) {
        const igVec3f *vector = &list->get(i);
        float x = vector->vec[0];
        y = vector->vec[1];
        z = vector->vec[2];
        extend(x, minimum, &maximum);
        extend(y, minimum, &maximum);
        extend(z, minimum, &maximum);
    }
    *range = maximum - *minimum;
    igCompressVec3fListRange(list, quantized, *minimum, *range);
}

void igCompressVec4fListRange(igQuaternionfList *list, short *quantized, float minimum, float range) {
    int count = list->getCount();
    float scale = 65535 / range;
    for (int i = 0; i < count; i++) {
        const igVec4f *quaternion = &list->get(i);
        float x = quaternion->vec[0];
        float y = quaternion->vec[1];
        float z = quaternion->vec[2];
        float w = quaternion->vec[3];
        *quantized++ = (unsigned int)(scale * (x - minimum));
        *quantized++ = (unsigned int)(scale * (y - minimum));
        *quantized++ = (unsigned int)(scale * (z - minimum));
        *quantized++ = (unsigned int)(scale * (w - minimum));
    }
}

void igCompressVec4fList(igQuaternionfList *list, short *quantized, float *minimum, float *range) {
    int i;
    float maximum;
    float y;
    float z;
    float w;

    int count = list->getCount();
    maximum = *minimum = list->get(0).vec[0];
    for (i = 0; i < count; i++) {
        const igVec4f *quaternion = &list->get(i);
        float x = quaternion->vec[0];
        y = quaternion->vec[1];
        z = quaternion->vec[2];
        w = quaternion->vec[3];
        extend(x, minimum, &maximum);
        extend(y, minimum, &maximum);
        extend(z, minimum, &maximum);
        extend(w, minimum, &maximum);
    }
    *range = maximum - *minimum;
    igCompressVec4fListRange(list, quantized, *minimum, *range);
}
