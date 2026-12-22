igVertexFormat igVertexFormat::operator&(const igVertexFormat &vertexFormat) const
{
    igVertexFormat result;
    result._flags = _flags & vertexFormat._flags;
    unsigned char textureCoords = getTextureCoordCount() < vertexFormat.getTextureCoordCount() ? getTextureCoordCount() : vertexFormat.getTextureCoordCount();
    unsigned char weights = getBlendWeightCount() < vertexFormat.getBlendWeightCount() ? getBlendWeightCount() : vertexFormat.getBlendWeightCount();
    unsigned char indices = getBlendIndexCount() < vertexFormat.getBlendIndexCount() ? getBlendIndexCount() : vertexFormat.getBlendIndexCount();
    result.setTextureCoordCount(textureCoords);
    result.setBlendWeightCount(weights);
    result.setBlendIndexCount(indices);
    return result;
}
