namespace Gap {
namespace Sg {

igJoint *igInverseKinematicsHandle::getJoint(int index) const {
    return (igJoint *)_ikChain->get(index);
}
}
}
