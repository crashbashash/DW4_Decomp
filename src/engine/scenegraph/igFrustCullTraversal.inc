namespace Gap {
namespace Sg {

float g_outerFrustCullScaleInverse = 1.0f;
float g_fullFrustCullScale = 0.5f;

void igFrustCullTraversal::registerClass(igMetaObject *meta) {
    _registerClass(travProcs, meta);
}

void igFrustCullTraversal::userRegister() {
    travProcs = igTraversalFunctionList::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
}

void igFrustCullTraversal::userUnregister() {
    igObject::release(travProcs);
}

void igFrustCullTraversal::reset()
{
    igCommonTraversal::reset();
    _curMVMat = 0;
    _curProjectionMat = 0;
}

void igFrustCullTraversal::userConstruct(int flag)
{
    igCommonTraversal::userConstruct(flag);
    if (flag == 0) {
        cacheTravProcs();
        _modeMask |= FRUST_CULL;
        _cd->setState(false);
    }
}

void igFrustCullTraversal::_registerClass(igTraversalFunctionList *tpl, igMetaObject *meta)
{
    igCommonTraversal::_registerClass(tpl, meta);
    if (igMetaObject_IsOfType(meta, igNode::getClassTypeSafe())) {
        _setFunction(tpl, meta, igFrustCullNode);
    }
    if (igMetaObject_IsOfType(meta, igPlanarShadowShader::getClassTypeSafe())) {
        _setFunction(tpl, meta, igFrustCullPlanarShadowShader);
    }
}

void igFrustCullTraversal::end(igNode *root)
{
    igCommonTraversal::end(root);
}

void igFrustCullTraversal::computeCompositeMatrix(const igMatrix44f *mat, const igMatrix44f *proj) {
    _compMat.multiply(*mat, *proj);
    _curMVMat = mat;
    _curProjectionMat = proj;

}

/* Classifies a box against the view frustum: the box corners are transformed to clip space and their
 * clip flags combined. */
int igFrustCullTraversal::testBoxAgainstMatrix(const float *matrix, const float *boxMin, const float *boxMax) {
    unsigned int all;
    unsigned int any;
    unsigned char narrow;
    float scale = g_outerFrustCullScaleInverse;

    if (scale == 1.0f) {
        scale = g_fullFrustCullScale;
        narrow = 0;
    } else {
        narrow = 1;
    }
    asm volatile {
            mtsab matrix, 0
            lq a2,0(matrix)
            lq a3,16(matrix)
            lq t0,32(matrix)
            lq t1,48(matrix)
            lq t2,64(matrix)
            qfsrv a2,a3,a2
            qfsrv a3,t0,a3
            qfsrv t0,t1,t0
            qfsrv t1,t2,t1
            qmtc2 a2,vf1
            qmtc2 a3,vf2
            qmtc2 t0,vf3
            qmtc2 t1,vf4
            lq a2,0(boxMin)
            lq a3,16(boxMin)
            mtsab boxMin, 0
            qfsrv a2,a3,a2
            lq a3,0(boxMax)
            lq t0,16(boxMax)
            qmtc2 a2,vf5
            mtsab boxMax, 0
            qfsrv a3,t0,a3
            vmulax.xyzw ACC,vf1,vf5x
            qmtc2 a3,vf6
            vmadday.xyzw ACC,vf2,vf5y
            vmaddaz.xyzw ACC,vf3,vf5z
            vmaddw.xyzw vf20,vf4,vf0w
            vmulax.xyzw ACC,vf1,vf6x
            vmadday.xyzw ACC,vf2,vf5y
            vmaddaz.xyzw ACC,vf3,vf5z
            vclipw.xyz vf20,vf20w
            vmaddw.xyzw vf21,vf4,vf0w
            vmulax.xyzw ACC,vf1,vf5x
            vmadday.xyzw ACC,vf2,vf6y
            vmaddaz.xyzw ACC,vf3,vf5z
            cfc2 all, vi18
            vclipw.xyz vf21,vf21w
            vmaddw.xyzw vf22,vf4,vf0w
            vmulax.xyzw ACC,vf1,vf5x
            vmadday.xyzw ACC,vf2,vf5y
            vmaddaz.xyzw ACC,vf3,vf6z
            cfc2 a2,vi18
            vclipw.xyz vf22,vf22w
            vmaddw.xyzw vf23,vf4,vf0w
            and all, all, a2
            vmulax.xyzw ACC,vf1,vf6x
            vmadday.xyzw ACC,vf2,vf6y
            vmaddaz.xyzw ACC,vf3,vf5z
            cfc2 a2,vi18
            vclipw.xyz vf23,vf23w
            vmaddw.xyzw vf24,vf4,vf0w
            and all, all, a2
            vmulax.xyzw ACC,vf1,vf6x
            vmadday.xyzw ACC,vf2,vf5y
            vmaddaz.xyzw ACC,vf3,vf6z
            cfc2 a2,vi18
            cfc2 any, vi18
            vclipw.xyz vf24,vf24w
            vmaddw.xyzw vf25,vf4,vf0w
            and all, all, a2
            vmulax.xyzw ACC,vf1,vf5x
            vmadday.xyzw ACC,vf2,vf6y
            vmaddaz.xyzw ACC,vf3,vf6z
            cfc2 a2,vi18
            vclipw.xyz vf25,vf25w
            vmaddw.xyzw vf26,vf4,vf0w
            and all, all, a2
            vmulax.xyzw ACC,vf1,vf6x
            vmadday.xyzw ACC,vf2,vf6y
            vmaddaz.xyzw ACC,vf3,vf6z
            cfc2 a2,vi18
            vclipw.xyz vf26,vf26w
            vmaddw.xyzw vf27,vf4,vf0w
            and all, all, a2
            mfc1 v0, scale
            nop
            ctc2 v0,vi21
            vmuli.xy vf10,vf20,I
            cfc2 a2,vi18
            vclipw.xyz vf27,vf27w
            and all, all, a2
            vmuli.xy vf11,vf21,I
            vmuli.xy vf12,vf22,I
            vmuli.xy vf13,vf23,I
            vnop
            cfc2 a2,vi18
            vmuli.xy vf14,vf24,I
            or any, any, a2
            and all, all, a2
    }
    if ((any & 0xffffff) == 0) {
        return FRUST_CULL_INSIDE;
    }
    if ((all & 0x3f) != 0) {
        return FRUST_CULL_OUTSIDE;
    }
    if ((any & 0xc30c30) == 0) {
        if (narrow) {
            /* matching construct: a separate local and a volatile asm statement: the PCode peephole skips a block
             * that starts at a volatile asm statement, so this lwc1 and the block's mfc1 are not folded into lw.
             * Every block of this function is written `asm volatile`, the VU0 inline-asm idiom's uniform form. */
            float full = g_fullFrustCullScale;
            asm volatile {
                    vclipw.xyz vf10,vf20w
                    vclipw.xyz vf11,vf21w
                    vclipw.xyz vf12,vf22w
                    vclipw.xyz vf13,vf23w
                    vmuli.xy vf15,vf25,I
                    vmuli.xy vf16,vf26,I
                    vmuli.xy vf17,vf27,I
                    mfc1 v0, full
                    nop
                    ctc2 v0,vi21
                    cfc2 a3, vi18
                    vclipw.xyz vf14,vf24w
                    vclipw.xyz vf15,vf25w
                    vclipw.xyz vf16,vf26w
                    vclipw.xyz vf17,vf27w
                    vmuli.xy vf10,vf20,I
                    vmuli.xy vf11,vf21,I
                    vmuli.xy vf12,vf22,I
                    cfc2 a2,vi18
                    vmuli.xy vf13,vf23,I
                    or any, a3, a2
                    vmuli.xy vf14,vf24,I
            }
            if ((any & 0x3cf3cf) == 0) {
                return FRUST_CULL_INSIDE_WINDOW;
            }
        }
        asm volatile {
            vclipw.xyz vf10,vf20w
            vclipw.xyz vf11,vf21w
            vclipw.xyz vf12,vf22w
            vclipw.xyz vf13,vf23w
            vmuli.xy vf15,vf25,I
            vmuli.xy vf16,vf26,I
            vmuli.xy vf17,vf27,I
            vnop
            cfc2 a3,vi18
            vclipw.xyz vf14,vf24w
            vclipw.xyz vf15,vf25w
            vclipw.xyz vf16,vf26w
            vclipw.xyz vf17,vf27w
            vnop
            vnop
            vnop
            cfc2 a2,vi18
            nop
            or any, a3, a2
            nop
        }
        if ((any & 0x3cf3cf) == 0) {
            return FRUST_CULL_INSIDE_SCISSOR_WINDOW;
        }
    }
    return FRUST_CULL_CLIPPED;
}

/* Tests a box where the attribute stacks have the node, against the frustum. */
int igFrustCullTraversal::testBound(const Gap::Math::igAABox *box) {
    const igMatrix44f *mat = &((Gap::Attrs::igModelViewMatrixAttr *)_attrStack->getTopOrDefault(Gap::Attrs::igModelViewMatrixAttr::getClassMeta()))->_m;
    const igMatrix44f *proj = &((Gap::Attrs::igProjectionMatrixAttr *)_attrStack->getTopOrDefault(Gap::Attrs::igProjectionMatrixAttr::getClassMeta()))->_m;
    updateCompositeMatrix(mat, proj);
    return testBoxAgainstMatrix(_compMat.m, box->_min.vec, box->_max.vec);
}

/* Goes on with a node whose bound tested so: an outside one is skipped, one the hardware need not clip is drawn with
 * clipping off, and below one that is wholly inside nothing is tested any more. */
IG_TRAVERSAL_RETURN igFrustCullTraversal::traverseTested(igNode *node, int result) {
    IG_TRAVERSAL_RETURN status;
    switch (result) {
    case FRUST_CULL_OUTSIDE:
        return IG_TRAVERSAL_CONTINUE;
    case FRUST_CULL_INSIDE_WINDOW:
    case FRUST_CULL_INSIDE: {
        _attrStack->fastPushAttr(_cd);
        igTraversalFunctionList *saved = _travProcs;
        _travProcs = igCommonTraversal::_getTraversalFunctions();
        status = igCommonTraversal::_getTraversalFunctions()->get((unsigned)node->_handle)(this, node);
        _travProcs = saved;
        _attrStack->fastPopAttr(_cd);
        if (status == IG_TRAVERSAL_STOP) {
            return IG_TRAVERSAL_STOP;
        }
        return IG_TRAVERSAL_CONTINUE;
    }
    case FRUST_CULL_CLIPPED:
        if (igCommonTraversal::_getTraversalFunctions()->get((unsigned)node->_handle)(this, node) == IG_TRAVERSAL_STOP) {
            return IG_TRAVERSAL_STOP;
        }
        return IG_TRAVERSAL_CONTINUE;
    case FRUST_CULL_INSIDE_SCISSOR_WINDOW:
        _attrStack->fastPushAttr(_cd);
        status = igCommonTraversal::_getTraversalFunctions()->get((unsigned)node->_handle)(this, node);
        _attrStack->fastPopAttr(_cd);
        if (status == IG_TRAVERSAL_STOP) {
            return IG_TRAVERSAL_STOP;
        }
        return IG_TRAVERSAL_CONTINUE;
    }
    return IG_TRAVERSAL_CONTINUE;
}

/* Tests the node's bound first, a sphere or another volume by the box around it. */
IG_TRAVERSAL_RETURN igFrustCullNode(igTraversal *trav, igObject *object) {
    igFrustCullTraversal *traversal = (igFrustCullTraversal *)trav;
    igNode *node = (igNode *)object;
    if (traversal->_modeMask & igFrustCullTraversal::FRUST_CULL) {
        Gap::Math::igVolume *bound = node->_bound;
        const Gap::Math::igAABox *box = (Gap::Math::igAABox *)bound;
        if (bound != 0) {
            igMetaObject *boxMeta = Gap::Math::igAABox::getClassMeta();
            if (boxMeta == bound->getMeta()) {
                box = (Gap::Math::igAABox *)bound;
            } else {
                Gap::Math::igAABox *around = traversal->_boundingBox;
                box = around;
                float *min = around->_min.vec;
                float *max = around->_max.vec;
                min[0] = min[1] = min[2] = 3.4028235e38f;
                max[0] = max[1] = max[2] = -3.4028235e38f;
                around->extendBy(bound);
            }
            return traversal->traverseTested(node, traversal->testBound(box));
        }
    }
    unsigned int handle = node->_handle;
    return igCommonTraversal::_getTraversalFunctions()->get(handle)(traversal, node);
}

IG_TRAVERSAL_RETURN igFrustCullPlanarShadowShader(igTraversal *trav, igObject *object) {
    igFrustCullTraversal *traversal = (igFrustCullTraversal *)trav;
    igPlanarShadowShader *shader = (igPlanarShadowShader *)object;
    return igCommonTraversal::_getTraversalFunctions()->get(shader->_handle)(traversal, shader);
}

bool igFrustCullTraversal::setOuterFrustCullScale(float scale) {
    if (scale < _outerScissorWindowScale && !(scale < 1.0f)) {
        _outerFrustCullScale = scale;
        g_outerFrustCullScaleInverse = 1.0f / scale;
        return true;
    }
    return false;

}

int igFrustCullTraversal::testBox(const igVec3f &min, const igVec3f &max, const igMatrix44f &modelViewProj) {
    return testBoxAgainstMatrix(modelViewProj.m, min.vec, max.vec);
}
}
}
