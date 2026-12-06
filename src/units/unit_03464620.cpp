#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_03453f70(void* object, unsigned flags);

extern "C" void fn_03454b20(void* object, unsigned flags) {
    teardown::destroy<fn_03453f70, 0, 0>(object, flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03454b74(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" void* fn_03456f8c(void* p) { return (char*)p + 76; }

extern "C" void* fn_03456f94(void* p) { return (char*)p + 100; }

typedef int s32;

extern "C" void fn_030bc67c(void*);

extern "C" void fn_037fed84(void*, int, void*, void*, void*);

extern "C" char* data_1047c3d8;

extern "C" void fn_034584e8(s32 base, s32 enabled) {
    if (enabled != 0) {
        fn_037fed84(data_1047c3d8, 0, 0, 0, 0);
    }
    fn_030bc67c((void*)(base + 0x70));
}

extern "C" unsigned* fn_0345879c(unsigned* const* values) { return values ? values[23] : 0; }

namespace {
struct InferredObject {
    unsigned char unknown_0[38];
    unsigned short value;
};
} // namespace

extern "C" unsigned int fn_03458964(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 1) & 0x1u);
}

struct Opaque_03458ca8 {
    unsigned char unknown_0[38];
    unsigned short value;
};

extern "C" unsigned int fn_03458ca8(const Opaque_03458ca8* object) {
    return (static_cast<unsigned int>(object->value) & 0x1u);
}

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" void fn_034588ec(void*);

namespace {
struct LockedFlagsCallTarget {
    char unknown_0[0x26];
    unsigned short flags;
    char block_28[1];
};
} // namespace

extern "C" void fn_03458e10(void* object) {
    fn_030bb668(static_cast<LockedFlagsCallTarget*>(object)->block_28);
    unsigned int flags = static_cast<LockedFlagsCallTarget*>(object)->flags;
    if ((flags >> 1) & 1) {
        fn_034588ec(object);
    }
    fn_030bb69c(static_cast<LockedFlagsCallTarget*>(object)->block_28);
}

extern "C" int fn_0345963c() { return *(int*)(*(char**)(data_1047c3d8 + 268) + 92); }

extern "C" unsigned fn_03459650(void* p) { return *(unsigned*)((char*)p + 44); }

extern "C" unsigned data_1048686c;

extern "C" RuntimeTag data_10486f40;

extern "C" const RuntimeVTable data_102c83fc;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102c83fc; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10486f40;
    if (data_1048686c == 0) {
        data_1048686c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_034596fc(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" unsigned fn_034596bc(void* context);

extern "C" unsigned fn_0345a018(void* context) { return fn_034596bc(context) + 256u; }

extern "C" void fn_03459400(void* object, unsigned flags);

extern "C" void fn_0345a1c8(void* object, unsigned flags) {
    teardown::destroy<fn_03459400, 0, 0>(object, flags);
}

extern "C" void fn_0345abf8(__vec2x32float__* output, const __vec2x32float__* first,
                            const __vec2x32float__* second) {
    for (int i = 0; i < 8; ++i)
        output[i + 4] = first[i];
    for (int i = 0; i < 8; ++i)
        output[i + 12] = second[i];
}

extern "C" unsigned fn_0345b030(void* context) { return fn_034596bc(context) + 368u; }

extern "C" void fn_0345b2dc(void* object, unsigned flags) {
    teardown::destroy<fn_03459400, 0, 0>(object, flags);
}

extern "C" void fn_0345b4d0(void* object, float x) { *(float*)(*(char**)object + 36) = x; }

extern "C" unsigned fn_0345b500() { return 28; }

extern "C" int data_102c85f8;

extern "C" void fn_0345b508(void* self) {
    void* object = self;
    if (object != 0 || (object = fn_0308e578(0xCU)) != 0) {
        *(int*)((char*)object + 0) = 0;
        *(int*)((char*)object + 4) = 0;
        *(int**)((char*)object + 8) = &data_102c85f8;
    }
}

extern "C" unsigned fn_0345c098(void* context) { return fn_034596bc(context) + 336u; }

extern "C" void fn_0345c20c(void* object, unsigned flags) {
    teardown::destroy<fn_03459400, 0, 0>(object, flags);
}

extern "C" unsigned fn_0345cb30(void* context) { return fn_034596bc(context) + 368u; }

extern "C" void fn_0345cc60(void* object, unsigned flags) {
    teardown::destroy<fn_03459400, 0, 0>(object, flags);
}

extern "C" unsigned fn_0345d5c0(void* context) { return fn_034596bc(context) + 368u; }

extern "C" void fn_0345d7c8(void* object, unsigned flags) {
    teardown::destroy<fn_03459400, 0, 0>(object, flags);
}

extern "C" void* fn_034619f0(void*, const void*);

extern "C" unsigned char data_102c8768[];

extern "C" void* fn_0345dee0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_034619f0(storage, arg);
    *(const void**)((char*)storage + 12) = data_102c8768;
    return storage;
}

extern "C" void fn_0345e40c(void* object, float x) {
    *(float*)(*(char**)((char*)object + 124) + 216) = x;
}

extern "C" void fn_0345e418(void* object, float x) {
    *(float*)(*(char**)((char*)object + 124) + 240) = x;
}

extern "C" void fn_0345e448(void* object, unsigned flags) {
    teardown::destroy<fn_03459400, 0, 0>(object, flags);
}

extern "C" void fn_03461a4c(void* object, unsigned flags);

extern "C" void fn_0345e93c(void* object, unsigned flags) {
    teardown::destroy<fn_03461a4c, 0, 0>(object, flags);
}

extern "C" void fn_0345f530(void* object, float x) {
    *(float*)(*(char**)((char*)object + 124) + 164) = x;
}

extern "C" void fn_0345f53c(void* object, unsigned flags) {
    teardown::destroy<fn_03459400, 0, 0>(object, flags);
}

extern "C" unsigned char data_102c8928[];

extern "C" void* fn_0345fd30(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_034619f0(storage, arg);
    *(const void**)((char*)storage + 12) = data_102c8928;
    return storage;
}

extern "C" void fn_03460420(void* object, float x) {
    *(float*)(*(char**)((char*)object + 124) + 112) = x;
}

extern "C" void fn_0346042c(void* object, float x) {
    *(float*)(*(char**)((char*)object + 124) + 116) = x;
}

extern "C" void fn_03460444(void* object, unsigned flags) {
    teardown::destroy<fn_03459400, 0, 0>(object, flags);
}

extern "C" void fn_034606c8(void* object, unsigned flags) {
    teardown::destroy<fn_03461a4c, 0, 0>(object, flags);
}

extern "C" unsigned fn_03461174(void* context) { return fn_034596bc(context) + 336u; }

extern "C" void fn_03461198(void* object, unsigned flags) {
    teardown::destroy<fn_03459400, 0, 0>(object, flags);
}

extern "C" void fn_034616b4(void* object, unsigned flags) {
    teardown::destroy<fn_03459400, 0, 0>(object, flags);
}

extern "C" void fn_03461984(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03461a4c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_102c8aec[];

extern "C" void* fn_03462124(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_034619f0(storage, arg);
    *(const void**)((char*)storage + 12) = data_102c8aec;
    return storage;
}

extern "C" void fn_03462660(void* object, float x) {
    *(float*)(*(char**)((char*)object + 124) + 196) = x;
}

extern "C" void fn_0346268c(void* object, unsigned flags) {
    teardown::destroy<fn_03459400, 0, 0>(object, flags);
}

extern "C" void fn_03462a78(void* object, unsigned flags) {
    teardown::destroy<fn_03461a4c, 0, 0>(object, flags);
}

extern "C" void* fn_0308e5a0(unsigned size, void* heap, int alignment);

extern "C" void* fn_03462b48(void*);

extern "C" void fn_03462bcc(void*, int, void*);

extern "C" void* fn_03462cec(int id, void* heap) {
    void* object = fn_0308e5a0(0x3CU, heap, 4);

    if (object != 0) {
        object = fn_03462b48(object);
    }
    fn_03462bcc(object, id, heap);
    return object;
}

extern "C" float data_102c8b54;

extern "C" void fn_03462d78(void* object) { *(float*)((char*)object + 44) = data_102c8b54; }

extern "C" unsigned data_10554ed0;

extern "C" float data_10554ed4;

extern "C" float data_10554ed8;

extern "C" unsigned data_10554edc;

extern "C" const float data_102c8bc8;

extern "C" const float data_102c8bcc;

extern "C" void fn_03464620() {
    data_10554ed0 = 0;
    data_10554ed4 = data_102c8bc8;
    data_10554ed8 = data_102c8bcc;
    data_10554edc = 0x8004efu;
}
