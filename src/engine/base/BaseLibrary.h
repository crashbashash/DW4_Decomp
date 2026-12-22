#ifndef DW4_BASE_LIBRARY_H
#define DW4_BASE_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/support/typecast.h"
#include "dw4/core/igTDataList.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igResult.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igCharMetaField.h"
#include "dw4/core/igCompoundMetaField.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igDoubleMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIGBFile.h"
#include "dw4/core/igInfo.h"
#include "dw4/core/igInfoList.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/core/igMetaObjectListList.h"
#include "dw4/core/igObjectListList.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igRegistry.h"
#include "dw4/core/igShortMetaField.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igStringRefList.h"
#include "dw4/core/igStringRefListList.h"
#include "dw4/core/igUnsignedCharMetaField.h"
#include "dw4/core/igUnsignedIntMetaField.h"
#include "dw4/core/igUnsignedLongMetaField.h"
#include "dw4/core/igUnsignedShortMetaField.h"
#include "dw4/maths/igVec2fMetaField.h"
#include "dw4/maths/igVec3fMetaField.h"
#include "dw4/maths/igVec4fMetaField.h"
#include "dw4/maths/igVec4ucMetaField.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igMatrix44d.h"
#include "dw4/scenegraph/igTransform.h"
#include "dw4/scenegraph/igSceneInfo.h"
#include "dw4/scenegraph/igAnimationDatabase.h"
#include "dw4/scenegraph/igSegment.h"
#include "dw4/support/ClassRegistration.h"
#include <stdio.h>
#include "dw4/support/emptyString.h"
#include "dw4/core/igStringRef.h"
#include "dw4/support/list-services.h"
#include "dw4/base/igOptBase.h"
#include "dw4/scenegraph/igNonRefCountedNodeList.h"
#include "dw4/base/igIterateGraph.h"

typedef void (*igMetaObjectCallback)();

extern int DAT_0052bea0[4];
extern int DAT_00560f60[4];
extern int DAT_00560f68[4];
extern int DAT_00560f80[4];
extern int DAT_00560f98[4];
extern int DAT_00561010[4];

extern "C" {

int FUN_002fdef0(int, int);
}

#include "dw4/base/igOptBase.h"
#include "dw4/attrs/igObjectList.h"
struct Obj { int *vt; char pad[28]; };
struct Obj_2 { int *vt; int w1; int w2; int w3; int w4; int w5; int w6; int w7; int w8; int w9; int w10; int w11; };
struct Obj_3 { int *vt; char pad[4]; };
struct Ref { int pad; union { int w; struct { unsigned cnt:23; unsigned f:9; } b; } u; };
struct W { int *vt; int f[11]; };
typedef struct { int *vt; int pad[7]; } Obj_4;
union U_2 { int vt; int w[12]; void *p[12]; char b[48]; };
typedef struct S_ref { char pad4[4]; int f4; } S_ref;
union U_3 { int vt; char b[48]; };
struct S_temp_a0 { char pad4[4]; int f4; };
struct Obj_5 { int *vt; int w1; int w2; int w3; int w4; int w5; int w6; int w7; int w8; int w9; int w10; int w11; };
struct T_2 { int w0; int refs; };
struct T_3 { int word0; int references; };
struct Obj_6 {
    int *vt; char p4[8]; T_3 *m12; T_3 *m16; char tail[12]; 
    inline void rel12() {
        T_3 **self = &m12;
        if (self) {
            T_3 *object = *self;
            if (object) {
                --object->references;
                if (((unsigned long long)(long long)object->references & 0x7fffffULL) == 0)
                    igObject_Destroy((igObject *)object);
            }
        }
    }
    inline void rel16() {
        T_3 **self = &m16;
        if (self) {
            T_3 *object = *self;
            if (object) {
                --object->references;
                if (((unsigned long long)(long long)object->references & 0x7fffffULL) == 0)
                    igObject_Destroy((igObject *)object);
            }
        }
    }
};
union U_4 { int vt; char b[16]; };
struct F { int *vt; int pad[1]; int *ref; int pad2[1]; };
struct Obj_7 { int *vt; int w1; int w2; int w3; int w4; int w5; int w6; int w7; int w8; int w9; int w10; int w11; int w12; int w13; int w14; int w15; };
typedef struct ObjectRefTarget { int word0; int references; } ObjectRefTarget;
typedef struct ObjectRefWord { ObjectRefTarget *value; } ObjectRefWord;
class DW4VC_84_1 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual int vX(int); };
struct S_obj { char pad4[4]; int f4; char pad8[20]; int f28; char pad32[24]; int f56; int f60; };
union U_5 { int vt; char b[64]; };
struct Obj_8 { int *vt; int w[7]; };
struct R { int vt; unsigned int rc; };
class DW4VC_108 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual int vX(int, char *); };
class igInterfaceView {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21();
    virtual void vfunc_22();
    unsigned int _refCount;
    char _pad8[20];
    igInterfaceView *_logInterface;
};
typedef struct R_2 { int w0; int refs; } R_2;
typedef struct S_2 { R_2 *a; R_2 *b; R_2 *c; } S_2;
struct Obj_9 { int w0; unsigned refs; };
template <class T> struct igSmartPointer_2 {
    T *p;
    ~igSmartPointer_2() {
        T *q = p;
        if (q != 0) {
            q->refs = q->refs - 1;
            if ((q->refs & 0x7fffff) == 0) igObject_Destroy((igObject *)q);
        }
    }
    void operator=(T *n) {
        T *q = p;
        if (q != 0) {
            q->refs = q->refs - 1;
            if ((q->refs & 0x7fffff) == 0) igObject_Destroy((igObject *)q);
        }
        p = n;
    }
};
struct S_3 {
    igSmartPointer_2<Obj_9> a; igSmartPointer_2<Obj_9> b; igSmartPointer_2<Obj_9> c;
};
struct R_3 { int a, b, c, d; };
struct RecoveryString {
    void *p;
    RecoveryString() {}
    RecoveryString(void *token) : p(token) {}
    ~RecoveryString() { if (p != 0) { int *t = (int *)((char *)p - 8); int v = *(int *)((char *)p - 4) - 1; *(int *)((char *)p - 4) = v; if (v == 0) StringChunk_ReleaseHeader((StringChunk *)*t, (StringTokenHeader *)t); } }
};
class Obj_10 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual R_3 vf(RecoveryString *, int); };
struct L { char p[8]; int n; };
struct UIntList { char pad[8]; int count; int cap; unsigned int *data; };
struct IntList { char pad[8]; int count; int cap; int *data; };
struct IntListList { char pad[8]; int count; int cap; IntList **data; };
struct NameTableList { char pad[8]; int count; int cap; L **data; };
struct ItemRegistry { char pad[36]; UIntList *kinds; IntListList *items; NameTableList *names; int typeCount; };
struct InterfaceItem : public igObject { };
struct StringRef {
    char *s;
    StringRef(const StringRef &other) : s(other.s) {
        if (s != 0) {
            *(int *)(s - 4) = *(int *)(s - 4) + 1;
        }
    }
    ~StringRef() {
        if (s != 0) {
            int *header = (int *)(s - 8);
            if (--header[1] == 0) {
                StringChunk_ReleaseHeader((StringChunk *)header[0], (StringTokenHeader *)header);
            }
        }
    }
};
typedef struct Iterator : public igObject { } Iterator;
struct StringRef_2 {
    int *p;
    StringRef_2(const StringRef_2 &other) : p(other.p) { if (p != 0) { p[-1] = p[-1] + 1; } }
    ~StringRef_2() {
        if (p != 0) {
            int *header = p - 2;
            int count = p[-1] - 1;
            p[-1] = count;
            if (count == 0) { StringChunk_ReleaseHeader((StringChunk *)*header, (StringTokenHeader *)header); }
        }
    }
};
struct IteratorType {};
class ItemInterface { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void vX(const StringRef_2 &, int, int); virtual void vfunc_28(const StringRef_2 &, int, int); };
/* An igItemBase instance as igItemInterface_UpdateItemList queries it: slot 29 the item kind, slots 30 and 31 two
 * flags, slot 32 the item name. */
class igItemBaseDispatchView : public igVirtualObject { public: virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28();
    virtual int vfunc_29(); virtual unsigned char vfunc_30(); virtual unsigned char vfunc_31(); virtual StringRef_2 vfunc_32(); };
typedef struct S1 { char pad4[4]; int f4; } S1;
typedef struct S0 { char pad8[8]; int f8; int fC; } S0;
struct S22 { int a0, a1, b, c; };
struct S22a9d0 { char pad[12]; int f; };
struct A { char pad[8]; int *arr; int cnt; };
struct B { char pad[8]; int p; int idx; };
struct S_4 { char pad[12]; int x; };
typedef struct { char pad[8]; int cnt; int cap; int *data; } L_2;
typedef struct { char pad[12]; L_2 *l12; L_2 *l16; } T_4;
struct TransformObjectList { char pad[8]; int n; int pad2; int **data; };
struct Rc : public igObject { };
class Lock : public igVirtualObject { public: virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual int tryLock(int); };
struct LockRef {
    Lock *p;
    LockRef() {}
    void attach(Lock *lock) {
        p = lock;
        if (p != 0) {
            p->_refCount = p->_refCount + 1;
        }
    }
    ~LockRef() {
        Lock *lock = get();
        if (lock != 0) {
            lock->_refCount = lock->_refCount - 1;
            if ((lock->_refCount & 0x7FFFFF) == 0) {
                igObject_Destroy(lock);
            }
        }
    }
    Lock *get() const { return p; }
};
struct Tag { };
class DW4VC_132_1 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual int vX(int); };
struct T_5 : public igObject { };
struct Item { char p[12]; T_5 *held; };
struct Lst { char p[8]; int count; char q[4]; Item **data; };
struct Own { char p[28]; Lst *f28; };
class V {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14();
    virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24();
    virtual void d25();
    virtual bool v26(igSmartPointer<T_5> &);
    virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30();
    virtual int v31(T_5 *);
};
struct RT { int word0; int references;
    static void rel(RT *o) {
        if (o) {
            --o->references;
            if (((unsigned long long)(long long)o->references & 0x7fffffULL) == 0) igObject_Destroy((igObject *)o);
        }
    }
};
class C132 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual int vX(RT *); };
class C112 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual bool vX(RT **); };
struct Arg0 { char pad[20]; RT *ref; };
struct Rc_2 : public igObject { int f8; };
struct Ent { char pad[12]; char *name; };
struct Lst_2 { char pad[8]; Ent **arr; unsigned int count; };
struct Obj_11 { char pad[40]; Lst_2 *lst; };
class A_2 { public: virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15(); virtual void p16(); virtual void p17(); virtual void p18(); virtual void p19(); virtual Obj_11 *getObj(); };
class B_2 { public: virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15(); virtual void p16(); virtual void p17(); virtual void p18(); virtual void p19(); virtual void p20(); virtual void put(const char *format, ...); };
extern "C" int igOptBase_ConfigureField(igRegistry *registry, B_2 *log, igStringObj *key, int section, igMetaField *field, void *object);
struct RecoveryString_2 {
    int *p;
    RecoveryString_2() : p(0) {}
    ~RecoveryString_2() {
        int *q = p;
        if (q != 0) {
            int *t = (int *)((char *)q - 8);
            int v = t[1] - 1;
            t[1] = v;
            if (v == 0) StringChunk_ReleaseHeader((StringChunk *)*t, (StringTokenHeader *)t);
        }
    }
};
struct List { char pad[8]; int count; int pad2; int **data; };
typedef struct Q { char pad[8]; int f8; } Q;
struct O_2 {
    char pad[8]; int f8;
    static inline O_2 *Cast(O_2 *p) {
        if (p != 0 && ((Gap::Core::igObject *)p)->isOfType(g_igMatrix44fMetaField_metaObject) != 0) {
            return p;
        }
        return 0;
    }
};
struct M { char pad[8]; int f8; };
struct S_a { char pad0[8]; int f8; };
struct K { 
  S_a *Cast(void *p) {
    if (p != 0 && ((Gap::Core::igObject *)p)->isOfType(g_igDoubleMetaField_metaObject) != 0) { return (S_a *)p; }
    return 0;
  }
};
typedef struct S_5 { char pad8[8]; int f8; int fC; int f10; } S_5;
typedef struct S_6 { char pad8[8]; int f8; int fC; unsigned int f10; } S_6;

extern "C" {
void BaseLibrary_MarkRegistered(void);
igMetaObject *FUN_00225a30(void);
void FUN_002280a0(void);
int *FUN_00229260(int *p);
void **FUN_00229460(void **arg0, short arg1);
int FUN_00229700(int a0, int a1);
S_2 *FUN_00229710(S_2 *arg0);
S_3 *FUN_002297f0(S_3 *s, short flag);
void FUN_00229980(void);
int FUN_00229e20(struct L *arg0, int *arg1);
int FUN_00229f70(int *arg0, int *arg1);
int FUN_00229f90(int *arg0, int *arg1);
int FUN_0022a030(int *p);
int FUN_0022a740(int arg0, void **arg1);
void FUN_0022a8d0(S0 *arg0, S1 *arg1);
int FUN_0022a950(struct S22 *arg0);
int FUN_0022a9b0(struct S22a9d0 *arg0);
int FUN_0022a9d0(struct S22a9d0 *arg0);
void FUN_0022a9e0(S0 *arg0, S1 *arg1);
int FUN_0022aa60(struct B *arg0);
void FUN_0022aab0(struct S_4 *arg0);
void FUN_0022b470(int arg0, int arg1);
void FUN_0022b610(B_2 *log, int root);
bool FUN_0022b820(int arg0, int arg1);
void FUN_0022b8a0(void **arg0, void *arg1);
bool FUN_0022b910(Own *arg0, V *arg1);
bool FUN_0022bac0(void *arg0, void *arg1);
igMetaObject *igMetaObject_GetMeta(void);
void igInterfaced_CopyField(int *result, igMetaField *sourceField, const char *source, igMetaField *destField, char *dest);
int igOptBase_ConfigureFields(A_2 *arg0, int arg1, B_2 *arg2, int arg3);
igMetaObject *FUN_0022ca10(void);
int FUN_0022cb80(List *arg0, int **arg1);
int igInterfaced_CopyVec4ucField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyVec4fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyVec4dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyVec3ucField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyVec3fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyVec3dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyVec2fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyVec2dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyMatrix44fField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyMatrix44dField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyUnsignedShortField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyUnsignedLongField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyUnsignedIntField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyUnsignedCharField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyStringField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyShortField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyRawRefField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyObjectRefField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyMemoryRefField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyLongField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyIntField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyFloatField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyEnumField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyDoubleField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyCharField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
int igInterfaced_CopyBoolField(igMetaField *sourceField, const char *source, igMetaField *destField, char *dest, int);
}

static inline Iterator *makeIterator(IteratorType) { return (Iterator *)Gap::Opt::igIterateDerived::_instantiateFromPool(0); }
static inline int cnt_of(const L_2 *list) { return list->cnt; }
static inline Rc *createIterator() {
    Tag tag = Tag();
    return (Rc *)Gap::Opt::igIterateDerived::_instantiateFromPool(0);
}
static inline void storeHeld(Lst *list, int index, const igSmartPointer<T_5> &value) {
    T_5 *held = value.p;
    Item *it = list->data[index];
    T_5 *old;
    if (held) ++held->_refCount;
    old = it->held;
    if (old) {
        --old->_refCount;
        if ((old->_refCount & 0x7FFFFF) == 0)
            igObject_Destroy(old);
    }
    it->held = held;
}
static inline void * cast0(void * o) { if (o != 0 && ((Gap::Core::igObject *)o)->isOfType(Gap::Math::igVec4ucMetaField::getClassMeta()) != 0) { return o; } return 0; }
static inline void * cast0_2(void * o) { if (o != 0 && ((Gap::Core::igObject *)o)->isOfType(Gap::Core::igUnsignedShortMetaField::getClassMeta()) != 0) { return o; } return 0; }
static inline void * cast0_3(void * o) { if (o != 0 && ((Gap::Core::igObject *)o)->isOfType(Gap::Core::igUnsignedIntMetaField::getClassMeta()) != 0) { return o; } return 0; }
static inline void * cast0_4(void * o) { if (o != 0 && ((Gap::Core::igObject *)o)->isOfType(Gap::Core::igStringMetaField::getClassMeta()) != 0) { return o; } return 0; }
static inline int *castToType(int *object) {
    if (object != 0 && ((Gap::Core::igObject *)object)->isOfType(Gap::Core::igShortMetaField::getClassMeta()) != 0) {
        return object;
    }
    return 0;
}
static inline void * cast0_5(void * o) { if (o != 0 && ((Gap::Core::igObject *)o)->isOfType(Gap::Core::igRawRefMetaField::getClassMeta()) != 0) { return o; } return 0; }
static inline void * cast0_6(void * o) { if (o != 0 && ((Gap::Core::igObject *)o)->isOfType(Gap::Core::igObjectRefMetaField::getClassMeta()) != 0) { return o; } return 0; }
static inline void * cast0_7(void * o) { if (o != 0 && ((Gap::Core::igObject *)o)->isOfType(Gap::Core::igMemoryRefMetaField::getClassMeta()) != 0) { return o; } return 0; }
static inline void * cast0_8(void * o) { if (o != 0 && ((Gap::Core::igObject *)o)->isOfType(Gap::Core::igFloatMetaField::getClassMeta()) != 0) { return o; } return 0; }
static inline void * cast0_9(void * o) { if (o != 0 && ((Gap::Core::igObject *)o)->isOfType(Gap::Core::igCharMetaField::getClassMeta()) != 0) { return o; } return 0; }
static inline void * cast0_10(void * o) { if (o != 0 && ((Gap::Core::igObject *)o)->isOfType(Gap::Core::igBoolMetaField::getClassMeta()) != 0) { return o; } return 0; }
static inline int f8_of(const S_6 *list) { return list->f8; }

#endif
