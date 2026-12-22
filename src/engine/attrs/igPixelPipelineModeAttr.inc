namespace Gap {
namespace Attrs {

void igPixelPipelineModeAttr::apply(igVisualContext *vc)
{
    APPLY_TO_VC(vc, setPixelPipelineMode(_pipelineMode));
}

void igPixelPipelineModeAttr::synchronizeDefault(igVisualContext *vc)
{
    _pipelineMode = vc->getPixelPipelineMode();
}
}
}

