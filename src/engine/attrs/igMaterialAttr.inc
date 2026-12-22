namespace Gap {
namespace Attrs {

void igMaterialAttr::setShininess(float sh)
{
    _shininess = sh;
}

/* The four colours of the material. Each component is brought into the range from 0 to 1. */

void igMaterialAttr::setDiffuse(const igVec4f &d)
{
    _diffuse = d;
    _diffuse.makeMax(g_vec4Zero);
    _diffuse.makeMin(g_vec4One);
}

void igMaterialAttr::setSpecular(const igVec4f &s)
{
    _specular = s;
    _specular.makeMax(g_vec4Zero);
    _specular.makeMin(g_vec4One);
}

void igMaterialAttr::setAmbient(const igVec4f &a)
{
    _ambient = a;
    _ambient.makeMax(g_vec4Zero);
    _ambient.makeMin(g_vec4One);
}

void igMaterialAttr::setEmissive(const igVec4f &e)
{
    _emission = e;
    _emission.makeMax(g_vec4Zero);
    _emission.makeMin(g_vec4One);
}

void igMaterialAttr::apply(igVisualContext *rc)
{
    APPLY_TO_VC(rc, setMaterial(_ambient, _diffuse, _specular, _emission, _shininess));
}

void igMaterialAttr::synchronizeDefault(igVisualContext *vc)
{
    igVec4f color;

    vc->getMaterialAmbient(color);
    setAmbient(color);
    vc->getMaterialDiffuse(color);
    setDiffuse(color);
    vc->getMaterialSpecular(color);
    setSpecular(color);
    vc->getMaterialEmissive(color);
    setEmissive(color);
    setShininess(vc->getMaterialShininess());
}
}
}
