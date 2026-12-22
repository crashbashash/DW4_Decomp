namespace Gap {
namespace Utils {

int igMatrixStack::pushPreMultiply(const igMatrix44f &matrix) {
    int index = _count;
    if (index == 0) {
        push(matrix);
    } else {
        index = push();
        getTop().multiply(matrix);
    }
    return index;
}

int igMatrixStack::pushPostMultiply(const igMatrix44f &matrix) {
    int index = _count;
    if (index == 0) {
        push(matrix);
    } else {
        index = push();
        igMatrix44f &top = getTop();
        top.multiply(top, matrix);
    }
    return index;
}

void igMatrixStack::preMultiply(const igMatrix44f &matrix) {
    getTop().multiply(matrix);
}

void igMatrixStack::postMultiply(const igMatrix44f &matrix) {
    igMatrix44f &top = getTop();
    top.multiply(top, matrix);
}
}
}
