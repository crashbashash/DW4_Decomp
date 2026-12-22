namespace Gap {
namespace Sg {

bool igShaderProcessor::configure(igSimpleShaderDispatchView *shader, igCapabilityManager *capabilityManager)
{
    return shader->_shaderData->getPassCount() > 0;
}

void igShaderProcessor::update(igSimpleShaderDispatchView *shader, igCommonTraversal *ct)
{

}

/* Pushes each pass's attributes as overrides, traverses the pass's children (or the shader's own when the pass
 * has no child list) if the pass is enabled in the pass mask, and pops the attributes in reverse order. */
IG_TRAVERSAL_RETURN igShaderProcessor::shade(igSimpleShaderDispatchView *shader, igCommonTraversal *ct)
{
    /* matching construct: the declaration order (pass and the index the push and pop loops share before stop,
     * pushCount ahead of passCount and passMask) sets retail's saved registers and spill slots;
     * with pushCount or pass declared where they are set, two spill slots or the first saved registers change. */
    igAttrStackManager *attrStacks = ct->_attrStack;
    int pass;
    int i;
    bool stop = false;
    igShaderData *shaderData = shader->_shaderData;
    int pushCount;
    /* matching construct: read as the field; through getPassCount() passCount and passMask swap their spill slots,
     * whichever is set first. */
    int passCount = shaderData->_attrPushLists->_count;
    igBitMask *passMask = shader->_passMask;

    for (pass = 0; pass < passCount && !stop; pass++) {
        igAttrList *pushList = shaderData->getPushList(pass);
        pushCount = pushList->getCount();
        for (i = 0; i < pushCount; i++) {
            igAttr *attr = pushList->get(i);
            attrStacks->fastPushOverride(attr);
        }
        if (passMask->isOn(pass)) {
            igNodeList *childList = shaderData->_childLists->get(pass);
            if (childList == 0) {
                if (igTraversal_TraverseChildren(ct, (igNode *)shader) == IG_TRAVERSAL_STOP)
                    stop = true;
            } else {
                for (int j = 0; j < childList->getCount(); j++) {
                    if (((igTraversal *)ct)->dispatch(childList->get(j)) == IG_TRAVERSAL_STOP) {
                        stop = true;
                        break;
                    }
                }
            }
        }
        igAttrList *popList = shaderData->getPopList(pass);
        for (i = popList->getCount() - 1; i >= 0; i--) {
            igAttr *attr = popList->get(i);
            attrStacks->fastPopOverride(attr);
        }
    }
    return stop ? IG_TRAVERSAL_STOP : IG_TRAVERSAL_CONTINUE;
}
}
}

/* The kit's igSimpleShader::setPassState: the passes up to one the mask does not reach yet are on. */
void igSimpleShader_SetPassState(igSimpleShaderDispatchView *shader, int pass, bool enable) {
    Gap::Core::igBitMask *mask = shader->_passMask;
    int bitCount = mask->_bitCount;
    if (bitCount <= pass) {
        mask->setBitCountUnsafe(pass + 1);
        for (int i = bitCount; i <= pass; i++) {
            shader->_passMask->setBit(i);
        }
    }
    shader->_passMask->setBit(pass, enable);
}
