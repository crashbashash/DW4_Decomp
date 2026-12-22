namespace Gap {
namespace Utils {

int igMatrixStack::pushPreMultiply(const igMatrix44f &matrix) {
    int index = _count;
    if (index == 0) {
        push(matrix);
    } else {
        index = push();
        igMatrix44f_PreMultiply(getTop().m, matrix.m);
    }
    return index;
}

int igMatrixStack::pushPostMultiply(const igMatrix44f &matrix) {
    int index = _count;
    if (index == 0) {
        push(matrix);
    } else {
        index = push();
        float *top = getTop().m;
        igMatrix44f_Multiply(top, top, matrix.m);
    }
    return index;
}

void igMatrixStack::preMultiply(const igMatrix44f &matrix) {
    igMatrix44f_PreMultiply(getTop().m, matrix.m);
}

void igMatrixStack::postMultiply(const igMatrix44f &matrix) {
    float *top = getTop().m;
    igMatrix44f_Multiply(top, top, matrix.m);
}
}
}
