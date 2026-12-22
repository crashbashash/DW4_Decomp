namespace Gap {
namespace Sg {

igTraversalFunctionList *igFrustCullTraversal::travProcs;

float g_outerFrustCullScaleInverse = 1.0f;
float g_fullFrustCullScale = 0.5f;

void igFrustCullTraversal::registerClass(igMetaObject *meta) {
    _registerClass(travProcs, meta);
}

void igFrustCullTraversal::userRegister() {
    travProcs = igTraversalFunctionList::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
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

void igFrustCullTraversal::userInstantiate(bool fromPersistentObject)
{
    igCommonTraversal::userInstantiate(fromPersistentObject);
    if (!fromPersistentObject) {
        cacheTravProcs();
        _modeMask |= FRUST_CULL;
        _cd->setState(false);
    }
}

void igFrustCullTraversal::_registerClass(igTraversalFunctionList *tpl, igMetaObject *meta)
{
    igCommonTraversal::_registerClass(tpl, meta);
    if (meta->isOfType(igNode::getClassTypeSafe())) {
        _setFunction(tpl, meta, igFrustCullNode);
    }
    if (meta->isOfType(igPlanarShadowShader::getClassTypeSafe())) {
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

/* The clip flags of a box's corners as vclip leaves them, six bits a corner for the last four: +x -x +y -y +z -z. */
enum {
    CLIP_ONE_CORNER = 0x3f,
    CLIP_ALL_PLANES = 0xffffff,
    CLIP_NEAR_AND_FAR = 0xc30c30,
    CLIP_SIDES = 0x3cf3cf
};

/* Classifies a box against the view frustum: the box corners are transformed to clip space and their
 * clip flags combined.
 *
 * vf1 to vf4 are the matrix's rows, vf5 the box's minimum, vf6 its maximum, vf20 to vf27 the corners in clip space.
 * vf10 to vf17 are the same with x and y scaled for a window; their z holds nothing of use, so only the side flags of
 * a test with them count. vi21 is the register I. vclip shifts six new flags into vi18, which keeps those of the last
 * four corners; they are there four instructions later, so every cfc2 reads the flags of an earlier vclip. The two
 * calculations and the reads are woven into each other to fill that wait. */
int igFrustCullTraversal::testBoxAgainstMatrix(const float *matrix, const float *boxMin, const float *boxMax) {
    unsigned int all;
    unsigned int any;
    bool narrow;
    float scale = g_outerFrustCullScaleInverse;

    if (scale == 1.0f) {
        scale = g_fullFrustCullScale;
        narrow = false;
    } else {
        narrow = true;
    }
    asm volatile {
            /* the matrix and the box, from any address */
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
            /* vf20: min x, min y, min z */
            vmulax.xyzw ACC,vf1,vf5x
            qmtc2 a3,vf6
            vmadday.xyzw ACC,vf2,vf5y
            vmaddaz.xyzw ACC,vf3,vf5z
            vmaddw.xyzw vf20,vf4,vf0w
            /* vf21: max x, min y, min z */
            vmulax.xyzw ACC,vf1,vf6x
            vmadday.xyzw ACC,vf2,vf5y
            vmaddaz.xyzw ACC,vf3,vf5z
            vclipw.xyz vf20,vf20w
            vmaddw.xyzw vf21,vf4,vf0w
            /* vf22: min x, max y, min z */
            vmulax.xyzw ACC,vf1,vf5x
            vmadday.xyzw ACC,vf2,vf6y
            vmaddaz.xyzw ACC,vf3,vf5z
            cfc2 all, vi18
            vclipw.xyz vf21,vf21w
            vmaddw.xyzw vf22,vf4,vf0w
            /* vf23: min x, min y, max z */
            vmulax.xyzw ACC,vf1,vf5x
            vmadday.xyzw ACC,vf2,vf5y
            vmaddaz.xyzw ACC,vf3,vf6z
            cfc2 a2,vi18
            vclipw.xyz vf22,vf22w
            vmaddw.xyzw vf23,vf4,vf0w
            and all, all, a2
            /* vf24: max x, max y, min z */
            vmulax.xyzw ACC,vf1,vf6x
            vmadday.xyzw ACC,vf2,vf6y
            vmaddaz.xyzw ACC,vf3,vf5z
            cfc2 a2,vi18
            vclipw.xyz vf23,vf23w
            vmaddw.xyzw vf24,vf4,vf0w
            and all, all, a2
            /* vf25: max x, min y, max z */
            vmulax.xyzw ACC,vf1,vf6x
            vmadday.xyzw ACC,vf2,vf5y
            vmaddaz.xyzw ACC,vf3,vf6z
            cfc2 a2,vi18
            cfc2 any, vi18      /* the first four corners */
            vclipw.xyz vf24,vf24w
            vmaddw.xyzw vf25,vf4,vf0w
            and all, all, a2
            /* vf26: min x, max y, max z */
            vmulax.xyzw ACC,vf1,vf5x
            vmadday.xyzw ACC,vf2,vf6y
            vmaddaz.xyzw ACC,vf3,vf6z
            cfc2 a2,vi18
            vclipw.xyz vf25,vf25w
            vmaddw.xyzw vf26,vf4,vf0w
            and all, all, a2
            /* vf27: max x, max y, max z */
            vmulax.xyzw ACC,vf1,vf6x
            vmadday.xyzw ACC,vf2,vf6y
            vmaddaz.xyzw ACC,vf3,vf6z
            cfc2 a2,vi18
            vclipw.xyz vf26,vf26w
            vmaddw.xyzw vf27,vf4,vf0w
            and all, all, a2
            /* the corners scaled for the outer window; the last three follow in the blocks below */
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
            or any, any, a2     /* and the last four */
            and all, all, a2
    }
    if ((any & CLIP_ALL_PLANES) == 0) {
        return FRUST_CULL_INSIDE;
    }
    if ((all & CLIP_ONE_CORNER) != 0) {
        return FRUST_CULL_OUTSIDE;
    }
    if ((any & CLIP_NEAR_AND_FAR) == 0) {
        if (narrow) {
            /* matching construct: a local of its own and volatile asm: else the load into the FPU and the move out
             * of it fold into one lw */
            float full = g_fullFrustCullScale;
            /* the sides of the outer window; at the same time vf10 to vf14 are scaled again, for the full window */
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
            if ((any & CLIP_SIDES) == 0) {
                return FRUST_CULL_INSIDE_WINDOW;
            }
        }
        /* the sides of the full window */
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
        if ((any & CLIP_SIDES) == 0) {
            return FRUST_CULL_INSIDE_SCISSOR_WINDOW;
        }
    }
    return FRUST_CULL_CLIPPED;
}

/* Tests a box where the attribute stacks have the node, against the frustum. */
int igFrustCullTraversal::testBound(const igAABox *box) {
    const igMatrix44f *mat = &((igModelViewMatrixAttr *)_attrStack->getTopOrDefault(igModelViewMatrixAttr::getClassMeta()))->_m;
    const igMatrix44f *proj = &((igProjectionMatrixAttr *)_attrStack->getTopOrDefault(igProjectionMatrixAttr::getClassMeta()))->_m;
    updateCompositeMatrix(mat, proj);
    return testBoxAgainstMatrix(_compMat.mat[0], box->_min.vec, box->_max.vec);
}

/* Goes on with a node whose bound tested so: an outside one is skipped, one the hardware need not clip is drawn with
 * clipping off, and below one that is wholly inside nothing is tested any more. */
IG_TRAVERSAL_RETURN igFrustCullTraversal::traverseTested(igNode *node, int result) {
    IG_TRAVERSAL_RETURN status;
    /* _cd is the attribute that switches clipping off. The node goes to igCommonTraversal's function for its class. */
    switch (result) {
    case FRUST_CULL_OUTSIDE:
        return IG_TRAVERSAL_CONTINUE;
    case FRUST_CULL_INSIDE_WINDOW:
    case FRUST_CULL_INSIDE: {
        _attrStack->fastPushAttr(_cd);
        /* below it igCommonTraversal's functions, which test nothing, take over */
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
        /* no clipping, but what is below is tested on */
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
        igVolume *bound = node->_bound;
        const igAABox *box = (igAABox *)bound;
        if (bound != 0) {
            igMetaObject *boxMeta = igAABox::getClassMeta();
            if (boxMeta == bound->getMeta()) {
                box = (igAABox *)bound;
            } else {
                igAABox *around = traversal->_boundingBox;
                box = around;
                float *min = around->_min.vec;
                float *max = around->_max.vec;
                min[0] = min[1] = min[2] = FLT_MAX;
                max[0] = max[1] = max[2] = -FLT_MAX;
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
    return testBoxAgainstMatrix(modelViewProj.mat[0], min.vec, max.vec);
}
}
}
