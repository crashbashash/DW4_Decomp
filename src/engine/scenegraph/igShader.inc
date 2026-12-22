namespace Gap {
namespace Sg {

igAttr *igShader::getAttr(int pass, int index)
{
    return _attrLists->get(pass)->get(index);
}

const igMatrix44f *igShader::getMatrix(int pass)
{
    return &_transformList->get(pass);
}

igModelViewMatrixAttr *igShader::getModelViewMatrix(int pass)
{
    return _mvmList->get(pass);
}

bool igShader::getPassState(int pass) const
{
    return _passMask->isOn(pass);
}
}
}
