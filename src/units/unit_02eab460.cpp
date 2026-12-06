#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/heap_manager.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02e908b8(void* p) { *((unsigned char*)p + 0) = 1; }

extern "C" void fn_02e908c4(void* p) { *((unsigned char*)p + 0) = 0; }

extern "C" void fn_02e908d0(void* object) {
    *(unsigned char*)object = 0;
    *(unsigned char*)((char*)object + 1) = 0;
}

extern "C" void fn_02e90bb8(int a0) {}

extern "C" void fn_02e90bbc(float* output, const float* input) {
    output[2] = input[0];
    output[3] = input[1];
}

extern "C" void* fn_02e90bd0(void* p) { return (char*)p + 8; }

extern "C" void fn_02e90bd8(float* output, const float* input) {
    output[4] = input[0];
    output[5] = input[1];
}

extern "C" unsigned char* fn_02e90bec(unsigned char* object) { return object + 16; }

extern "C" void fn_02e90bf4(void* p, float v) { *(float*)((char*)p + 24) = v; }

extern "C" float fn_02e90bfc(void* p) { return *(float*)((char*)p + 24); }

extern "C" void fn_02e90c04(void* p, float v) { *(float*)((char*)p + 28) = v; }

extern "C" float fn_02e90c0c(void* p) { return *(float*)((char*)p + 28); }

extern "C" void fn_02e90c14(float* output, const float* input) {
    output[8] = input[0];
    output[9] = input[1];
}

extern "C" void* fn_02e90c28(void* p) { return (char*)p + 32; }

extern "C" void fn_02e90c30(void* p, float v) { *(float*)((char*)p + 40) = v; }

extern "C" float fn_02e90c38(void* p) { return *(float*)((char*)p + 40); }

extern "C" void fn_02e90c40(void* p, float v) { *(float*)((char*)p + 44) = v; }

extern "C" float fn_02e90c48(void* p) { return *(float*)((char*)p + 44); }

extern "C" void fn_02e90c50(float* output, const float* input) {
    output[12] = input[0];
    output[13] = input[1];
}

extern "C" void* fn_02e90c64(void* p) { return (char*)p + 48; }

extern "C" unsigned fn_02e90c74(void* p) { return *(unsigned*)((char*)p + 56); }

extern "C" void* fn_02e90c7c(void* p) { return (char*)p + 80; }

extern "C" void* fn_02e90d6c(void* p) { return (char*)p + 96; }

struct Opaque_02e90d74 {
    unsigned char unknown_0[1600];
    unsigned int value;
};

extern "C" bool fn_02e90d74(const Opaque_02e90d74* object) { return object->value == 0; }

extern "C" void fn_02e91018(float* output, const float* input) {
    output[16] = input[0];
    output[17] = input[1];
}

extern "C" void fn_02e9102c(float* output, const float* input) {
    output[18] = input[0];
    output[19] = input[1];
}

extern "C" void* fn_02e91040(void* p) { return (char*)p + 72; }

extern "C" void fn_02e91094(float* output, const float* input) {
    output[32] = input[0];
    output[33] = input[1];
    output[34] = input[2];
    output[35] = input[3];
}

extern "C" void* fn_02e910b8(void* p) { return (char*)p + 128; }

extern "C" void fn_02e91100(float* output, const float* input) {
    output[28] = input[0];
    output[29] = input[1];
    output[30] = input[2];
    output[31] = input[3];
}

extern "C" void fn_02e91124(float* output, const float* input) {
    output[20] = input[0];
    output[21] = input[1];
}

extern "C" void fn_02e91160(float* output, const float* input) {
    output[22] = input[0];
    output[23] = input[1];
}

extern "C" void fn_02e912e8(void* object) {
    *(int*)((char*)object + 44) = (*(int*)((char*)object + 44)) & -30055;
}

typedef int s32;

extern "C" void fn_02e912fc(void*);

namespace {
struct VtableCallPairTarget {
    char unknown_0[0x3C];
    void* const* vtable;
};
} // namespace

extern "C" void fn_02e91314(void* object) {
    fn_02e912fc(object);
    reinterpret_cast<s32 (*)()>(static_cast<VtableCallPairTarget*>(object)->vtable[23])();
    reinterpret_cast<s32 (*)(void*)>(static_cast<VtableCallPairTarget*>(object)->vtable[27])(
        object);
}

extern "C" bool fn_02e922a0(int value, void* object) { return (*(int*)object) == 0; }

namespace {
struct InferredObject {
    unsigned char unknown_0[52];
    unsigned int value;
};
} // namespace

extern "C" bool fn_02e92bc8(const InferredObject* object) { return object->value == 255u; }

extern "C" int fn_02e92cac(int value, int index) { return index; }

extern "C" void fn_02e932a8(int);

extern "C" void fn_02e9330c(int value) { fn_02e932a8(value); }

extern "C" void fn_02e92d2c(void* context);

extern "C" void fn_02e93538(void* context);

extern "C" void fn_02e93a6c(void* context) {
    __schedule_barrier();
    fn_02e92d2c(context);
    fn_02e93538(context);
}

extern "C" bool fn_02e1d134(void* p, unsigned mask);

extern "C" bool fn_02e93f94(void* object, int value) { return fn_02e1d134((char*)object + 76, 0); }

extern "C" void fn_02e940d0(void* context);

extern "C" void fn_02e94604(void* context) {
    __schedule_barrier();
    fn_02e92d2c(context);
    fn_02e940d0(context);
}

extern "C" bool fn_02e94b2c(void* object, int value) { return fn_02e1d134((char*)object + 76, 0); }

extern "C" void fn_02e94c08(void* context);

extern "C" void fn_02e94c18(void* context) {
    __schedule_barrier();
    fn_02e92d2c(context);
    fn_02e94c08(context);
}

extern "C" void fn_02e94ff8(void* context);

extern "C" void fn_02e953f4(void* context) {
    __schedule_barrier();
    fn_02e92d2c(context);
    fn_02e94ff8(context);
}

extern "C" void fn_02e96f1c(void* context);

extern "C" void fn_02e97318(void* context) {
    __schedule_barrier();
    fn_02e92d2c(context);
    fn_02e96f1c(context);
}

extern "C" void fn_02e91254(void* object, unsigned flags);

extern "C" void fn_02e97aa8(void* object, unsigned flags) {
    teardown::destroy<fn_02e91254, 0, 0>(object, flags);
}

extern "C" void fn_02e980a0(void* object, unsigned flags) {
    teardown::destroy<fn_02e91254, 0, 0>(object, flags);
}

extern "C" void fn_02e982f4(void* object, unsigned flags) {
    teardown::destroy<fn_02e91254, 0, 0>(object, flags);
}

extern "C" void fn_02e984e4(void* object, unsigned flags) {
    teardown::destroy<fn_02e91254, 0, 0>(object, flags);
}

extern "C" void fn_02e98d1c(void* object, unsigned flags) {
    teardown::destroy<fn_02e91254, 0, 0>(object, flags);
}

extern "C" void fn_02e99820(void* object, unsigned flags) {
    teardown::destroy<fn_02e91254, 0, 0>(object, flags);
}

extern "C" void fn_02e9a1cc(void* p) { *(int*)((char*)p + 64) = -1; }

extern "C" unsigned fn_02e9a224(void* p) { return *(unsigned*)((char*)p + 204); }

extern "C" const unsigned char data_1021b0b0[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" bool fn_0378da88(void* context);

struct Opaque_02e9a384 {
    unsigned char unknown_0[60];
    const void* vtable_3c;
    unsigned char unknown_40[8];
    unsigned char handle_48[4];
};

extern "C" void fn_02e9a384(Opaque_02e9a384* self, unsigned flags) {
    if (self) {
        self->vtable_3c = data_1021b0b0;
        if (fn_0378da88(self->handle_48)) {
            fn_0378da14(self->handle_48);
        }
        fn_0378da14(self->handle_48);
        fn_02e91254(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" void fn_030bb668(void*);

extern "C" void fn_02e9a4e0(char* object) { fn_030bb668(object + 1540); }

extern "C" void fn_030bb69c(void*);

extern "C" void fn_02e9a640(char* object) { fn_030bb69c(object + 1540); }

extern "C" void fn_02e9a648(void*, int);

extern "C" void fn_02e9a748(int value) { fn_02e9a648((void*)value, 1); }

extern "C" void fn_02e9bfcc(void* object, unsigned flags) {
    teardown::destroy<fn_02e91254, 0, 0>(object, flags);
}

namespace {
typedef int (*Method)(void*, int);

struct VirtualObject {
    char unknown_0[0x3C];
    void* const* vtable;
};
} // namespace

extern "C" void fn_02e91f88(void*);

extern "C" unsigned char data_1046991c;

extern "C" void fn_02e9c020(void* object) {
    void* const* vtable;
    fn_02e91f88(object);
    if (data_1046991c != 0) {
        ((Method)(vtable = ((VirtualObject*)object)->vtable)[49])(object, 0);
    }
}

extern "C" void fn_02e9c9e0(void* object) {
    void* const* vtable;
    fn_02e91f88(object);
    if (data_1046991c != 0) {
        ((Method)(vtable = ((VirtualObject*)object)->vtable)[49])(object, 0);
    }
}

extern "C" void fn_02e9cdac(void* object, unsigned flags) {
    teardown::destroy<fn_02e91254, 0, 0>(object, flags);
}

extern "C" void fn_02e9d05c(void* object) {
    *(int*)object = -1;
    *(int*)((char*)object + 4) = 0;
}

extern "C" float data_10219540;

extern "C" float data_1021961c;

extern "C" float fn_02e9d5c0(int selector) {
    if (selector == 0) {
        return data_1021961c;
    }
    return data_10219540;
}

extern "C" unsigned fn_02e9dc30(void* p) { return *(unsigned*)((char*)p + 1964); }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02e9dd64(void* storage);

extern "C" const unsigned char data_1021b460[];

extern "C" void* data_104698f8;

extern "C" Disposer* data_104698fc;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1021b460;
    }
};
} // namespace

extern "C" void* fn_02e9ea18(void* heap) {
    if (data_104698f8 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x31fc, heap, 4));
        data_104698fc = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02e9dd64(instance);
        }
        data_104698f8 = instance;
    }
    return data_104698f8;
}

extern "C" void fn_02ea2904(void*, int);

extern "C" void fn_02ea35e4(int value) { fn_02ea2904((void*)value, 1); }

extern "C" int fn_02ea3618() { return 1; }

extern "C" void fn_02e9a1d8(void*);

extern "C" void fn_02ea3e20(void*);

extern "C" void* data_1046bdd8;

namespace {
struct Owner {
    unsigned char unknown_0[0x348];
    void* child;
};

struct Globals {
    unsigned char unknown_0[0x40818];
    s32 state;
};
} // namespace

extern "C" void fn_02ea3ea0(void* owner) {
    void* child;

    child = ((Owner*)owner)->child;
    if (child != 0) {
        fn_02e9a1d8(child);
    }
    if (((Globals*)data_1046bdd8)->state == 5) {
        fn_02ea3e20(owner);
    }
}

extern "C" bool fn_02ea3f6c(void* object) {
    return (*(unsigned short*)((char*)object + 12632)) != 0;
}

extern "C" void fn_02e908b8(void* p);

extern "C" void fn_02ea4584(void* object) { fn_02e908b8((char*)object + 12712); }

extern "C" void fn_02e908c4(void* p);

extern "C" void fn_02ea458c(void* object) { fn_02e908c4((char*)object + 12712); }

extern "C" void fn_02ea457c(void*);

extern "C" void fn_02ea4584(void*);

extern "C" void fn_02ea458c(void*);

extern "C" int fn_0307a268(void*);

extern "C" void fn_02ea4594(void* object) {
    fn_02ea457c(object);
    if (fn_0307a268(0) != 0) {
        fn_02ea4584(object);
        return;
    }
    fn_02ea458c(object);
}

struct Opaque_02ea48dc {
    unsigned char unknown_0[1600];
    unsigned int value;
};

extern "C" bool fn_02ea48dc(const Opaque_02ea48dc* object) { return object->value == 1u; }

extern "C" void fn_02ea48f0(int a0) {}

extern "C" void fn_02ea52ec(void*);

extern "C" void fn_02ea5350(void*);

extern "C" void fn_02ea53b4(void*);

extern "C" void fn_02ea5418(void*);

extern "C" void fn_02ea5484(void*);

extern "C" void fn_02ea54e8(void*);

extern "C" void fn_02ea554c(void*);

extern "C" void fn_02ea55b0(void*);

extern "C" void fn_02ea55c4(void*);

extern "C" void fn_02ea55d8(void*);

extern "C" void fn_02ea55ec(void*);

extern "C" void fn_02ea5650(void*);

extern "C" void fn_02ea56b4(void*);

extern "C" void fn_02ea5718(void*);

extern "C" void fn_02ea577c(void*);

extern "C" void fn_02ea57e0(void*);

extern "C" void fn_02ea5844(void*);

extern "C" void fn_02ea58a8(void* object) {
    fn_02ea52ec(object);
    fn_02ea5350(object);
    fn_02ea53b4(object);
    fn_02ea5418(object);
    fn_02ea5484(object);
    fn_02ea54e8(object);
    fn_02ea554c(object);
    fn_02ea55b0(object);
    fn_02ea55c4(object);
    fn_02ea55d8(object);
    fn_02ea55ec(object);
    fn_02ea5650(object);
    fn_02ea56b4(object);
    fn_02ea5718(object);
    fn_02ea577c(object);
    fn_02ea57e0(object);
    fn_02ea5844(object);
}

extern "C" void fn_02ea6a84(void* p, unsigned v) { *(unsigned*)((char*)p + 212) = v; }

extern "C" unsigned char fn_02ea7c48(void* p) { return *((unsigned char*)p + 216); }

extern "C" void fn_02ea7c50(void* p) { *(int*)((char*)p + 212) = -1; }

extern "C" void fn_02ea7cf8(void* p, const void* q) {
    *(unsigned*)((char*)p + 1252) = *(const unsigned*)((const char*)q + 0);
}

extern "C" unsigned fn_02ea8bbc(void* p) { return *(unsigned*)((char*)p + 1132); }

extern "C" void fn_02ea8dc0(void* p, unsigned v) { *(unsigned*)((char*)p + 1600) = v; }

extern "C" void* fn_02ea9074(void* p) { return (char*)p + 1608; }

extern "C" unsigned fn_02ea910c(void* p) { return *(unsigned*)((char*)p + 1604); }

extern "C" void fn_02e90f3c(int value, int result);

extern "C" void fn_02ea9170(int value, int index) { fn_02e90f3c(value + 1608, index); }

extern "C" int fn_02ea93b4(unsigned value);

extern "C" float fn_02ea6a4c(int index);

extern "C" float fn_02ea93ec(unsigned value) { return fn_02ea6a4c(fn_02ea93b4(value)); }

extern "C" int fn_02ea941c(int value) { return value % 120; }

extern "C" int fn_02ea9444(int value) { return value / 120; }

extern "C" unsigned fn_02ea94c4(void* p) { return *(unsigned*)((char*)p + 12580); }

extern "C" void fn_02ea94cc(void* p, unsigned v) { *(unsigned*)((char*)p + 12580) = v; }

extern "C" void* fn_02ea94d4(void* p) { return (char*)p + 12588; }

extern "C" unsigned char fn_02ea96c4(void* p) { return *((unsigned char*)p + 12708); }

extern "C" void fn_02ea98c0(void* object) { *(unsigned short*)((char*)object + 12632) = 0; }

extern "C" void fn_02ea98cc(void* p) { *(int*)((char*)p + 12584) = 0; }

typedef unsigned char u8;

extern "C" int fn_02e193a4(void*);

extern "C" int fn_02ea7c20(void*);

extern "C" u8 data_1046991e;

extern "C" s32 fn_02ea99fc(void* object) {
    s32 result;

    if ((s32)data_1046991e != 0) {
        return 1;
    }
    result = 0;
    if (fn_02e193a4(0) == 0) {
        result = (fn_02ea7c20(object) ^ 2) == 0;
    }
    return result;
}

extern "C" unsigned char fn_02ea9ad0(void* p) { return *((unsigned char*)p + 12624); }

extern "C" int fn_03060e78(void*, void*);

extern "C" int fn_02ea9ad8(char* object, void* other) { return fn_03060e78(object + 12600, other); }

struct Opaque_02ea9b5c {
    unsigned char unknown_0[12636];
    unsigned int value;
};

extern "C" unsigned int fn_02ea9b5c(const Opaque_02ea9b5c* object) {
    return (static_cast<unsigned int>(object->value) & 0x1u);
}

extern "C" void fn_02ea9be0(void* p) { *(int*)((char*)p + 12636) = 0; }

extern "C" int fn_02ea9bec(int value) {
    if (value == 0)
        return 2;
    if (value == 1)
        return 3;
    return value == 2 ? 1 : -1;
}

extern "C" void fn_02ea9d8c(void* object) { fn_02e908b8((char*)object + 12720); }

extern "C" void fn_02ea9d94(void* object) { fn_02e908c4((char*)object + 12720); }

extern "C" void fn_02ea9dac(int);

extern "C" void fn_02ea9dfc(int value) { fn_02ea9dac(value); }

extern "C" void* fn_02ea9e00(void* p) { return (char*)p + 12640; }

extern "C" void fn_02eaa090(void* context);

extern "C" void fn_02ea9e68(void* context);

extern "C" void fn_02eaa108(void* context) {
    __schedule_barrier();
    fn_02eaa090(context);
    fn_02ea9e68(context);
}

extern "C" void fn_02eaa154(void* p, unsigned char v) { *((unsigned char*)p + 12668) = v; }

extern "C" unsigned char fn_02eaa15c(void* p) { return *((unsigned char*)p + 12668); }

extern "C" void fn_02ea9ecc(int);

extern "C" void fn_02eaa164(int value) { fn_02ea9ecc(value); }

extern "C" void* fn_02eaa168(void* p) { return (char*)p + 12648; }

extern "C" void fn_02e90c14(float* output, const float* input);

extern "C" void fn_02eaa170(float* output, const float* input) { fn_02e90c14(output + 402, input); }

extern "C" void* fn_02eaa178(void* p) { return (char*)p + 12656; }

extern "C" void fn_02eaa180(float* output, const float* input) {
    output[3164] = input[0];
    output[3165] = input[1];
}

extern "C" void fn_02eaa1a8(void* p, unsigned v) { *(unsigned*)((char*)p + 12672) = v; }

extern "C" void fn_02eaa200(int a0) {}

extern "C" unsigned fn_02eaa29c(void* p) { return *(unsigned*)((char*)p + 12700); }

extern "C" unsigned fn_02eaa2a4(void* p) { return *(unsigned*)((char*)p + 12704); }

extern "C" unsigned char fn_02eaa56c(void* p) { return *((unsigned char*)p + 21); }

extern "C" bool fn_02eaa580(void* object) { return (*(int*)((char*)object + 12736)) != -1; }

extern "C" unsigned fn_02eaa594(void* p) { return *(unsigned*)((char*)p + 12736); }

extern "C" void fn_02eaa59c(void* p, unsigned v) { *(unsigned*)((char*)p + 12736) = v; }

extern "C" void fn_02eaa5b8(void* p, unsigned v) { *(unsigned*)((char*)p + 12740) = v; }

extern "C" unsigned fn_02eaa5c0(void* p) { return *(unsigned*)((char*)p + 12744); }

extern "C" void fn_02eaa5c8(void* p, unsigned v) { *(unsigned*)((char*)p + 12744) = v; }

extern "C" void fn_02eaa5fc(void* object, int value, int index) {
    *(int*)((char*)object + 12748) = value;
    *(int*)((char*)object + 12752) = index;
}

extern "C" unsigned fn_02eaa608(void* p) { return *(unsigned*)((char*)p + 12756); }

extern "C" void fn_02eaa610(void* p, unsigned v) { *(unsigned*)((char*)p + 12756) = v; }

extern "C" unsigned fn_02eaa618(void* p) { return *(unsigned*)((char*)p + 12760); }

extern "C" unsigned fn_02eaa620(void* p) { return *(unsigned*)((char*)p + 12764); }

extern "C" unsigned fn_02eaa628(void* p) { return *(unsigned*)((char*)p + 12768); }

extern "C" unsigned char fn_02eaa630(void* p) { return *((unsigned char*)p + 12772); }

extern "C" void fn_02eaa638(void* p, unsigned char v) { *((unsigned char*)p + 12772) = v; }

extern "C" unsigned char fn_02eaa640(void* p) { return *((unsigned char*)p + 12773); }

extern "C" void fn_02eaa648(int a0) {}

typedef float f32;

extern "C" void fn_0383a31c(void*, int, float);

extern "C" f32 data_1021952c;

extern "C" f32 data_10219bec;

extern "C" void* data_1047c6e0;

extern "C" void fn_02eaad34(void* unused) {
    fn_0383a31c(data_1047c6e0, 0x1A, data_10219bec);
    fn_0383a31c(data_1047c6e0, 0x1B, data_1021952c);
}

extern "C" const float data_10219538;

extern "C" void fn_02eab064(void* p) {
    *(float*)((char*)p + 56) = data_10219538;
    *((unsigned char*)p + 21) = 0;
}

extern "C" unsigned char fn_02eab0a8(void* p) { return *((unsigned char*)p + 20); }

extern "C" void fn_02eab0b0(void* p, unsigned char v) { *((unsigned char*)p + 20) = v; }

extern "C" unsigned char fn_02eab16c(void* p) { return *((unsigned char*)p + 23); }

extern "C" unsigned char fn_02eab1e8(void* p) { return *((unsigned char*)p + 64); }

extern "C" void fn_02eab328(void* p, unsigned char v) { *((unsigned char*)p + 64) = v; }

extern "C" int fn_02eab33c(char* object, void* other) { return fn_03060e78(object + 68, other); }

extern "C" void fn_02eab344(void* object, int value) {
    *(int*)((char*)object + 96) = value;
    *(int*)((char*)object + 100) = 0;
}

extern "C" void fn_02eab354(void* object) {
    *(int*)((char*)object + 96) = 1;
    *(int*)((char*)object + 100) = 0;
}

extern "C" void fn_02eab368(void* object, int value) {
    *(int*)((char*)object + 104) = value << 1;
    *(int*)((char*)object + 100) = 0;
}

extern "C" bool fn_02eab38c(void* p) {
    return *(unsigned*)((char*)p + 100) == *(unsigned*)((char*)p + 104);
}

extern "C" unsigned char fn_02eab3a4(void* p) { return *((unsigned char*)p + 112); }

extern "C" void fn_02eab3ac(void* p) { *((unsigned char*)p + 112) = 0; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02eac004(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" void fn_02eac1f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02eac208(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02eac38c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02eac3a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02eac3b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02eac3c8(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_02eac49c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_02eac658(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_02eac72c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02eac740(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_02eac814(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_02eac8e8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104865f0, data_10491824, data_10218f54, Token,
                            data_104865ec, data_10491820, data_10218f44, Token, data_104865e8,
                            data_10491854, data_10218dbc);

extern "C" bool fn_02eac9c4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_02eacf1c(void* p) { return 2; }

extern "C" int fn_02ead3f8(void* p) { return 5; }

extern "C" int fn_02ead478(void* p) { return 4; }
