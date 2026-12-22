namespace Gap {
namespace Gfx {

void igPsx2VisualContext::setStackSize(IG_GFX_MATRIX_STACK which, int depth) {
    switch (which) {
    case 0:
        if (depth >= _projMat->_count) ((Gap::Core::igDataList *)_projMat.p)->setCapacity(depth, 64);
        break;
    case 1:
        if (depth >= _mvMat->_count) ((Gap::Core::igDataList *)_mvMat.p)->setCapacity(depth, 64);
        break;
    case 2:
        if (depth >= _texMat->_count) ((Gap::Core::igDataList *)_texMat.p)->setCapacity(depth, 64);
        break;
    case 10:
        if (depth >= _blendMat0->_count) ((Gap::Core::igDataList *)_blendMat0.p)->setCapacity(depth, 64);
        if (depth >= _invTransBlendMat0->_count) ((Gap::Core::igDataList *)_invTransBlendMat0.p)->setCapacity(depth, 64);
        break;
    case 11:
        if (depth >= _blendMat1->_count) ((Gap::Core::igDataList *)_blendMat1.p)->setCapacity(depth, 64);
        if (depth >= _invTransBlendMat1->_count) ((Gap::Core::igDataList *)_invTransBlendMat1.p)->setCapacity(depth, 64);
        break;
    case 12:
        if (depth >= _blendMat2->_count) ((Gap::Core::igDataList *)_blendMat2.p)->setCapacity(depth, 64);
        if (depth >= _invTransBlendMat2->_count) ((Gap::Core::igDataList *)_invTransBlendMat2.p)->setCapacity(depth, 64);
        break;
    case 13:
        if (depth >= _blendMat3->_count) ((Gap::Core::igDataList *)_blendMat3.p)->setCapacity(depth, 64);
        if (depth >= _invTransBlendMat3->_count) ((Gap::Core::igDataList *)_invTransBlendMat3.p)->setCapacity(depth, 64);
        break;
    }
}

int igPsx2VisualContext::getStackSize(IG_GFX_MATRIX_STACK which) const {
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION: return _projMat->_capacity;
    case IG_GFX_MATRIX_STACK_MODELVIEW: return _mvMat->_capacity;
    case IG_GFX_MATRIX_STACK_TEXTURE_0: return _texMat->_capacity;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0: return _blendMat0->_capacity;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1: return _blendMat1->_capacity;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2: return _blendMat2->_capacity;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3: return _blendMat3->_capacity;
    default: return 0;
    }
}
}
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::pushMatrix(IG_GFX_MATRIX_STACK which) {
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:
        _projMat->push();
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        _mvMat->push();
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        _texMat->push();
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0:
        _blendMat0->push();
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1:
        _blendMat1->push();
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2:
        _blendMat2->push();
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3:
        _blendMat3->push();
        break;
    }
}

void igPsx2VisualContext::popMatrix(IG_GFX_MATRIX_STACK which) {
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:
        _projMat->drop();
        p2SetMatrix(3, _projMat->getTop().m);
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        _mvMat->drop();
        p2SetMatrix(0, _mvMat->getTop().m);
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        _texMat->pop();
        p2SetMatrix(4, _texMat->getTop().m);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0:
        _blendMat0->pop();
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1:
        _blendMat1->pop();
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2:
        _blendMat2->pop();
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3:
        _blendMat3->pop();
        break;
    }
}
}
}

/* Replaces the matrix on top of a stack; an empty one gains it. */
static inline void setTopMatrix(Gap::Utils::igMatrixStack *stack, const igMatrix44f &matrix) {
    if (stack->_count == 0) stack->push(matrix);
    else stack->getTop() = matrix;
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::setMatrix(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) {
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:
        setTopMatrix(_projMat, mat);
                p2SetMatrix(3, _projMat->getTop().m);
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        setTopMatrix(_mvMat, mat);
                p2SetMatrix(0, _mvMat->getTop().m);
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        setTopMatrix(_texMat, mat);
                p2SetMatrix(4, _texMat->getTop().m);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0: {
        igMatrix44f inverse;
        setTopMatrix(_blendMat0, mat);
        inverse.invert(mat);
        inverse.transpose();
        setTopMatrix(_invTransBlendMat0, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1: {
        igMatrix44f inverse;
        setTopMatrix(_blendMat1, mat);
        inverse.invert(mat);
        inverse.transpose();
        setTopMatrix(_invTransBlendMat1, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2: {
        igMatrix44f inverse;
        setTopMatrix(_blendMat2, mat);
        inverse.invert(mat);
        inverse.transpose();
        setTopMatrix(_invTransBlendMat2, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3: {
        igMatrix44f inverse;
        setTopMatrix(_blendMat3, mat);
        inverse.invert(mat);
        inverse.transpose();
        setTopMatrix(_invTransBlendMat3, inverse);
        break;
    }
    }
}

void igPsx2VisualContext::pushPreMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) {
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:
        _projMat->pushPreMultiply(mat);
                p2SetMatrix(3, _projMat->getTop().m);
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        _mvMat->pushPreMultiply(mat);
                p2SetMatrix(0, _mvMat->getTop().m);
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        _texMat->pushPreMultiply(mat);
                p2SetMatrix(4, _texMat->getTop().m);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0: {
        igMatrix44f inverse;
        _blendMat0->pushPreMultiply(mat);
        inverse.invert(mat);
        inverse.transpose();
        setTopMatrix(_invTransBlendMat0, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1: {
        igMatrix44f inverse;
        _blendMat1->pushPreMultiply(mat);
        inverse.invert(mat);
        inverse.transpose();
        setTopMatrix(_invTransBlendMat1, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2: {
        igMatrix44f inverse;
        _blendMat2->pushPreMultiply(mat);
        inverse.invert(mat);
        inverse.transpose();
        setTopMatrix(_invTransBlendMat2, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3: {
        igMatrix44f inverse;
        _blendMat3->pushPreMultiply(mat);
        inverse.invert(mat);
        inverse.transpose();
        setTopMatrix(_invTransBlendMat3, inverse);
        break;
    }
    }
}

void igPsx2VisualContext::pushPostMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) {
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:
        _projMat->pushPostMultiply(mat);
                p2SetMatrix(3, _projMat->getTop().m);
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        _mvMat->pushPostMultiply(mat);
                p2SetMatrix(0, _mvMat->getTop().m);
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        _texMat->pushPostMultiply(mat);
                p2SetMatrix(4, _texMat->getTop().m);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0: {
        igMatrix44f inverse;
        _blendMat0->pushPostMultiply(mat);
        inverse.invert(mat);
        inverse.transpose();
        setTopMatrix(_invTransBlendMat0, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1: {
        igMatrix44f inverse;
        _blendMat1->pushPostMultiply(mat);
        inverse.invert(mat);
        inverse.transpose();
        setTopMatrix(_invTransBlendMat1, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2: {
        igMatrix44f inverse;
        _blendMat2->pushPostMultiply(mat);
        inverse.invert(mat);
        inverse.transpose();
        setTopMatrix(_invTransBlendMat2, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3: {
        igMatrix44f inverse;
        _blendMat3->pushPostMultiply(mat);
        inverse.invert(mat);
        inverse.transpose();
        setTopMatrix(_invTransBlendMat3, inverse);
        break;
    }
    }
}
}
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::preMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) {
    switch (which) {
    case 0:
        _projMat->preMultiply(mat);
        setMatrix(which, _projMat->getTop());
        break;
    case 1:
        _mvMat->preMultiply(mat);
        setMatrix(which, _mvMat->getTop());
        break;
    case 2:
        _texMat->preMultiply(mat);
        setMatrix(which, _texMat->getTop());
        break;
    case 10:
        _blendMat0->preMultiply(mat);
        setMatrix(which, _blendMat0->getTop());
        break;
    case 11:
        _blendMat1->preMultiply(mat);
        setMatrix(which, _blendMat1->getTop());
        break;
    case 12:
        _blendMat2->preMultiply(mat);
        setMatrix(which, _blendMat2->getTop());
        break;
    case 13:
        _blendMat3->preMultiply(mat);
        setMatrix(which, _blendMat3->getTop());
        break;
    }
}

void igPsx2VisualContext::postMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) {
    switch (which) {
    case 0:
        _projMat->postMultiply(mat);
        setMatrix(which, _projMat->getTop());
        break;
    case 1:
        _mvMat->postMultiply(mat);
        setMatrix(which, _mvMat->getTop());
        break;
    case 2:
        _texMat->postMultiply(mat);
        setMatrix(which, _texMat->getTop());
        break;
    case 10:
        _blendMat0->postMultiply(mat);
        setMatrix(which, _blendMat0->getTop());
        break;
    case 11:
        _blendMat1->postMultiply(mat);
        setMatrix(which, _blendMat1->getTop());
        break;
    case 12:
        _blendMat2->postMultiply(mat);
        setMatrix(which, _blendMat2->getTop());
        break;
    case 13:
        _blendMat3->postMultiply(mat);
        setMatrix(which, _blendMat3->getTop());
        break;
    }
}

void igPsx2VisualContext::getMatrix(IG_GFX_MATRIX_STACK which, igMatrix44f &mat) const {
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:  mat = _projMat->getTop(); break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:  mat = _mvMat->getTop(); break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:  mat = _texMat->getTop(); break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0: mat = _blendMat0->getTop(); break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1: mat = _blendMat1->getTop(); break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2: mat = _blendMat2->getTop(); break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3: mat = _blendMat3->getTop(); break;
    }
}

void igPsx2VisualContext::setMatrixPsx2(int stack, const float *matrix) {
    switch (stack) {
    case 14:
        setTopMatrix(_texgenMat, *(const igMatrix44f *)matrix);
        p2SetMatrix(5, _texgenMat->getTop().m);
        break;
    default:
        setMatrix((IG_GFX_MATRIX_STACK)stack, *(const igMatrix44f *)matrix);
        break;
    }
}

void igPsx2VisualContext::getMatrixPsx2(int stack, float *matrix) {
    switch (stack) {
    case 14:
        *(igMatrix44f *)matrix = _texgenMat->getTop();
        break;
    default:
        getMatrix((IG_GFX_MATRIX_STACK)stack, *(igMatrix44f *)matrix);
        break;
    }
}

void igPsx2VisualContext::setTextureMatrixState(int stage, bool enable) {
    if (_textureMatrixState == enable) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_MATRIX_STATE) += 1;
    }
    _textureMatrixState = enable;
    if (enable) {
        p2EnableCapability(P2_CAP_TEXTURE_MATRIX);
        return;
    }
    p2DisableCapability(P2_CAP_TEXTURE_MATRIX);
}
}
}
