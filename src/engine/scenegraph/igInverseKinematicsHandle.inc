Gap::Sg::igJoint *igInverseKinematicsHandle_GetJoint(Gap::Sg::igInverseKinematicsHandle *handle, int index) {
    return (Gap::Sg::igJoint *)handle->_joints->get(index);
}
