/* The Viewer library's copies of inline functions that retail keeps with an exception record: four smart-pointer destructors
 * and igInfoManager's constructor. They are written out because the units that compile them are built without exceptions
 * and write no such record, and MWCC's `template class` does not write inline members. The four smart-pointer constructors
 * beside them have no record and come from ViewerRegistration.cpp. */
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/insight/igInfoManager.h"
#include "dw4/viewer/ViewerInlineCopies.h"

extern "C" {

igSmartPointer<igObject> *igSmartPointer_igViewerGuiFactory_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

igSmartPointer<igObject> *igSmartPointer_igRadioGroup_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

igSmartPointer<igObject> *igSmartPointer_igViewerSceneInfoManager_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

igSmartPointer<igObject> *igSmartPointer_igStatisticsItem_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

igInfoManager *igInfoManager_Construct(igInfoManager *self) {
    igObject_InitHeader(self);
    *(int **)self = g_igNamedObject_vtable;
    self->_name.p = 0;
    *(int **)self = g_igInfoManager_vtable;
    return self;
}

}
