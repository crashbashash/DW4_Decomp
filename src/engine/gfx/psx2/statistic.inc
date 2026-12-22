namespace Gap {
namespace Gfx {

bool igPsx2VisualContext::getStatistic(unsigned int stat)
{
    return getStatisticCapability(stat);
}

bool igPsx2VisualContext::getStatisticCapability(unsigned int stat) {
    bool supported = false;
    switch (stat) {
    case IG_GFX_STATISTIC_VERTEX_COUNT:
    case IG_GFX_STATISTIC_TRIANGLE_COUNT:
    case IG_GFX_STATISTIC_TEXTURE_COUNT:
    case IG_GFX_STATISTIC_TEXTURE_ALLOCATED:
    case IG_GFX_STATISTIC_FRAME_COUNT:
    case IG_GFX_STATISTIC_VSYNC_COUNT:
    case IG_GFX_STATISTIC_DRAWING_TIME:
    case IG_GFX_STATISTIC_BEST_TIME:
    case IG_GFX_STATISTIC_WORST_TIME:
    case IG_GFX_STATISTIC_REDUNDANT_COLOR:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHTING:
    case IG_GFX_STATISTIC_REDUNDANT_VERTEXBLENDING:
    case IG_GFX_STATISTIC_REDUNDANT_CLIPPING:
    case IG_GFX_STATISTIC_REDUNDANT_SHADEMODE:
    case IG_GFX_STATISTIC_DMA_VU1_TIME:
    case IG_GFX_STATISTIC_DMA_VU1_SIZE:
    case IG_GFX_STATISTIC_DMA_VU1_COUNT:
    case IG_GFX_STATISTIC_DMA_GIF_TIME:
    case IG_GFX_STATISTIC_DMA_GIF_SIZE:
    case IG_GFX_STATISTIC_DMA_GIF_COUNT:
    case IG_GFX_STATISTIC_GIF_INT_COUNT:
    case IG_GFX_STATISTIC_VIF1_INT_COUNT:
    case IG_GFX_STATISTIC_WAIT_TIME:
    case IG_GFX_STATISTIC_REMAIN_TIME:
    case IG_GFX_STATISTIC_STATE_CHANGE_COUNT:
    case IG_GFX_STATISTIC_STATE_VALIDATE_COUNT:
    case IG_GFX_STATISTIC_TEXMEM_SIZE:
    case IG_GFX_STATISTIC_TEXMEMFREE_SIZE:
    case IG_GFX_STATISTIC_RESIZE_CLUT:
    case IG_GFX_STATISTIC_RESIZE_DMAPREDICATE:
    case IG_GFX_STATISTIC_RESIZE_DMACOMPLETION:
    case IG_GFX_STATISTIC_RESIZE_FINISH:
    case IG_GFX_STATISTIC_RESIZE_TEXTURE:
    case IG_GFX_STATISTIC_RESIZE_VIF0:
    case IG_GFX_STATISTIC_RESIZE_VIF1:
    case IG_GFX_STATISTIC_RESIZE_GIF:
    case IG_GFX_STATISTIC_RESIZE_VIF0_SIZE:
    case IG_GFX_STATISTIC_RESIZE_VIF1_SIZE:
    case IG_GFX_STATISTIC_RESIZE_GIF_SIZE:
    case IG_GFX_STATISTIC_RESIZE_STATE_CACHE:
    case IG_GFX_STATISTIC_RESIZE_MULTIPASS:
    case IG_GFX_STATISTIC_CAPTURE_TRIGGER:
    case IG_GFX_STATISTIC_PARTICLE_UPDATE_COUNT:
    case IG_GFX_STATISTIC_PARTICLE_COUNT:
    case IG_GFX_STATISTIC_REDUNDANT_VERTEX_ARRAY:
    case IG_GFX_STATISTIC_REDUNDANT_STRIP_LENGTH:
    case IG_GFX_STATISTIC_REDUNDANT_INDEX_ARRAY:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_DIFFUSE:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPECULAR:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_AMBIENT:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_POSITION:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPOT_DIRECTION:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPOT_CUTOFF:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPOT_EXPONENT:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_CONSTANT_ATTENUATION:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_LINEAR_ATTENUATION:
    case IG_GFX_STATISTIC_REDUNDANT_LIGHT_QUADRATIC_ATTENUATION:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_DIFFUSE:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_AMBIENT:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_EMMISIVE:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SPECULAR:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SHININESS:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SIDE:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SPECULAR_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_COLOR_MODE:
    case IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SCENE_AMBIENT:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_MATRIX_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_NORMALIZE_NORMALS_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_BLENDING_ENABLE:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_0:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_1:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_2:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_3:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_4:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_5:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_6:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_7:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_0:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_1:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_2:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_3:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_4:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_5:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_6:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_7:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_0:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_1:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_2:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_3:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_4:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_5:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_6:
    case IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_7:
    case IG_GFX_STATISTIC_REDUNDANT_EDGE_ANTI_ALIAS_ENABLE:
    case IG_GFX_STATISTIC_REDUNDANT_ALPHA_ENABLE:
    case IG_GFX_STATISTIC_REDUNDANT_DEST_ALPHA_TEST_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_DEST_ALPHA_TEST_FUNCTION:
    case IG_GFX_STATISTIC_REDUNDANT_ALPHA_FUNCTION:
    case IG_GFX_STATISTIC_REDUNDANT_ALPHA_VALUE:
    case IG_GFX_STATISTIC_REDUNDANT_MATRIX_OPTIMIZATION_ENABLE:
    case IG_GFX_STATISTIC_REDUNDANT_CULL_FACE_ENABLE:
    case IG_GFX_STATISTIC_REDUNDANT_CULL_FACE_MODE:
    case IG_GFX_STATISTIC_REDUNDANT_DEPTH_TEST_ENABLE:
    case IG_GFX_STATISTIC_REDUNDANT_DEPTH_TEST_FUNCTION:
    case IG_GFX_STATISTIC_REDUNDANT_DEPTH_WRITE:
    case IG_GFX_STATISTIC_REDUNDANT_STENCIL_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_STENCIL_REFERENCE_VALUE:
    case IG_GFX_STATISTIC_REDUNDANT_STENCIL_FUNCTION:
    case IG_GFX_STATISTIC_REDUNDANT_RENDER_MODE:
    case IG_GFX_STATISTIC_REDUNDANT_RENDER_SIDES:
    case IG_GFX_STATISTIC_REDUNDANT_FOG_ENABLE:
    case IG_GFX_STATISTIC_REDUNDANT_FOG_DENSITY:
    case IG_GFX_STATISTIC_REDUNDANT_FOG_MODE:
    case IG_GFX_STATISTIC_REDUNDANT_FOG_COLOR:
    case IG_GFX_STATISTIC_REDUNDANT_FOG_NEAR:
    case IG_GFX_STATISTIC_REDUNDANT_FOG_FAR:
    case IG_GFX_STATISTIC_REDUNDANT_COLOR_SCALER_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_COLOR_SCALER_VALUE:
    case IG_GFX_STATISTIC_REDUNDANT_COLOR_CLAMP_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_ALPHA_BLENDING_CONTROL:
    case IG_GFX_STATISTIC_REDUNDANT_ALPHA_BLENDING_CORRECTION:
    case IG_GFX_STATISTIC_REDUNDANT_PIXEL_PIPELINE_MODE:
    case IG_GFX_STATISTIC_REDUNDANT_DITHER_STATE:
    case IG_GFX_STATISTIC_REDUNDANT_DITHER_MATRIX:
    case IG_GFX_STATISTIC_REDUNDANT_MULTI_PASS_COUNT:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_0:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_1:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_2:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_3:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_4:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_5:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_6:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_7:
    case IG_GFX_STATISTIC_REDUNDANT_MINIFICATION_FILTER:
    case IG_GFX_STATISTIC_REDUNDANT_MAGNIFICATION_FILTER:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STATE_FILTER:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_CLAMP_U:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_CLAMP_V:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_0:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_1:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_2:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_3:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_4:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_5:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_6:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_7:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_0:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_1:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_2:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_3:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_4:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_5:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_6:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_7:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_0:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_1:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_2:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_3:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_4:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_5:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_6:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_7:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_0:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_1:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_2:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_3:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_4:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_5:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_6:
    case IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_7:
    case IG_GFX_STATISTIC_RENDERLISTED_VERTEX_COUNT:
    case IG_GFX_STATISTIC_RENDERLISTED_TRIANGLE_COUNT:
    case IG_GFX_STATISTIC_INDEXED_VERTEX_COUNT:
        supported = true;
        break;
    }
    return supported;
}
}
}

unsigned char g_dmaVu1SizeStatisticEnabled;
unsigned char g_dmaGifSizeStatisticEnabled;

namespace Gap {
namespace Gfx {

bool igPsx2VisualContext::setStatistic(unsigned int stat, bool enb)
{
    StatisticsCapture *node;

    bool supported = getStatisticCapability(stat);
    if (supported) {
        if (stat == IG_GFX_STATISTIC_DMA_VU1_SIZE) {
            g_dmaVu1SizeStatisticEnabled = enb;
        }
        if (stat == IG_GFX_STATISTIC_DMA_GIF_SIZE) {
            g_dmaGifSizeStatisticEnabled = enb;
        }
        if (stat == IG_GFX_STATISTIC_DMA_VU1_SIZE) {
        } else if (stat == IG_GFX_STATISTIC_DMA_GIF_SIZE) {
        } else if (stat == IG_GFX_STATISTIC_CAPTURE_TRIGGER) {
            for (node = (StatisticsCapture *)_statisticCaptures; node != 0; node = node->next) {
                node->active = 1;
                node->startCapture = 0;
            }
        }
    }
    return supported;
}

/* Keeps the counters of the last call and takes new ones; the first call after a reset compares with zero. */
void igPsx2VisualContext::getStatistic() {
    if (g_statisticsNeedReset != 0) {
        memset(&g_statistics, 0, sizeof(g_statistics));
        g_statisticsTime = 0;
        g_statisticsNeedReset = 0;
    }
    g_previousStatisticsTime = g_statisticsTime;
    g_previousStatistics.vertices = g_statistics.vertices;
    g_previousStatistics.primitives = g_statistics.primitives;
    g_previousStatistics.textureBinds = g_statistics.textureBinds;
    g_previousStatistics.textureMemoryUsed = g_statistics.textureMemoryUsed;
    g_previousStatistics.textureMemoryFree = g_statistics.textureMemoryFree;
    g_previousStatistics.framesTimed = g_statistics.framesTimed;
    g_previousStatistics.vsyncs = g_statistics.vsyncs;
    g_previousStatistics.stateSends = g_statistics.stateSends;
    g_previousStatistics.functionTablesSent = g_statistics.functionTablesSent;
    g_previousStatistics.lightingFunctionsSent = g_statistics.lightingFunctionsSent;
    g_previousStatistics.lightsSent = g_statistics.lightsSent;
    g_previousStatistics.gifTagsSent = g_statistics.gifTagsSent;
    g_previousStatistics.vertexFormatsSent = g_statistics.vertexFormatsSent;
    g_previousStatistics.blendMatricesSent = g_statistics.blendMatricesSent;
    g_previousStatistics.gsRegistersSent = g_statistics.gsRegistersSent;
    g_previousStatistics.vuBufferLayoutsSent = g_statistics.vuBufferLayoutsSent;
    g_previousStatistics.passSetupsSent = g_statistics.passSetupsSent;
    g_previousStatistics.lightingSwitches = g_statistics.lightingSwitches;
    g_previousStatistics.materialSets = g_statistics.materialSets;
    g_previousStatistics.lightingModeSets = g_statistics.lightingModeSets;
    g_previousStatistics.lightSets = g_statistics.lightSets;
    g_previousStatistics.lightSwitches = g_statistics.lightSwitches;
    g_previousStatistics.colourModeChanges = g_statistics.colourModeChanges;
    g_previousStatistics.primitiveChanges = g_statistics.primitiveChanges;
    g_previousStatistics.capabilityChanges = g_statistics.capabilityChanges;
    g_previousStatistics.vif1InterruptCount = g_statistics.vif1InterruptCount;
    g_previousStatistics.gifInterruptCount = g_statistics.gifInterruptCount;
    g_previousStatistics.vif1DmaCount = g_statistics.vif1DmaCount;
    g_previousStatistics.vif1PartialPackets = g_statistics.vif1PartialPackets;
    g_previousStatistics.vif1DmaQuadwords = g_statistics.vif1DmaQuadwords;
    g_previousStatistics.vif1DmaTime = g_statistics.vif1DmaTime;
    g_previousStatistics.gifDmaCount = g_statistics.gifDmaCount;
    g_previousStatistics.gifPartialPackets = g_statistics.gifPartialPackets;
    g_previousStatistics.gifDmaQuadwords = g_statistics.gifDmaQuadwords;
    g_previousStatistics.gifDmaTime = g_statistics.gifDmaTime;
    g_previousStatistics.dmaOverlapTime = g_statistics.dmaOverlapTime;
    g_previousStatistics.frameTimeTotal = g_statistics.frameTimeTotal;
    g_previousStatistics.frameTimeMin = g_statistics.frameTimeMin;
    g_previousStatistics.frameTimeMax = g_statistics.frameTimeMax;
    g_previousStatistics.unusedWaitTime0 = g_statistics.unusedWaitTime0;
    g_previousStatistics.unusedWaitTime1 = g_statistics.unusedWaitTime1;
    g_previousStatistics.unusedWaitTime2 = g_statistics.unusedWaitTime2;
    g_previousStatistics.dmaWaitTime = g_statistics.dmaWaitTime;
    g_previousStatistics.swapWaitTime = g_statistics.swapWaitTime;
    g_previousStatistics.finishWaitTime = g_statistics.finishWaitTime;
    g_previousStatistics.unusedWaitTime3 = g_statistics.unusedWaitTime3;
    g_previousStatistics.sleepTime = g_statistics.sleepTime;
    g_previousStatistics.unused = g_statistics.unused;
    g_previousStatistics.displayListVertices = g_statistics.displayListVertices;
    g_previousStatistics.displayListPrimitives = g_statistics.displayListPrimitives;
    g_previousStatistics.fastPathVertices = g_statistics.fastPathVertices;
    g_previousStatistics.fastLitPathVertices = g_statistics.fastLitPathVertices;
    g_previousStatistics.litPathVertices = g_statistics.litPathVertices;
    g_previousStatistics.vu1BlendVertices = g_statistics.vu1BlendVertices;
    g_previousStatistics.vu0BlendVertices = g_statistics.vu0BlendVertices;
    g_previousStatistics.vu1MultiPassVertices = g_statistics.vu1MultiPassVertices;
    g_previousStatistics.indexedVertices = g_statistics.indexedVertices;
    p2GetStatistics(&g_statistics);
}

#define DELTA(field) ((float)(g_statistics.field - g_previousStatistics.field))

/* One statistic of the frames between the last two getStatistic calls, most as an average for a frame, times in
 * milliseconds and DMA sizes in bytes; -1 for one the context does not keep or when no frame passed. The counts the
 * context keeps itself start again when they are read. */
float igPsx2VisualContext::getStatisticValue(int stat) {
    float result = -1.0f;
    float elapsed = DELTA(framesTimed);
    if (!(elapsed <= 0.0f)) {
        switch (stat) {
        case IG_GFX_STATISTIC_FRAME_COUNT: result = elapsed; break;
        case IG_GFX_STATISTIC_VSYNC_COUNT: result = DELTA(vsyncs); break;
        case IG_GFX_STATISTIC_VERTEX_COUNT: result = DELTA(vertices) / elapsed; break;
        case IG_GFX_STATISTIC_TRIANGLE_COUNT: result = DELTA(primitives) / elapsed; break;
        case IG_GFX_STATISTIC_DRAWING_TIME: result = (1000.0f * (DELTA(frameTimeTotal) / (float)TICKS_PER_SECOND)) / elapsed; break;
        case IG_GFX_STATISTIC_BEST_TIME: result = 1000.0f * ((float)g_statistics.frameTimeMin / (float)TICKS_PER_SECOND); break;
        case IG_GFX_STATISTIC_WORST_TIME: result = 1000.0f * ((float)g_statistics.frameTimeMax / (float)TICKS_PER_SECOND); break;
        case IG_GFX_STATISTIC_TEXTURE_COUNT: result = DELTA(textureBinds) / elapsed; break;
        case IG_GFX_STATISTIC_GIF_INT_COUNT: result = DELTA(gifInterruptCount) / elapsed; break;
        case IG_GFX_STATISTIC_VIF1_INT_COUNT: result = DELTA(vif1InterruptCount) / elapsed; break;
        case IG_GFX_STATISTIC_TEXTURE_ALLOCATED: result = (float)g_textureBytesAllocated; break;
        case IG_GFX_STATISTIC_DMA_VU1_TIME: result = (1000.0f * (DELTA(vif1DmaTime) / (float)TICKS_PER_SECOND)) / elapsed; break;
        case IG_GFX_STATISTIC_DMA_VU1_SIZE: result = (16.0f * DELTA(vif1DmaQuadwords)) / elapsed; break;
        case IG_GFX_STATISTIC_DMA_VU1_COUNT: result = DELTA(vif1DmaCount) / elapsed; break;
        case IG_GFX_STATISTIC_DMA_GIF_TIME: result = (1000.0f * (DELTA(gifDmaTime) / (float)TICKS_PER_SECOND)) / elapsed; break;
        case IG_GFX_STATISTIC_DMA_GIF_SIZE: result = (16.0f * DELTA(gifDmaQuadwords)) / elapsed; break;
        case IG_GFX_STATISTIC_DMA_GIF_COUNT: result = DELTA(gifDmaCount) / elapsed; break;
        case IG_GFX_STATISTIC_REMAIN_TIME: result = 1000.0f * ((DELTA(swapWaitTime) / elapsed) / (float)TICKS_PER_SECOND); break;
        case IG_GFX_STATISTIC_WAIT_TIME: {
            float sum = DELTA(unusedWaitTime0) / elapsed;
            sum = sum + DELTA(unusedWaitTime1) / elapsed;
            sum = sum + DELTA(unusedWaitTime2) / elapsed;
            sum = sum + DELTA(dmaWaitTime) / elapsed;
            sum = sum + DELTA(finishWaitTime) / elapsed;
            sum = sum + DELTA(unusedWaitTime3) / elapsed;
            sum = sum + DELTA(sleepTime) / elapsed;
            result = 1000.0f * (sum / (float)TICKS_PER_SECOND);
            break;
        }
        case IG_GFX_STATISTIC_STATE_CHANGE_COUNT: result = DELTA(capabilityChanges) / elapsed; break;
        case IG_GFX_STATISTIC_STATE_VALIDATE_COUNT: result = DELTA(stateSends) / elapsed; break;
        case IG_GFX_STATISTIC_RESIZE_CLUT: result = (float)p2GetPoolAllocated(P2_POOL_IMAGE); break;
        case IG_GFX_STATISTIC_RESIZE_DMAPREDICATE: result = (float)p2GetPoolAllocated(P2_POOL_DMA_PREDICATE); break;
        case IG_GFX_STATISTIC_RESIZE_DMACOMPLETION: result = (float)p2GetPoolAllocated(P2_POOL_DMA_COMPLETION); break;
        case IG_GFX_STATISTIC_RESIZE_FINISH: result = (float)p2GetPoolAllocated(P2_POOL_FINISH); break;
        case IG_GFX_STATISTIC_RESIZE_TEXTURE: result = (float)p2GetPoolAllocated(P2_POOL_TEXTURE); break;
        case IG_GFX_STATISTIC_RESIZE_VIF0: result = (float)p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF0); break;
        case IG_GFX_STATISTIC_RESIZE_VIF1: result = (float)p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF1); break;
        case IG_GFX_STATISTIC_RESIZE_GIF: result = (float)p2GetPoolAllocated(P2_POOL_DMA_BUFFER_GIF); break;
        case IG_GFX_STATISTIC_RESIZE_VIF0_SIZE: result = (float)p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF0_SIZE); break;
        case IG_GFX_STATISTIC_RESIZE_VIF1_SIZE: result = (float)p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF1_SIZE); break;
        case IG_GFX_STATISTIC_RESIZE_GIF_SIZE: result = (float)p2GetPoolAllocated(P2_POOL_DMA_BUFFER_GIF_SIZE); break;
        case IG_GFX_STATISTIC_RESIZE_STATE_CACHE: result = (float)p2GetPoolAllocated(P2_POOL_STATE_CACHE); break;
        case IG_GFX_STATISTIC_RESIZE_MULTIPASS: result = (float)p2GetPoolAllocated(P2_POOL_MULTIPASS); break;
        case IG_GFX_STATISTIC_PARTICLE_UPDATE_COUNT: result = (float)g_particleUpdateCount / elapsed; g_particleUpdateCount = 0; break;
        case IG_GFX_STATISTIC_PARTICLE_COUNT: result = (float)g_particleCount / elapsed; g_particleCount = 0; break;
        case IG_GFX_STATISTIC_REDUNDANT_COLOR: result = (float)g_redundantColorCount / elapsed; g_redundantColorCount = 0; break;
        case IG_GFX_STATISTIC_REDUNDANT_LIGHTING: result = (float)g_redundantColorCount / elapsed; g_redundantColorCount = 0; break;
        case IG_GFX_STATISTIC_REDUNDANT_VERTEXBLENDING: result = (float)g_redundantColorCount / elapsed; g_redundantColorCount = 0; break;
        case IG_GFX_STATISTIC_REDUNDANT_SHADEMODE: result = (float)g_redundantColorCount / elapsed; g_redundantColorCount = 0; break;
        case IG_GFX_STATISTIC_RENDERLISTED_VERTEX_COUNT: result = DELTA(displayListVertices) / elapsed; break;
        case IG_GFX_STATISTIC_RENDERLISTED_TRIANGLE_COUNT: result = DELTA(displayListPrimitives) / elapsed; break;
        case IG_GFX_STATISTIC_INDEXED_VERTEX_COUNT: result = DELTA(indexedVertices) / elapsed; break;
        }
        if (stat >= IG_GFX_STATISTIC_REDUNDANT_START && stat <= IG_GFX_STATISTIC_REDUNDANT_END) {
            result = (float)redundantCount(stat) / elapsed;
            redundantCount(stat) = 0;
        }
    }
    if (result == -1.0f) {
        if (stat == IG_GFX_STATISTIC_TEXMEM_SIZE) {
            p2Statistics snapshot;
            p2GetStatistics(&snapshot);
            result = (float)snapshot.textureMemoryUsed;
        } else if (stat == IG_GFX_STATISTIC_TEXMEMFREE_SIZE) {
            p2Statistics snapshot;
            p2GetStatistics(&snapshot);
            result = (float)snapshot.textureMemoryFree;
        }
    }
    return result;
}

#undef DELTA

/* Forgets the captures and clears the redundant-state counters, all but the last (a bug of the original). */
void igPsx2VisualContext::resetStatisticCaptures() {
    int i;
    _statisticCaptures = 0;
    i = 0;
    do {
        g_redundantCounts[i] = 0;
    } while (++i < IG_GFX_STATISTIC_REDUNDANT_END - IG_GFX_STATISTIC_REDUNDANT_START);
}

/* Releases every capture of the context's list and forgets it. */
void igPsx2VisualContext::releaseStatisticCaptures(int keepStorage) {
    StatisticsCapture *capture;
    StatisticsCapture *next;
    igStringObj *name;

    capture = (StatisticsCapture *)_statisticCaptures;
    if (capture != 0) {
        do {
            name = capture->name;
            next = capture->next;
            name->release();
            ((igMemoryPoolView *)this->getStatisticsMemoryPool())->free(capture);
        } while (next != 0);
    }
    _statisticCaptures = 0;
}
}
}

#define REPORT(args) { igReport_Printf args; igReport_Flush(); }
#define PER_FRAME(field) ((int)((capture->end.field - capture->start.field) / frameCount))
#define DMA_MS(field) (1000.0f * (__floatdisf(capture->end.field - capture->start.field) / (float)9216000) / frameCount)
#define PERCENT(part, whole) (100.0f * ((float)(part) / (float)(whole)))

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::printStatisticCapture(StatisticsCapture *capture) {
    int frameCount;
    int internalFrames;
    int vsyncs;
    int vertices;
    int polygons;
    float strip;
    float vu1Time;
    float gifTime;
    float totalTime;
    float dmaCount;
    float listedVertices;
    float listedPolygons;
    int fastPath;
    int litPath;
    int fastLitPath;
    int vu0Blend;
    int vu1Blend;
    int multipass;
    float ratio;
    int programSize;
    int heapSize;
    int stackSize;
    int stateCount;
    int validations;
    int path;
    int prePath;
    int lighting;
    int giftag;
    int state;
    int blending;
    int gsRegister;
    int memoryLayout;
    int multipassState;
    int lightingState;
    int material;
    int materialMode;
    int light;
    int lightState;
    int byGlobalColor;
    int byPrimitive;

    {
        int text = (int)capture->name->_buffer;
        if (text == 0) text = (int)g_stringObjEmptyText;
        REPORT(("\nCapture report for %d (%s)\n--------------------------------\n", capture->index, text))
    }
    frameCount = capture->frameCount;
    internalFrames = (int)(capture->end.framesTimed - capture->start.framesTimed);
    vsyncs = (int)(capture->end.vsyncs - capture->start.vsyncs);
    REPORT(("Frame Count : %d (internal frame count %d)\n", frameCount, internalFrames))
    REPORT(("Frame Rate : %2.02f ( vsync %d approx.)\n", (double)(60.0f * (float)internalFrames / (float)vsyncs), vsyncs))
    REPORT(("\n"))
    vertices = PER_FRAME(vertices);
    polygons = PER_FRAME(primitives);
    if (polygons == 0) polygons = 1;
    strip = (float)vertices / (float)polygons;
    if (vertices == 0) vertices = 1;
    REPORT(("1. Geometry\n"))
    REPORT(("   Average Polygon Count %d\n", polygons))
    REPORT(("   Average Vertex Count %d\n", vertices))
    REPORT(("   Strip Coefficient %2.04f %%", (double)strip))
    if (strip >= 2.9f) {
        REPORT(("(%s)\n", "Extremely poor strip efficiency"))
    } else if (strip >= 2.3f) {
        REPORT(("(%s)\n", "Bad strip efficiency"))
    } else if (strip >= 1.5f) {
        REPORT(("(%s)\n", "Average strip efficiency"))
    } else {
        REPORT(("(%s)\n", "Good strip efficiency"))
    }
    REPORT(("\n"))
    vu1Time = DMA_MS(vif1DmaTime);
    gifTime = DMA_MS(gifDmaTime);
    totalTime = DMA_MS(dmaOverlapTime);
    dmaCount = __floatdisf(capture->end.vif1DmaCount - capture->start.vif1DmaCount) / (float)frameCount;
    REPORT(("2. DMAs\n"))
    REPORT(("   Average VU1 Dma time %2.04f ms\n", (double)vu1Time))
    REPORT(("   Average VU1 Dma count %f \n", (double)dmaCount))
    REPORT(("   Average GIF Dma time %2.04f ms", (double)gifTime))
    if (gifTime <= 0.000001f) {
        REPORT(("(%s)\n", "No texture is being paged"))
    } else {
        REPORT(("(%s)\n", "Texture is being paged"))
        REPORT(("   Average GIF Dma count %f \n", (double)dmaCount))
    }
    REPORT(("   Average VU1+GIF Dma time %2.04f ms\n", (double)totalTime))
    REPORT(("\n"))
    listedVertices = PERCENT(PER_FRAME(displayListVertices), vertices);
    listedPolygons = PERCENT(PER_FRAME(displayListPrimitives), polygons);
    REPORT(("3. percentage render list-ed %0.02f %%(based on vertices)\n", (double)listedVertices))
    REPORT(("   percentage render list-ed %0.02f %%(based on polys)\n", (double)listedPolygons))
    if (listedVertices > 70.0f) {
        REPORT(("   %s\n", "Good use of render lists."))
    } else if (listedVertices > 40.0f) {
        REPORT(("   %s\n", "Use more render list for your geometry."))
    } else {
        REPORT(("   %s\n", "You need to use render list for your geometry."))
    }
    REPORT(("\n"))
    fastPath = PER_FRAME(fastPathVertices);
    litPath = PER_FRAME(litPathVertices);
    fastLitPath = PER_FRAME(fastLitPathVertices);
    vu0Blend = PER_FRAME(vu0BlendVertices);
    vu1Blend = PER_FRAME(vu1BlendVertices);
    multipass = PER_FRAME(vu1MultiPassVertices);
    REPORT(("4. Path usage\n"))
    REPORT(("   Fast path percentage %0.02f %%( vertex count %d )\n", (double)PERCENT(fastPath, vertices), fastPath))
    REPORT(("   Lit path percentage %0.02f %%( vertex count %d )\n", (double)PERCENT(litPath, vertices), litPath))
    REPORT(("   Fast lit path percentage %0.02f %%( vertex count %d )\n", (double)PERCENT(fastLitPath, vertices), fastLitPath))
    REPORT(("   VU0 vertex blending percentage %0.02f %%( vertex count %d )\n", (double)PERCENT(vu0Blend, vertices), vu0Blend))
    REPORT(("   VU1 vertex blending percentage %0.02f %%( vertex count %d )\n", (double)PERCENT(vu1Blend, vertices), vu1Blend))
    REPORT(("   VU1 MultiPass percentage %0.02f %%( vertex count %d )\n", (double)PERCENT(multipass, vertices), multipass))
    if (vu0Blend + vu1Blend != 0) {
        ratio = PERCENT(vu0Blend, vu0Blend + vu1Blend);
        REPORT(("   VU0 / VU1 percentage %0.02f %%", (double)ratio))
        if (ratio < 50.0f) {
            REPORT(("(Vertex blending runs more on VU1 than VU0)\n"))
        } else {
            REPORT(("(Vertex blending runs more on VU0 than VU1)\n"))
        }
    }
    if (litPath != 0) {
        ratio = PERCENT(fastLitPath, litPath);
        REPORT(("   Fast / Lit percentage %0.02f %%", (double)ratio))
        if (ratio < 50.0f) {
            REPORT(("(Lighting is run mostly in slow mode)\n"))
        } else {
            REPORT(("(Lighting is run mostly in fast mode)\n"))
        }
    }
    REPORT(("\n"))
    struct mallinfo mi = mallinfo();
    heapSize = (int)_heap_size;
    programSize = (int)_end;
    stackSize = (int)_stack_size;
    if (heapSize == -1) {
        int used = mi.uordblks + (programSize + stackSize);
        int probeSize = 0x2000400 - used;
        if (used <= 0) {
            heapSize = 0x8000000;
        } else {
            void *probe = Memory_SystemAllocate(probeSize);
            if (probe == 0) {
                heapSize = 0x2000000;
            } else {
                heapSize = 0x8000000;
                Memory_SystemFree(probe);
            }
        }
    }
    heapSize = heapSize - programSize - stackSize;
    REPORT(("5. Memory usage\n"))
    REPORT(("   Program size %.2f Mb\n", (double)((float)programSize * (1.0f / 1048576.0f))))
    REPORT(("   Stack size %.2f Mb\n", (double)((float)stackSize * (1.0f / 1048576.0f))))
    REPORT(("   Heap size %.2f Mb\n", (double)((float)heapSize * (1.0f / 1048576.0f))))
    REPORT(("   Total size %.0f Mb\n", (double)((float)(heapSize + (programSize + stackSize)) * (1.0f / 1048576.0f))))
    REPORT(("   Heap used %.0f bytes (%.0f bytes)\n", (double)(float)mi.uordblks, (double)(float)mi.arena))
    REPORT(("   Heap available %.0f bytes\n", (double)(float)(heapSize - mi.uordblks)))
    REPORT(("\n"))
    stateCount = PER_FRAME(capabilityChanges);
    validations = PER_FRAME(stateSends);
    path = PER_FRAME(functionTablesSent);
    prePath = PER_FRAME(lightingFunctionsSent);
    lighting = PER_FRAME(lightsSent);
    giftag = PER_FRAME(gifTagsSent);
    state = PER_FRAME(vertexFormatsSent);
    blending = PER_FRAME(blendMatricesSent);
    gsRegister = PER_FRAME(gsRegistersSent);
    memoryLayout = PER_FRAME(vuBufferLayoutsSent);
    multipassState = PER_FRAME(passSetupsSent);
    lightingState = PER_FRAME(lightingSwitches);
    material = PER_FRAME(materialSets);
    materialMode = PER_FRAME(lightingModeSets);
    light = PER_FRAME(lightSets);
    lightState = PER_FRAME(lightSwitches);
    byGlobalColor = PER_FRAME(colourModeChanges);
    byPrimitive = PER_FRAME(primitiveChanges);
    REPORT(("6. State management\n"))
    REPORT(("   Average vertex per state change %.04f (count %d)\n", (double)((float)vertices / (float)stateCount), stateCount))
    REPORT(("   State validation per frame %d\n", validations))
    if (validations != 0) {
        REPORT(("      Path         %d (%3.1f %%)\n", path, (double)PERCENT(path, validations)))
        REPORT(("         By global color       %d\n", byGlobalColor))
        REPORT(("         By changing primitive %d\n", byPrimitive))
        REPORT(("      PrePath      %d (%3.1f %%)\n", prePath, (double)PERCENT(prePath, validations)))
        REPORT(("      Giftag       %d (%3.1f %%)\n", giftag, (double)PERCENT(giftag, validations)))
        REPORT(("      State        %d (%3.1f %%)\n", state, (double)PERCENT(state, validations)))
        REPORT(("      Blending     %d (%3.1f %%)\n", blending, (double)PERCENT(blending, validations)))
        REPORT(("      GSRegister   %d (%3.1f %%)\n", gsRegister, (double)PERCENT(gsRegister, validations)))
        REPORT(("      MemoryLayout %d (%3.1f %%)\n", memoryLayout, (double)PERCENT(memoryLayout, validations)))
        REPORT(("      Multipass    %d (%3.1f %%)\n", multipassState, (double)PERCENT(multipassState, validations)))
        REPORT(("      Lighting     %d (%3.1f %%)\n", lighting, (double)PERCENT(lighting, validations)))
        REPORT(("         Lighting State %d\n", lightingState))
        REPORT(("         Material       %d\n", material))
        REPORT(("         MaterialMode   %d\n", materialMode))
        REPORT(("         Light          %d\n", light))
        REPORT(("         Light State    %d\n", lightState))
    }
    REPORT(("\n"))
    REPORT(("7. Internal struct size\n"))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_CLUT_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_IMAGE)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMAPREDICATE_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_PREDICATE)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMACOMPLETION_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_COMPLETION)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_FINISH_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_FINISH)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_TEXTURE_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_TEXTURE)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF0_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF0)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF1_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF1)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMABUFFER_GIF_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_BUFFER_GIF)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF0_SIZE_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF0_SIZE)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMABUFFER_VIF1_SIZE_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_BUFFER_VIF1_SIZE)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_DMABUFFER_GIF_SIZE_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DMA_BUFFER_GIF_SIZE)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_STATE_CACHE_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_STATE_CACHE)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_MULTIPASS_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_MULTIPASS)))
    REPORT(("   IG_GFX_INTERNAL_STRUCT_RENDERLIST_PSX2 %d\n", p2GetPoolAllocated(P2_POOL_DISPLAY_LIST)))
    REPORT(("\n"))
}
}
}

#undef REPORT
#undef PER_FRAME
#undef DMA_MS
#undef PERCENT

namespace Gap {
namespace Gfx {

/* Reads the registry's STATISTICS_CAPTURE_<n> sections (n from 0 while a section exists) into the context's list of
 * captures, newest first. */
void igPsx2VisualContext::loadStatisticCaptures() {
    ::igRegistry *registry;
    int index;
    int section;
    StatisticsCapture *capture;
    int a1;
    igSmartPointer<igStringObj> sectionName((igStringObj *)igStringObj_Create((int)this->getStatisticsMemoryPool()));
    igSmartPointer<igStringObj> indexText((igStringObj *)igStringObj_Create((int)this->getStatisticsMemoryPool()));
    registry = g_objectSystem->configRegistry;
    index = 0;
    igStringObj_Set(sectionName, "STATISTICS_CAPTURE_");
    igStringObj_SetInt((int)indexText.p, 0, "%d");
    { int y = indexText->_length; int x = sectionName->_length;
    a1 = indexText->_buffer;
    if (a1 == 0) a1 = (int)g_stringObjEmptyText;
    igStringObj_Insert(sectionName, (char *)a1, x, y); }
    while ((section = ((Gap::Core::igRegistry *)registry)->findSection((char *)(sectionName->_buffer == 0 ? (int)g_stringObjEmptyText : sectionName->_buffer), 0)) != -1) {
        capture = (StatisticsCapture *)((igMemoryPoolView *)this->getStatisticsMemoryPool())->malloc(sizeof(StatisticsCapture));
        if (capture == 0) break;
        capture->active = 1;
        capture->index = index;
        igGetRegistryValue_Int(registry, section, "numCapture", &capture->frameCount, 1, 0);
        igGetRegistryValue_Int(registry, section, "startCapture", &capture->startCapture, -1 - capture->frameCount, 0);
        capture->name = (igStringObj *)igStringObj_Create((int)this->getStatisticsMemoryPool());
        igGetRegistryValue_StringObj(registry, section, "stringCapture", &capture->name, "", 0);
        index += 1;
        capture->next = (StatisticsCapture *)_statisticCaptures;
        _statisticCaptures = (int)capture;
        igStringObj_SetInt((int)indexText.p, index, "%d");
        igStringObj_Set(sectionName, "STATISTICS_CAPTURE_");
        { int y = indexText->_length; int x = sectionName->_length;
        a1 = indexText->_buffer;
        if (a1 == 0) a1 = (int)g_stringObjEmptyText;
        igStringObj_Insert(sectionName, (char *)a1, x, y); }
    }
}
}
}
