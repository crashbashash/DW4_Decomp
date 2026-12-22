namespace Gap {
namespace Sg {

int igSkin::traverse(igTraversal *traversal)
{
    int result = 0;

    if (_skinnedGraph != 0) {
        result = ((Gap::Sg::igTraversal *)traversal)->dispatch((Gap::Core::igObject *)_skinnedGraph);
    }
    return result;
}
}
}

igSmartPointer<igObject> *igSmartPointer_igModelViewMatrixBoneSelect_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

igSmartPointer<igObject> *igSmartPointer_igAttrSet_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

igSmartPointer<igObject> *igSmartPointer_igCommonTraversal_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}
