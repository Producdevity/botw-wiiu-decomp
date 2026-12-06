#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/paired_subtract.h"
#include "botw/runtime_tag_query.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_034aa0f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct InferredInner {
    unsigned char unknown_0[4];
    float value;
};

struct InferredObject {
    unsigned char unknown_0[140];
    InferredInner* inner;
};
} // namespace

extern "C" float fn_034aa798(const InferredObject* object) { return object->inner->value; }

extern "C" void fn_034b3350(int);

extern "C" void fn_034aa81c(void* object) { fn_034b3350(*(int*)((char*)object + 140)); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048659c, data_10487208, data_102cb608, Token,
                            data_10486598, data_10486cb0, data_102cb5f8, Token, data_10485e94,
                            data_10486bf8, data_102cb5e8);

extern "C" bool fn_034aa930(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_102cb6c8;

namespace {
struct ValueTablePair {
    s32 value;
    s32* table;
};
} // namespace

extern "C" void fn_034aae34(void* storage, s32 value) {
    ValueTablePair* object = static_cast<ValueTablePair*>(storage);

    if (object != 0 || (object = static_cast<ValueTablePair*>(fn_0308e578(8U)), object != 0)) {
        object->value = value;
        object->table = &data_102cb6c8;
    }
}

extern "C" void fn_034aae84(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" float fn_034ab5c4(void* p) {
    return *(float*)((char*)p + 4) * *(float*)((char*)p + 8) * *(float*)((char*)p + 12);
}

extern "C" int fn_034abab4(void* p) { return 2; }

extern "C" float fn_034ac0f0(void* p) {
    return *(float*)((char*)p + 4) * *(float*)((char*)p + 8) * *(float*)((char*)p + 12);
}

extern "C" unsigned fn_034ac180(void* p) { return *(unsigned*)((char*)p + 44); }

extern "C" int fn_034ac83c(void* p) { return 7; }

extern "C" float fn_034acad8(void* p) { return *(float*)((char*)p + 32); }

typedef float f32;

namespace {
struct Source {
    char unknown_0[4];
    f32 first_x, first_y, first_z;
    char unknown_10[4];
    f32 second_x, second_y, second_z;
};

struct Vec3 {
    f32 x, y, z;
};
} // namespace

extern "C" void fn_034acae0(void* object, void* first, void* second) {
    const Source* source = reinterpret_cast<const Source*>(object);
    if (first != 0) {
        Vec3* out = reinterpret_cast<Vec3*>(first);
        out->x = source->first_x;
        out->y = source->first_y;
        out->z = source->first_z;
    }
    if (second != 0) {
        Vec3* out = reinterpret_cast<Vec3*>(second);
        out->x = source->second_x;
        out->y = source->second_y;
        out->z = source->second_z;
    }
}

extern "C" unsigned fn_034ace4c(void* p) { return *(unsigned*)((char*)p + 48); }

extern "C" bool fn_034ad198(void* p) { return true; }

extern "C" unsigned fn_034ae000(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" int fn_034ae16c(void* p) { return 5; }

extern "C" float fn_034af4f4(void* p) { return *(float*)((char*)p + 32); }

extern "C" unsigned fn_034af838(void* p) { return *(unsigned*)((char*)p + 48); }

extern "C" int fn_034afb80(void* p) { return 3; }

extern "C" unsigned fn_034b0128(void* p) { return *(unsigned*)((char*)p + 20); }

extern "C" void* fn_034b02f4(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

typedef __vec2x32float__ FloatPair;

extern "C" FloatPair __PS_MULS0(FloatPair, FloatPair) __attribute__((const));

extern "C" void fn_034b03fc(FloatPair* output, const FloatPair* left, const FloatPair* right) {
    const FloatPair right_0 = right[0];
    const FloatPair left_0 = left[0];
    const FloatPair left_1 = left[1];
    const FloatPair product_2 = __PS_MULS0(left_1, right_0);
    output[0] = __PS_MULS0(left_0, right_0);
    output[1] = product_2;
}

extern "C" int fn_034b11b4(void* p) { return 8; }

extern "C" float fn_034b28c0(void* p) { return *(float*)((char*)p + 88); }

extern "C" int fn_034b3348(void* p) { return 4; }

extern "C" bool fn_034b3d70(void* p) { return false; }

extern "C" void fn_034b3d78(void* object) {
    *(unsigned char*)((char*)object + 12) = 0;
    *(int*)((char*)object + 8) = 0;
}

extern "C" void fn_034b3d78(void*);

extern "C" void fn_034b3d88(int value) { fn_034b3d78((void*)value); }

extern "C" unsigned char fn_034b4760(void* p) { return *((unsigned char*)p + 12); }

extern "C" void fn_034b4930(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_1048657c;

extern "C" RuntimeTag data_104896f0;

extern "C" const RuntimeVTable data_102cbdbc;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102cbdbc; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104896f0;
    if (data_1048657c == 0) {
        data_1048657c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_034b5314(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_034b551c(void* object) {
    *(int*)(*(char**)object + 44) = *(int*)((char*)object + 32);
}

extern "C" void fn_034b5b14(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

struct ListLink {
    ListLink* next;
    ListLink* previous;
};

extern "C" void fn_0308e7e8(ListLink* predecessor, ListLink* link);

namespace {

struct OwnerView {
    unsigned char unknown_0[12];
    ListLink sentinel;
    unsigned count;
    unsigned linkOffset;
};

typedef char OwnerViewSize[sizeof(OwnerView) == 28 ? 1 : -1];

} // namespace

extern "C" void fn_034b6550(void* context, void* object) {
    OwnerView* owner = static_cast<OwnerView*>(context);
    __schedule_barrier();
    unsigned char* storage = static_cast<unsigned char*>(object);
    ListLink* link = reinterpret_cast<ListLink*>(storage + owner->linkOffset);
    fn_0308e7e8(&owner->sentinel, link);
    ++owner->count;
}

extern "C" unsigned fn_034b69b4(void*, unsigned char* object) {
    for (;;) {
        volatile unsigned* value = reinterpret_cast<volatile unsigned*>(object + 8);
        unsigned old = __LWARX(value, 0);
        __DCBST(value, 0);
        if (__STWCX(value, 0, old + 1))
            return old;
    }
}

extern "C" void fn_034b8b64(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_034b8bd8(void* p) { return true; }

extern "C" void fn_034b8c08(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034b8d64(void* object) { *(int*)object = -2147483648; }

extern "C" void* fn_0308e5a0(unsigned size, void* heap, int alignment);

extern "C" void* fn_034ba450(void*, int, int);

extern "C" void fn_034d7e78(void*, void*);

extern "C" void* fn_034ba4d4(int id, void* heap) {
    void* object = fn_0308e5a0(0x70U, heap, 4);

    if (object != 0) {
        object = fn_034ba450(object, id, 32);
    }
    fn_034d7e78(object, heap);
    return object;
}

extern "C" void fn_034bc648(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03449d44(void*);

namespace {
struct Owner {
    char unknown_0[0x50];
    void* resource;
    s32 flag;
};
} // namespace

extern "C" void fn_034bd40c(void* object) {
    Owner* owner = (Owner*)object;
    void* resource;

    resource = owner->resource;
    if (resource != 0) {
        fn_03449d44(resource);
        owner->resource = 0;
    }
    if ((s32)owner->flag != 0) {
        owner->flag = 0;
    }
}

extern "C" void fn_034be0c8(void*);

extern "C" void fn_034bd660(void*);

extern "C" void fn_034bf6ac(void*);

extern "C" void fn_034bd40c(void* arg0);

extern "C" void fn_034bd774(void*);

extern "C" void fn_034bd8bc(void*);

extern "C" void fn_034bdafc(void*);

extern "C" void fn_034bde54(void*);

extern "C" void fn_034bf948(void*);

extern "C" void fn_034bf9d4(void*);

extern "C" void fn_034bfabc(void* self) {
    fn_034be0c8(self);
    fn_034bd660(self);
    fn_034bf6ac(self);
    fn_034bd40c(self);
    fn_034bd774(self);
    fn_034bd8bc(self);
    fn_034bdafc(self);
    fn_034bde54(self);
    fn_034bf948(self);
    fn_034bf9d4(self);
}

extern "C" void fn_034bfb30(void*);

extern "C" void fn_034bfb4c(void* object) {
    *(int*)((char*)object + 16) = (*(int*)((char*)object + 16)) | 2;
    fn_034bfb30(object);
}

extern "C" void fn_034c3ffc(char* self, float* value) {
    char* target = *(char**)(self + 136);
    if (!target)
        return;
    *(float*)(target + 28) = value[0];
    *(float*)(target + 32) = value[1];
    *(float*)(target + 36) = value[2];
}

extern "C" void* fn_034c4058(void* p) { return (char*)p + 144; }

extern "C" void fn_034c434c(char* self, float* value) {
    char* target = *(char**)(self + 124);
    if (!target)
        return;
    *(float*)(target + 64) = value[0];
    *(float*)(target + 68) = value[1];
    *(float*)(target + 72) = value[2];
}

extern "C" int fn_034928d8(void*, void*, void*);

extern "C" void fn_034c6c70(void*, void*, void*, void*);

extern "C" void fn_034c4970(void* object, void* first, void* second) {
    fn_034c6c70(object, (void*)(fn_034928d8(first, second, 0)), second, 0);
}

extern "C" void fn_034c5074(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034c5088(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034c5260(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034c5274(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_034c528c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_034c5360(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034c5448(void*) {}

extern "C" BufferedSafeString* fn_034c5d8c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_034c5e60(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034c5f34(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
