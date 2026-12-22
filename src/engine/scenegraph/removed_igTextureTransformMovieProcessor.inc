/* See removed.inc. The original has the destructor of a pointer to an igTextureMatrixAttr behind igTransform, where this class
 * stands in the GameCube version. */
namespace Gap {
namespace Sg {

/* The two fields are the GameCube version's, and the trace is theirs. */
class igTextureTransformMovieProcessor : public igShaderProcessor {
public:
    IG_OBJECT_DEFINE(igTextureTransformMovieProcessor)
    char _unknown8[16];
    igSmartPointer<igTextureMatrixAttr> _currentTextureMatrix;                 /* +24 */
    igSmartPointer<igTextureMatrixAttr> _nextTextureMatrix;                    /* +28 */
};

void *igTextureTransformMovieProcessor::retrieveVTablePointer()
{
    igTextureTransformMovieProcessor temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igTextureTransformMovieProcessor::arkRegisterInternal()
{
    _libIGSg_Init();
    return igArkRegister(false, &_Meta, igShaderProcessor::arkRegisterInternal, igShaderProcessor::getClassMeta, getClassMetaSafe,
                         "igTextureTransformMovieProcessor", sizeof(igTextureTransformMovieProcessor), retrieveVTablePointer, 0, 0, 0);
}
}
}
