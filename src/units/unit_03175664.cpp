#include "botw/heap_manager.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_031720d8(int);

extern "C" void fn_03172144(int value) { fn_031720d8(value + 1076); }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03172178(void* storage);

extern "C" const unsigned char data_1028ae7c[];

extern "C" void* data_1046ce48;

extern "C" Disposer* data_1046ce4c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1028ae7c;
    }
};
} // namespace

extern "C" void* fn_031723a0(void* heap) {
    if (data_1046ce48 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x810, heap, 4));
        data_1046ce4c = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03172178(instance);
        }
        data_1046ce48 = instance;
    }
    return data_1046ce48;
}

extern "C" void* fn_031724b4(void* context);

extern "C" bool fn_031724f4(void* context) { return fn_031724b4(context) != 0; }

typedef int s32;

typedef unsigned int u32;

extern "C" unsigned fn_03170940(void*);

extern "C" void* fn_031724b4(void*);

extern "C" s32 fn_031725ec(void* object, u32* output) {
    if (output != 0) {
        void* entry = fn_031724b4(object);
        if (entry != 0) {
            *output = fn_03170940(entry);
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_03172914(void* p, unsigned v) { *(unsigned*)((char*)p + 1708) = v; }

namespace {
struct InferredObject {
    unsigned char unknown_0[2061];
    unsigned char value;
};
} // namespace

extern "C" void fn_0317294c(InferredObject* object) { object->value |= 0x1u; }

extern "C" void fn_031729b8(unsigned* values, unsigned value) {
    if (value < 2)
        values[436] = value;
}

extern "C" void fn_031729d8(void* p, unsigned char mask) { *((unsigned char*)p + 0) &= ~mask; }

namespace {
struct ValueThresholdGate {
    char unknown_0[12];
    float value;
};
} // namespace

extern "C" float data_1028ae1c;

extern "C" int fn_0316fe80(void*);

extern "C" unsigned fn_0317097c(const unsigned* value);

extern "C" int fn_03172ec4(int, void* object) {
    if ((object == 0) || (fn_0317097c((const unsigned*)object) == 0) ||
        (fn_0316fe80(object) == 0) ||
        (static_cast<ValueThresholdGate*>(object)->value < data_1028ae1c)) {
        return 0;
    }
    return 1;
}

extern "C" void fn_03173344(void*, void*);

extern "C" void fn_031734f8(void*, void*);

extern "C" void fn_03173598(void*, void*);

extern "C" void fn_0317383c(void*, void*);

extern "C" void fn_03173a4c(void* object, void* context) {
    if (context != 0) {
        fn_03173344(object, context);
        fn_031734f8(object, context);
        fn_03173598(object, context);
        fn_0317383c(object, context);
    }
}

extern "C" bool fn_03173ab4(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) != 0;
}

extern "C" float fn_03173b60(void* p) { return *(float*)((char*)p + 1716); }

extern "C" float fn_03173b68(void* p) { return *(float*)((char*)p + 1720); }

extern "C" float fn_03173b70(void* p) { return *(float*)((char*)p + 1724); }

extern "C" float fn_03173b78(void* p) { return *(float*)((char*)p + 1728); }

extern "C" unsigned int fn_03173c10(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 1) & 0x1u);
}

extern "C" bool fn_03173ab4(void* p, unsigned mask);

extern "C" bool fn_03174388(void* object, int value) {
    return fn_03173ab4((char*)object + 2062, 1);
}

extern "C" unsigned fn_03174394(void* p) { return *(unsigned*)((char*)p + 1704); }

extern "C" bool fn_03174500(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) == 0;
}

extern "C" unsigned fn_0317097c(const unsigned*);

namespace {
struct Owner {
    unsigned char unknown_0[0x6B0];
    s32 (*callback)();
};
} // namespace

extern "C" s32 fn_03174648(void* owner, u32* arg) {
    s32 (*callback)();
    s32 result;

    callback = ((Owner*)owner)->callback;
    result = 0;
    if (callback != 0) {
        fn_0317097c(arg);
        result = callback();
    }
    return result;
}

extern "C" void fn_0317468c(void* context);

extern "C" void fn_031747c4(void* context);

extern "C" void fn_031749ec(void* context) {
    __schedule_barrier();
    fn_0317468c(context);
    fn_031747c4(context);
}

extern "C" void fn_0317559c(void* p, unsigned v) { *(unsigned*)((char*)p + 1712) = v; }

extern "C" void fn_031743e8(int, int, int);

extern "C" void fn_031755a4(int value, int index) { fn_031743e8(value + 2062, 1, index); }

extern "C" void fn_031755b4(void* p, unsigned v) { *(unsigned*)((char*)p + 1704) = v; }
