#ifndef DW4_DATA_PUMP_LIBRARY_H
#define DW4_DATA_PUMP_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/datapump/igDataPumpInfo.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/datapump/igNonRefCountedObjectStack.h"
#include "dw4/datapump/igRandomNumber.h"


class igMemoryPoolView;
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igUnsignedIntArrayMetaField.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igMetaField.h"
extern "C" char text_value[];

#include "dw4/core/igMetaObject.h"
#include "dw4/core/igRegistry.h"
extern "C" void DataPumpLibrary_MarkRegistered(void);
#include "dw4/core/igMemoryPoolContext.h"
struct Obj { int *vt; char pad[28]; };
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igLongMetaField.h"
class DW4VC_84_1 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual int vX(int); };
struct Obj_1e45e0 { int *vt; char pad[2508]; };
struct F { char pad[52]; int f52; };
#include "dw4/core/igObjectList.h"
struct Obj_1e4ce0 { int *vt; char pad[76]; };
#include "dw4/maths/igMatrix44f.h"
struct Obj_1e4e80 { int *vt; char pad[12]; };
struct Obj_1e5010 { int *vt; char pad[12]; };
struct T { int word0; int references; };
struct Obj_1e51f0 {
    int *vt; int w0[1]; T *ref; int w1[1]; 
    inline void release() {
        T **self = &ref;
        if (self) {
            T *object = *self;
            if (object) {
                --object->references;
                if (((unsigned long long)(long long)object->references & 0x7fffffULL) == 0)
                    igObject_Destroy((igObject *)object);
            }
        }
    }
};
#include "dw4/core/StringPool.h"
#include "dw4/core/igNamedObject.h"
struct Obj_1e5730 {
    int *vt; int w0; int *r1; int w2; int w3; T *r4; int w5; int w6;
    inline void rel1() {
        int **self = &r1;
        if (self) {
            int *p = *self;
            if (p) {
                int *a1 = p - 2;
                int v0 = p[-1] - 1;
                p[-1] = v0;
                if (v0 == 0)
                    StringChunk_ReleaseHeader((StringChunk *)(*a1), (StringTokenHeader *)a1);
            }
        }
    }
    inline void rel4() {
        T **self = &r4;
        if (self) {
            T *object = *self;
            if (object) {
                --object->references;
                if (((unsigned long long)(long long)object->references & 0x7fffffULL) == 0)
                    igObject_Destroy((igObject *)object);
            }
        }
    }
};
#include "dw4/core/igInfo.h"
struct Obj_1e59e0 { int *vt; int w1; int w2; int w3; int w4; int w5; int w6; int w7; };
struct O { int *vt; char post[12]; };
extern "C" void igCompressVec3fListRange(Gap::Math::igVec3fList *list, unsigned short *quantized, float minimum, float range);

#include "dw4/datapump/igDataPump.h"
struct Value : public igVirtualObject { virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual int type(); int offset; };
struct Source { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual Value *value(); virtual void select(long long time); };
struct Sink { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual int type(); virtual void d21(); virtual void write(int, int); };
struct FieldDesc { int w0; int w4; int offset; };
struct ValueBinding { char pad[8]; int key; Sink *sink; char pad2[8]; Source *source; };
typedef void (*Notify)(int);
#include "dw4/datapump/igDataPumpManager.h"
#include "dw4/datapump/igMatrixStack.h"
#include "dw4/datapump/igRandomNumberDispatchView.h"
#include <stdio.h>
#include "dw4/datapump/igRegistryValue.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igStringObj.h"
#include "dw4/support/softfloat.h"
#include "dw4/datapump/igMatrixObject.h"
#include "dw4/datapump/igBoolObject.h"
#include "dw4/datapump/igFloatObject.h"
#include "dw4/datapump/igIntObject.h"
#include "dw4/datapump/igCompressVec.h"

struct Tag { };
/* igStringObj as the two vector formatters hold it: each smart-pointer instance emits its own destructor. */
struct FormattedObject : public igObject { int buffer; };
struct QuadNamed : public igObject { int name; };

extern "C" void igCompressVec4fListRange(Gap::Math::igQuaternionfList *list, short *quantized, float minimum, float range);

#endif
