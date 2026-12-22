void FUN_001d4180(void) {
    DAT_005628d8[0] = (int)Gap::Attrs::igTextureBindAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_005627e8[0] = (int)Gap::Attrs::igTextureStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_005627f0[0] = (int)Gap::Attrs::igTextureStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_005627f8[0] = (int)Gap::Attrs::igTextureStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562800[0] = (int)Gap::Attrs::igBlendFunctionAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562808[0] = (int)Gap::Attrs::igBlendFunctionAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562810[0] = (int)Gap::Attrs::igBlendStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562818[0] = (int)Gap::Attrs::igBlendStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562820[0] = (int)Gap::Attrs::igLightingStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562838[0] = (int)Gap::Attrs::igClearAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562840[0] = (int)Gap::Attrs::igClearAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562848[0] = (int)Gap::Attrs::igClearAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562850[0] = (int)Gap::Attrs::igDepthStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562858[0] = (int)Gap::Attrs::igTextureCoordSourceAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562860[0] = (int)Gap::Attrs::igTextureCoordSourceAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    g_shadowTextureFunctionAttr0[0] = (igTextureFunctionAttr *)Gap::Attrs::igTextureFunctionAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562870[0] = (int)Gap::Attrs::igTextureFunctionAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562878[0] = (int)Gap::Attrs::igTextureMatrixStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562880[0] = (int)Gap::Attrs::igTextureMatrixStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562828[0] = (int)Gap::Attrs::igAlphaFunctionAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_00562830[0] = (int)Gap::Attrs::igAlphaStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_005628d0[0] = (int)Gap::Attrs::igAlphaStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    DAT_005627e0[0] = (int)Gap::Attrs::igRenderDestinationAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
}

namespace Gap {
namespace Sg {

void igProjectiveShadowShader::userConstruct(int flag)
{
    igNode::userConstruct(flag);
    if (igMetaObject_CountInstances(getMeta(), 1) == 0)
        FUN_001d4180();
}
}
}

void igProjectiveShadowShader_ConfigureSharedAttrs(void) {
    ShadowColor black;
    ShadowColor white;
    ((ShadowSetupObj *)DAT_005628d8[0])->s23(0);
    {
        ShadowRef image;
        image.p = (ShadowSetupObj *)Gap::Attrs::igTextureAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        ((ShadowSetupObj *)DAT_005628d8[0])->s31((int)image.p);
        ShadowRef texture;
        texture.p = (ShadowSetupObj *)Gap::Gfx::igImage::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        ((Gap::Attrs::igTextureAttr *)image.p)->setImage((Gap::Gfx::igImage *)texture.p, 0);
        texture.p->s26(1);
        texture.p->s27(1);
        texture.p->s28(5);
        texture.p->s29();
        unsigned char *px = texture.p->pixels;
        px[0] = 255;
        px[1] = 255;
        px[2] = 255;
        image.p->s30(0);
        image.p->s31(0);
        image.p->s32(0);
        image.p->s33(0);
    }
    ((ShadowSetupObj *)DAT_005627e8[0])->s23(0);
    ((ShadowSetupObj *)DAT_005627e8[0])->s30(1);
    ((ShadowSetupObj *)DAT_005627f0[0])->s23(1);
    ((ShadowSetupObj *)DAT_005627f0[0])->s30(1);
    ((ShadowSetupObj *)DAT_005627f8[0])->s23(0);
    ((ShadowSetupObj *)DAT_005627f8[0])->s30(0);
    ((ShadowSetupObj *)DAT_00562820[0])->s30(0);
    ((ShadowSetupObj *)DAT_00562850[0])->s30(0);
    ((ShadowSetupObj *)DAT_00562800[0])->s30(0);
    ((ShadowSetupObj *)DAT_00562800[0])->s31(5);
    ((ShadowSetupObj *)DAT_00562808[0])->s30(1);
    ((ShadowSetupObj *)DAT_00562808[0])->s31(1);
    ((ShadowSetupObj *)DAT_00562810[0])->s30(1);
    ((ShadowSetupObj *)DAT_00562818[0])->s30(0);
    black.r = 0.0f; black.g = 0.0f; black.b = 0.0f; black.a = 0.0f;
    ((ShadowColorObj *)DAT_00562838[0])->enabled = 1;
    ((ShadowModeObj *)DAT_00562848[0])->mode = 1;
    white.r = 1.0f; white.g = 1.0f; white.b = 1.0f; white.a = 1.0f;
    ((ShadowColorObj *)DAT_00562838[0])->setColor(white);
    ((ShadowColorObj *)DAT_00562840[0])->setColor(black);
    ((ShadowColorObj *)DAT_00562840[0])->enabled = 1;
    ((ShadowSetupObj *)DAT_00562858[0])->s30(1);
    ((ShadowSetupObj *)DAT_00562858[0])->s23(0);
    ((ShadowSetupObj *)DAT_00562860[0])->s30(1);
    ((ShadowSetupObj *)DAT_00562860[0])->s23(1);
    ((ShadowModeObj *)((ShadowSetupObj *)g_shadowTextureFunctionAttr0[0]))->mode = 1;
    ((ShadowSetupObj *)g_shadowTextureFunctionAttr0[0])->s23(0);
    ((ShadowModeObj *)((ShadowSetupObj *)DAT_00562870[0]))->mode = 1;
    ((ShadowSetupObj *)DAT_00562870[0])->s23(1);
    ((ShadowSetupObj *)DAT_00562878[0])->s30(1);
    ((ShadowSetupObj *)DAT_00562878[0])->s23(0);
    ((ShadowSetupObj *)DAT_00562880[0])->s30(1);
    ((ShadowSetupObj *)DAT_00562880[0])->s23(1);
    ((ShadowFogObj *)DAT_00562828[0])->s30(4);
    ((ShadowFogObj *)DAT_00562828[0])->s31(0.01f);
    ((ShadowSetupObj *)DAT_00562830[0])->s30(1);
    ((ShadowSetupObj *)DAT_005628d0[0])->s30(0);
}

/* One ring of blur taps: how opaque its quads are, how many it has and how far out they lie. */
struct BlurRing {
    float alpha;
    int samples;
    float radius;
};

/* A quad corner's texture coordinate and the direction the tap offset moves it in. */
struct BlurTexCoord {
    int u;
    int v;
    int du;
    int dv;
};

/* Builds the shadow blur: one quad per tap, four rings of taps with their own alpha, each quad's texture coordinates
 * shifted by a jitter offset. Grows `border` to the largest offset in texels. */
int igProjectiveShadowShader_BuildBlurQuads(Gap::Attrs::igGeometryAttr **out, int width, int height, int *border) {
    BlurRing rings[4];
    int total;
    unsigned int r;
    rings[0].alpha = 0.4f;
    rings[0].samples = 8;
    rings[0].radius = 1.0f;
    rings[1].alpha = 0.6f;
    rings[1].samples = 6;
    rings[1].radius = 0.8f;
    rings[2].alpha = 0.8f;
    rings[2].samples = 4;
    rings[2].radius = 0.5f;
    rings[3].alpha = 1.0f;
    rings[3].samples = 1;
    rings[3].radius = 0.0f;
    BlurTexCoord texCoords[6] = { { 0, 0, 1, 1 }, { 1, 0, -1, 1 }, { 0, 1, 1, -1 }, { 1, 1, -1, -1 }, { 0, 1, 1, -1 }, { 1, 0, -1, 1 } };
    igVec3f positions[6];
    igVec4f color;
    igVec2f uv;
    positions[0].set(-1.0f, -1.0f, 0.0f);
    positions[1].set(1.0f, -1.0f, 0.0f);
    positions[2].set(-1.0f, 1.0f, 0.0f);
    positions[3].set(1.0f, 1.0f, 0.0f);
    positions[4].set(-1.0f, 1.0f, 0.0f);
    positions[5].set(1.0f, -1.0f, 0.0f);
    total = 0;
    for (unsigned int i = 0; i < 4; i++) {
        total += rings[i].samples;
    }
    igSmartPointer<Gap::Attrs::igGeometryAttr> quads((Gap::Attrs::igGeometryAttr *)igGeometryAttr_Create((int)Memory_GetCurrentAllocator()));
    igVertexFormat format;
    format.setHasPositions(true);
    format.setHasVertexColors(true);
    format.setTextureCoordCount(1);
    quads->configureVertexArray(format, total * 6, 0, 0);
    quads->configurePrimitive(IG_GFX_DRAW_TRIANGLES, total * 2, 0);
    for (r = 0; r < 4; r++) {
        int samples = rings[r].samples;
        int s;
        color.set(0.0f, 0.0f, 0.0f, rings[r].alpha);
        for (s = 0; s < samples; s++) {
            float invWidth = 1.0f / (float)width;
            float invHeight = 1.0f / (float)height;
            int base = (s + samples * r) * 6;
            float x = 8.0f * g_blurTapOffsets[s].vec[0] * rings[r].radius;
            float y = 8.0f * g_blurTapOffsets[s].vec[1] * rings[r].radius;
            int v;
            if (x > (float)*border) {
                *border = (int)ceil(x) + 1;
            }
            if (y > (float)*border) {
                *border = (int)ceil(y) + 1;
            }
            x *= invWidth;
            y *= invHeight;
            for (v = 0; v < 6; v++) {
                int index = base + v;
                quads->_vertexArray->setPosition(index, positions[v]);
                quads->_vertexArray->setColor(index, color);
                uv.vec[0] = (float)texCoords[v].u + x * (float)texCoords[v].du;
                uv.vec[1] = 1.0f - ((float)texCoords[v].v + y * (float)texCoords[v].dv);
                quads->_vertexArray->setTextureCoord(0, index, uv);
            }
        }
    }
    *out = quads;
    Gap::Core::igObject::ref(*out);
    return 0;
}

void igProjectiveShadowShader_Initialize(igProjectiveShadowShader *shader) {
    Gap::Sg::igProjectiveShadowShader *self = (Gap::Sg::igProjectiveShadowShader *)shader;
    int border = 1;
    Gap::Attrs::igGeometryAttr *quads;
    igVec3f eye;
    igVec3f origin;
    igVec3f up;
    igProjectiveShadowShader_BuildBlurQuads(&quads, self->_shadowTexW, self->_shadowTexH, &border);
    self->_quadsGeom->_attributes->append(quads);
    self->_quadsGeom->setFlags(4, true);
    self->_pShadowTexRD->setSize(self->_shadowTexW, self->_shadowTexH);
    self->_pBlurTexRD->setSize(self->_shadowTexW, self->_shadowTexH);
    self->_shadowViewport->setRegion(0, 0, self->_shadowTexW, self->_shadowTexH, 0.0f, 1.0f);
    self->_shadowInnerViewport->setRegion(border, border, self->_shadowTexW - border * 2, self->_shadowTexH - border * 2, 0.0f, 1.0f);

    /* Texture coordinates of the whole map scaled and moved into the viewport inside the border. */
    float scaleX = (float)(self->_shadowTexW - border * 2) / (float)self->_shadowTexW;
    float scaleY = (float)(self->_shadowTexH - border * 2) / (float)self->_shadowTexH;
    float offsetX = (float)border / (float)self->_shadowTexW;
    float offsetY = (float)border / (float)self->_shadowTexH;
    float *matrix = g_projectiveShadowViewportMatrix.m;
    matrix[12] = offsetX;
    matrix[13] = offsetY;
    matrix[0] = scaleX;
    matrix[5] = scaleY;
    matrix[1] = 0.0f;
    matrix[2] = 0.0f;
    matrix[3] = 0.0f;
    matrix[4] = 0.0f;
    matrix[6] = 0.0f;
    matrix[7] = 0.0f;
    matrix[8] = 0.0f;
    matrix[9] = 0.0f;
    matrix[10] = 1.0f;
    matrix[11] = 0.0f;
    matrix[14] = 0.0f;
    matrix[15] = 1.0f;

    if (self->_blurState) {
        self->_pShadowTex->setMagnificationFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
        self->_pShadowTex->setMinificationFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
    }
    igMatrix44f_MakeOrthographic((float *)self->_blurProjAttr->getMatrix(), -1.0f, 1.0f, -1.0f, 1.0f, -8.0f, 8.0f);
    up.set(0.0f, 1.0f, 0.0f);
    origin.set(0.0f, 0.0f, 0.0f);
    eye.set(0.0f, 0.0f, 5.0f);
    igMatrix44f_MakeLookAt(self->_blurMVMAttr->getMatrix()->m, eye.vec, origin.vec, up.vec);
    self->_viewToProjectedLightTextureMatrix->setProjectiveState(true);

    self->_pShadowTex->setMagnificationFilter(IG_GFX_TEXTURE_FILTER_LINEAR);
    self->_pShadowTex->setMinificationFilter(IG_GFX_TEXTURE_FILTER_LINEAR);
    self->_pShadowTex->setWrapS(IG_GFX_TEXTURE_WRAP_CLAMP);
    self->_pShadowTex->setWrapT(IG_GFX_TEXTURE_WRAP_CLAMP);
    self->_pShadowTexBind->setUnitID(0);
    self->_pShadowTexBind->setTexture(self->_pShadowTex);
    self->_pShadowTex->setSource(IG_GFX_TEXTURE_SOURCE_BUFFER);
    self->_pBlurTex->setSource(IG_GFX_TEXTURE_SOURCE_BUFFER);
    self->_pBlurTex->setMagnificationFilter(IG_GFX_TEXTURE_FILTER_LINEAR);
    self->_pBlurTex->setMinificationFilter(IG_GFX_TEXTURE_FILTER_LINEAR);
    self->_pBlurTex->setWrapS(IG_GFX_TEXTURE_WRAP_CLAMP);
    self->_pBlurTex->setWrapT(IG_GFX_TEXTURE_WRAP_CLAMP);
    self->_pBlurTexBind->setUnitID(0);
    self->_pBlurTexBind->setTexture(self->_pBlurTex);

    self->_pShadowTexRD->setState(true);
    self->_pShadowTexRD->setHandle(-1);
    self->_pShadowTexRD->setType(IG_GFX_RENDERDESTINATION_TEXTURE);
    self->_pShadowTexRD->setCreateMode(Gap::Attrs::igRenderDestinationAttr::RENDERDESTINATION_CREATE_MODE_AUTONOMOUS);
    self->_pShadowTexRD->setTextureCreateMode(Gap::Attrs::igRenderDestinationAttr::RENDERDESTINATION_TEXTURE_CREATE_MODE_AUTO_CREATE);
    self->_pShadowTexRD->setTexture(self->_pShadowTex);
    self->_unloadShadowTexRD->setTexture(self->_pShadowTex);
    self->_pSetShadowTexRD->setRenderDestinationAttr(self->_pShadowTexRD);
    self->_pShadowTexRD->setDepthBitsPerPixel(0);
    self->_pShadowTexRD->setStencilBitsPerPixel(0);

    self->_pBlurTexRD->setState(true);
    self->_pBlurTexRD->setHandle(-1);
    self->_pBlurTexRD->setType(IG_GFX_RENDERDESTINATION_TEXTURE);
    self->_pBlurTexRD->setCreateMode(Gap::Attrs::igRenderDestinationAttr::RENDERDESTINATION_CREATE_MODE_AUTONOMOUS);
    self->_pBlurTexRD->setTextureCreateMode(Gap::Attrs::igRenderDestinationAttr::RENDERDESTINATION_TEXTURE_CREATE_MODE_AUTO_CREATE);
    self->_pBlurTexRD->setTexture(self->_pBlurTex);
    self->_unloadBlurTexRD->setTexture(self->_pBlurTex);
    self->_pSetBlurTexRD->setRenderDestinationAttr(self->_pBlurTexRD);
    self->_pBlurTexRD->setDepthBitsPerPixel(0);
    self->_pBlurTexRD->setStencilBitsPerPixel(0);

    self->_pShadowTexBind1->setUnitID(1);
    Gap::Core::igObject::release(quads);
}

void FUN_001d5430(void) {
    R_1d5430 *t;
    t = ((R_1d5430 * *)DAT_005628d8)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_005628d8)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_005627e8)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_005627e8)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_005627f0)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_005627f0)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_005627f8)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_005627f8)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562800)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562800)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562808)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562808)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562810)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562810)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562818)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562818)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562820)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562820)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562838)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562838)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562840)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562840)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562850)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562850)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562858)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562858)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562860)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562860)[0] = 0;
    }
    t = ((R_1d5430 * *)g_shadowTextureFunctionAttr0)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)g_shadowTextureFunctionAttr0)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562870)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562870)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562878)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562878)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562880)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562880)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562828)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562828)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562830)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562830)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_005628d0)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_005628d0)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_005627e0)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_005627e0)[0] = 0;
    }
    t = ((R_1d5430 * *)DAT_00562848)[0];
    if (t != 0) {
        t->f4 = t->f4 - 1;
        if (((unsigned long long)((long long)t->f4 << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)t);
        ((R_1d5430 * *)DAT_00562848)[0] = 0;
    }
}

namespace Gap {
namespace Sg {

void igProjectiveShadowShader::userDestruct()
{
    if (igMetaObject_CountInstances(getMeta(), 1) == 0)
        FUN_001d5430();
    igGroup::userDestruct();
}
}
}

int FUN_001d5a70(P *arg0, Q_1d5a70 *arg1) {
    V4_1d5a70 v;
    int s0 = arg1->w52;
    ((Gap::Sg::igSorter *)arg1->w68)->beginCompoundRenderPackage(false);
    float w = 1.0f - arg0->f68;
    v.x = 0; v.y = 0; v.z = 0;
    v.w = w;
    arg0->o116->v30(&v);
    ((Gap::Sg::igAttrStackManager *)s0)->pushOverride((Gap::Attrs::igAttr *)DAT_00562820[0]);
    ((Gap::Sg::igAttrStackManager *)s0)->pushOverride((Gap::Attrs::igAttr *)DAT_00562850[0]);
    ((Gap::Sg::igAttrStackManager *)s0)->pushOverride((Gap::Attrs::igAttr *)arg0->w152);
    ((Gap::Sg::igAttrStackManager *)s0)->pushOverride((Gap::Attrs::igAttr *)arg0->w156);
    ((Gap::Sg::igAttrStackManager *)s0)->pushOverride((Gap::Attrs::igAttr *)arg0->w192);
    ((Gap::Sg::igSorter *)arg1->w68)->flushAttr((Gap::Attrs::igAttr *)DAT_00562840[0], (Gap::Sg::igAttrStackManager *)s0);
    ((Gap::Sg::igAttrStackManager *)s0)->popOverride((Gap::Attrs::igAttr *)arg0->w192);
    ((Gap::Sg::igAttrStackManager *)s0)->pushOverride((Gap::Attrs::igAttr *)DAT_005627f8[0]);
    ((Gap::Sg::igAttrStackManager *)s0)->pushAttr((Gap::Attrs::igAttr *)arg0->w88);
    ((Gap::Sg::igAttrStackManager *)s0)->pushAttr((Gap::Attrs::igAttr *)arg0->w92);
    if (arg0->b237 != 0) {
        ((Gap::Sg::igAttrStackManager *)s0)->pushOverride((Gap::Attrs::igAttr *)((int)arg0->o116));
    }
    ((Gap::Sg::igAttrStackManager *)s0)->pushOverride((Gap::Attrs::igAttr *)arg0->w196);
    FUN_001d5ef0((struct S60 *)arg0, (int)arg1);
    ((Gap::Sg::igAttrStackManager *)s0)->popOverride((Gap::Attrs::igAttr *)arg0->w196);
    if (arg0->b237 != 0) {
        ((Gap::Sg::igAttrStackManager *)s0)->popOverride((Gap::Attrs::igAttr *)((int)arg0->o116));
    }
    ((Gap::Sg::igAttrStackManager *)s0)->popAttr((Gap::Attrs::igAttr *)arg0->w92);
    ((Gap::Sg::igAttrStackManager *)s0)->popAttr((Gap::Attrs::igAttr *)arg0->w88);
    ((Gap::Sg::igAttrStackManager *)s0)->popOverride((Gap::Attrs::igAttr *)DAT_005627f8[0]);
    ((Gap::Sg::igAttrStackManager *)s0)->popOverride((Gap::Attrs::igAttr *)arg0->w156);
    ((Gap::Sg::igAttrStackManager *)s0)->popOverride((Gap::Attrs::igAttr *)arg0->w152);
    ((Gap::Sg::igAttrStackManager *)s0)->popOverride((Gap::Attrs::igAttr *)DAT_00562850[0]);
    ((Gap::Sg::igAttrStackManager *)s0)->popOverride((Gap::Attrs::igAttr *)DAT_00562820[0]);
    ((Gap::Sg::igSorter *)arg1->w68)->endCompoundRenderPackage();
    return arg0->w164;
}

void FUN_001d5c40(A0_1d5c40 *arg0, A1_1d5c40 *arg1) {
    int temp_s1;
    int temp_s0;

    temp_s0 = arg1->f34;
    ((Gap::Sg::igSorter *)arg1->f44)->beginCompoundRenderPackage(false);
    temp_s1 = FUN_001d5a70((P *)arg0, (Q_1d5a70 *)arg1);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->pushOverride((Gap::Attrs::igAttr *)arg1->fe8);
    if (arg0->f94 != 0) {
        FUN_001d5e60((struct A_1d5e60 *)arg0, (int)arg1);
    }
    ((Gap::Sg::igAttrStackManager *)temp_s0)->pushOverride((Gap::Attrs::igAttr *)DAT_005627e8[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->pushOverride((Gap::Attrs::igAttr *)temp_s1);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->pushOverride((Gap::Attrs::igAttr *)DAT_00562858[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->pushOverride((Gap::Attrs::igAttr *)g_shadowTextureFunctionAttr0[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->pushOverride((Gap::Attrs::igAttr *)arg0->f90);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->pushOverride((Gap::Attrs::igAttr *)DAT_00562878[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->pushOverride((Gap::Attrs::igAttr *)DAT_00562810[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->pushOverride((Gap::Attrs::igAttr *)DAT_00562800[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->pushOverride((Gap::Attrs::igAttr *)DAT_005628d0[0]);
    FUN_001d5e60((struct A_1d5e60 *)arg0, (int)arg1);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->popOverride((Gap::Attrs::igAttr *)DAT_005628d0[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->popOverride((Gap::Attrs::igAttr *)DAT_00562800[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->popOverride((Gap::Attrs::igAttr *)DAT_00562810[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->popOverride((Gap::Attrs::igAttr *)DAT_00562878[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->popOverride((Gap::Attrs::igAttr *)arg0->f90);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->popOverride((Gap::Attrs::igAttr *)g_shadowTextureFunctionAttr0[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->popOverride((Gap::Attrs::igAttr *)DAT_00562858[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->popOverride((Gap::Attrs::igAttr *)temp_s1);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->popOverride((Gap::Attrs::igAttr *)DAT_005627e8[0]);
    ((Gap::Sg::igAttrStackManager *)temp_s0)->popOverride((Gap::Attrs::igAttr *)arg1->fe8);
    FUN_001d5e00((void *)arg0, (S1_1d5e00 *)arg1);
    ((Gap::Sg::igSorter *)arg1->f44)->endCompoundRenderPackage();
}

void FUN_001d5e00(void *arg0, S1_1d5e00 *arg1) {
    if (*(unsigned char *)((char *)(arg0) + 236) != 0) {
        ((Gap::Sg::igSorter *)arg1->f44)->flushAttr((Gap::Attrs::igAttr *)*(int *)((char *)(arg0) + 228), (Gap::Sg::igAttrStackManager *)arg1->f34);
        ((Gap::Sg::igSorter *)arg1->f44)->flushAttr((Gap::Attrs::igAttr *)*(int *)((char *)(arg0) + 232), (Gap::Sg::igAttrStackManager *)arg1->f34);
    }
}

void FUN_001d5e60(struct A_1d5e60 *arg0, int arg1) {
    int n;
    int i;
    if (arg0->f28 != 0) {
        n = arg0->f28->count;
    } else {
        n = 0;
    }
    for (i = 0; i < n; i++) {
        ((Gap::Sg::igTraversal *)arg1)->dispatch((Gap::Core::igObject *)arg0->f28->data[i]);
    }
}

void FUN_001d5ef0(struct S60 *arg0, int arg1) {
    int n;
    int i;

    n = arg0->f60->count;
    for (i = 0; i < n; i++) {
        ((Gap::Sg::igTraversal *)arg1)->dispatch((Gap::Core::igObject *)arg0->f60->data[i]);
    }
}

void FUN_001d5f70(A_1d5f70 *arg0, int arg1, int *arg2, int *arg3, int *arg4) {
    int spA0[4];
    int sp90[4];
    int sp50[16];

    igMatrix44f_Copy((float *)arg4, (const float *)arg1);
    igMatrix44f_Multiply((float *)arg4, (const float *)arg4, (const float *)arg2);
    igMatrix44f_Multiply((float *)arg4, (const float *)arg4, (const float *)arg3);
    igMatrix44f_SetIdentity((float *)&sp50[0]);
    spA0[0] = 0x3F000000;
    spA0[2] = 0;
    spA0[1] = 0xBF000000;
    igMatrix44f_MakeScale((float *)&sp50[0], (const float *)&spA0[0]);
    sp90[0] = 0x3F000000;
    sp90[2] = 0x3F800000;
    sp90[1] = 0x3F000000;
    igMatrix44f_SetTranslation((float *)&sp50[0], (float *)&sp90[0]);
    if (arg0->f208 != 0) {
        igMatrix44f_Multiply((float *)&sp50[0], (const float *)&sp50[0], g_projectiveShadowViewportMatrix.m);
    }
    igMatrix44f_Multiply((float *)arg4, (const float *)arg4, (const float *)&sp50[0]);
}

void FUN_001d6060(O_1d6060 *arg0, char *arg1) {
    float spF0[3];
    Mx spB0;
    Mx sp70;
    Mx sp30;
    float t;

    spF0[0] = arg0->f32 + arg0->f44;
    spF0[1] = arg0->f36 + arg0->f48;
    spF0[2] = arg0->f40 + arg0->f52;
    igMatrix44f_MakeLookAt((float *)&spB0, (const float *)&arg0->f32, spF0, (const float *)((char *)arg0 + 132));
    if (arg0->f208 != 0) {
        igMatrix44f_MakeOrthographic((float *)&sp70, arg0->f224, arg0->f220, arg0->f216, arg0->f212, arg0->f124, arg0->f128);
    } else {
        t = 0.0174532924f * (2.0f * arg0->f56);
        igMatrix44f_MakePerspective((float *)&sp70, t, t, 1.0f, arg0->f124, arg0->f128);
    }
    arg0->f88->vX(&spB0);
    arg0->f92->vX(&sp70);
    FUN_001d5f70((A_1d5f70 *)arg0, (int)arg1, (int *)&spB0, (int *)&sp70, (int *)&sp30);
    arg0->f144->vX(&sp30);
}

void FUN_001d6190(struct S_1d6190 *arg0, char *arg1) {
    struct Src_1d6190 *t;
    if (arg0->f104 == 0) {
        igProjectiveShadowShader_ConfigureSharedAttrs();
        igProjectiveShadowShader_Initialize((igProjectiveShadowShader *)arg0);
        arg0->f104 = 1;
    }
    t = arg0->src;
    if (t != 0) {
        arg0->f32 = t->f116;
        arg0->f36 = t->f120;
        arg0->f40 = t->f124;
        t = arg0->src;
        arg0->f44 = t->f128;
        arg0->f48 = t->f132;
        arg0->f52 = t->f136;
        arg0->f56 = arg0->src->f96;
    }
    FUN_001d6060((O_1d6060 *)arg0, (char *)(arg1 + 164));
    FUN_001d5c40((A0_1d5c40 *)arg0, (A1_1d5c40 *)arg1);
}

namespace Gap {
namespace Sg {

void igProjectiveShadowShader::userPostLoad()
{
    igGroup::userPostLoad();
    if (_shadowReceivers != 0) {
        int count = _shadowReceivers->getCount();
        for (int i = 0; i < count; i++)
            appendChild(_shadowReceivers->get(i));
        _shadowReceivers = 0;
    }
}

void igProjectiveShadowShader::reset()
{
    _pShadowTexRD->reset();
    _pBlurTexRD->reset();
}
}
}

namespace Gap {
namespace Sg {

void igSceneInfo::setSceneGraph(igNode *sceneGraphParam)
{
    _sceneGraph = sceneGraphParam;
}
}
}

