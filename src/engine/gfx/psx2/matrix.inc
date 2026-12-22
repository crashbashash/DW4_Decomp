igMatrix44f g_gfxIdentityMatrix;

static inline void reserveMatrices(igMatrixStack *stack, int depth) {
    if (depth >= stack->_count) {
        stack->setCapacity(depth, sizeof(igMatrix44f));
    }
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::setStackSize(IG_GFX_MATRIX_STACK which, int depth) {
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:
        reserveMatrices(_projMat, depth);
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        reserveMatrices(_mvMat, depth);
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        reserveMatrices(_texMat, depth);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0:
        reserveMatrices(_blendMat0, depth);
        reserveMatrices(_invTransBlendMat0, depth);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1:
        reserveMatrices(_blendMat1, depth);
        reserveMatrices(_invTransBlendMat1, depth);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2:
        reserveMatrices(_blendMat2, depth);
        reserveMatrices(_invTransBlendMat2, depth);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3:
        reserveMatrices(_blendMat3, depth);
        reserveMatrices(_invTransBlendMat3, depth);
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
        p2SetMatrix(P2_MATRIX_PROJECTION, _projMat->getTop().mat[0]);
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        _mvMat->drop();
        p2SetMatrix(P2_MATRIX_MODEL_VIEW, _mvMat->getTop().mat[0]);
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        _texMat->pop();
        p2SetMatrix(P2_MATRIX_TEXTURE, _texMat->getTop().mat[0]);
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
static inline void setTopMatrix(igMatrixStack *stack, const igMatrix44f &matrix) {
    if (stack->_count == 0) stack->push(matrix);
    else stack->getTop() = matrix;
}

/* The normals of a blended vertex turn by the inverse transpose of the blend matrix. */
static inline void invertTranspose(igMatrix44f &inverse, const igMatrix44f &matrix) {
    inverse.invert(matrix);
    inverse.transpose();
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::setMatrix(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) {
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:
        setTopMatrix(_projMat, mat);
        p2SetMatrix(P2_MATRIX_PROJECTION, _projMat->getTop().mat[0]);
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        setTopMatrix(_mvMat, mat);
        p2SetMatrix(P2_MATRIX_MODEL_VIEW, _mvMat->getTop().mat[0]);
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        setTopMatrix(_texMat, mat);
        p2SetMatrix(P2_MATRIX_TEXTURE, _texMat->getTop().mat[0]);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0: {
        igMatrix44f inverse;
        setTopMatrix(_blendMat0, mat);
        invertTranspose(inverse, mat);
        setTopMatrix(_invTransBlendMat0, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1: {
        igMatrix44f inverse;
        setTopMatrix(_blendMat1, mat);
        invertTranspose(inverse, mat);
        setTopMatrix(_invTransBlendMat1, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2: {
        igMatrix44f inverse;
        setTopMatrix(_blendMat2, mat);
        invertTranspose(inverse, mat);
        setTopMatrix(_invTransBlendMat2, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3: {
        igMatrix44f inverse;
        setTopMatrix(_blendMat3, mat);
        invertTranspose(inverse, mat);
        setTopMatrix(_invTransBlendMat3, inverse);
        break;
    }
    }
}

void igPsx2VisualContext::pushPreMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) {
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:
        _projMat->pushPreMultiply(mat);
        p2SetMatrix(P2_MATRIX_PROJECTION, _projMat->getTop().mat[0]);
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        _mvMat->pushPreMultiply(mat);
        p2SetMatrix(P2_MATRIX_MODEL_VIEW, _mvMat->getTop().mat[0]);
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        _texMat->pushPreMultiply(mat);
        p2SetMatrix(P2_MATRIX_TEXTURE, _texMat->getTop().mat[0]);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0: {
        igMatrix44f inverse;
        _blendMat0->pushPreMultiply(mat);
        invertTranspose(inverse, mat);
        setTopMatrix(_invTransBlendMat0, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1: {
        igMatrix44f inverse;
        _blendMat1->pushPreMultiply(mat);
        invertTranspose(inverse, mat);
        setTopMatrix(_invTransBlendMat1, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2: {
        igMatrix44f inverse;
        _blendMat2->pushPreMultiply(mat);
        invertTranspose(inverse, mat);
        setTopMatrix(_invTransBlendMat2, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3: {
        igMatrix44f inverse;
        _blendMat3->pushPreMultiply(mat);
        invertTranspose(inverse, mat);
        setTopMatrix(_invTransBlendMat3, inverse);
        break;
    }
    }
}

void igPsx2VisualContext::pushPostMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) {
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:
        _projMat->pushPostMultiply(mat);
        p2SetMatrix(P2_MATRIX_PROJECTION, _projMat->getTop().mat[0]);
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        _mvMat->pushPostMultiply(mat);
        p2SetMatrix(P2_MATRIX_MODEL_VIEW, _mvMat->getTop().mat[0]);
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        _texMat->pushPostMultiply(mat);
        p2SetMatrix(P2_MATRIX_TEXTURE, _texMat->getTop().mat[0]);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0: {
        igMatrix44f inverse;
        _blendMat0->pushPostMultiply(mat);
        invertTranspose(inverse, mat);
        setTopMatrix(_invTransBlendMat0, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1: {
        igMatrix44f inverse;
        _blendMat1->pushPostMultiply(mat);
        invertTranspose(inverse, mat);
        setTopMatrix(_invTransBlendMat1, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2: {
        igMatrix44f inverse;
        _blendMat2->pushPostMultiply(mat);
        invertTranspose(inverse, mat);
        setTopMatrix(_invTransBlendMat2, inverse);
        break;
    }
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3: {
        igMatrix44f inverse;
        _blendMat3->pushPostMultiply(mat);
        invertTranspose(inverse, mat);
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
    case IG_GFX_MATRIX_STACK_PROJECTION:
        _projMat->preMultiply(mat);
        setMatrix(which, _projMat->getTop());
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        _mvMat->preMultiply(mat);
        setMatrix(which, _mvMat->getTop());
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        _texMat->preMultiply(mat);
        setMatrix(which, _texMat->getTop());
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0:
        _blendMat0->preMultiply(mat);
        setMatrix(which, _blendMat0->getTop());
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1:
        _blendMat1->preMultiply(mat);
        setMatrix(which, _blendMat1->getTop());
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2:
        _blendMat2->preMultiply(mat);
        setMatrix(which, _blendMat2->getTop());
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3:
        _blendMat3->preMultiply(mat);
        setMatrix(which, _blendMat3->getTop());
        break;
    }
}

void igPsx2VisualContext::postMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) {
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:
        _projMat->postMultiply(mat);
        setMatrix(which, _projMat->getTop());
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        _mvMat->postMultiply(mat);
        setMatrix(which, _mvMat->getTop());
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        _texMat->postMultiply(mat);
        setMatrix(which, _texMat->getTop());
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0:
        _blendMat0->postMultiply(mat);
        setMatrix(which, _blendMat0->getTop());
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1:
        _blendMat1->postMultiply(mat);
        setMatrix(which, _blendMat1->getTop());
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2:
        _blendMat2->postMultiply(mat);
        setMatrix(which, _blendMat2->getTop());
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3:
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
    case MATRIX_STACK_TEXGEN:
        setTopMatrix(_texgenMat, *(const igMatrix44f *)matrix);
        p2SetMatrix(P2_MATRIX_TEXGEN, _texgenMat->getTop().mat[0]);
        break;
    default:
        setMatrix((IG_GFX_MATRIX_STACK)stack, *(const igMatrix44f *)matrix);
        break;
    }
}

void igPsx2VisualContext::getMatrixPsx2(int stack, float *matrix) {
    switch (stack) {
    case MATRIX_STACK_TEXGEN:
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
