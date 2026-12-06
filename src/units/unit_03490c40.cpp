#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_038d574c(void* object, unsigned flags);

extern "C" void fn_034852c8(void* object, unsigned flags) {
    teardown::destroy<fn_038d574c, 0, 0>(object, flags);
}

extern "C" unsigned char fn_03485a48(void* p) { return *((unsigned char*)p + 124); }

struct FlagWordOwner {
    char unknown_0[0x50];
    unsigned int flags;
};

extern "C" bool fn_03485c18(const void* object) {
    unsigned int flags = static_cast<const FlagWordOwner*>(object)->flags;
    unsigned int bit = flags & 8;
    return bit != 0;
}

extern "C" unsigned fn_03485c84(void* p) { return *(unsigned*)((char*)p + 128); }

namespace {
struct InferredObject {
    unsigned char unknown_0[84];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_03486c10(const void* raw) {
    const InferredObject* object = static_cast<const InferredObject*>(raw);
    return (static_cast<unsigned int>(object->value) & 0x1u);
}

extern "C" unsigned int fn_03486c1c(const void* raw) {
    const InferredObject* object = static_cast<const InferredObject*>(raw);
    return ((static_cast<unsigned int>(object->value) >> 1) & 0x1u);
}

extern "C" unsigned int fn_03486e00(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 5) & 0x1u);
}

extern "C" char* fn_034870f8(void* context);

extern "C" unsigned fn_0348782c(void* context) {
    return *reinterpret_cast<unsigned*>(fn_034870f8(context) + 28);
}

extern "C" void fn_03487920(void* p) { *(int*)((char*)p + 88) = -1; }

extern "C" void fn_0348799c(void* p) { *(int*)((char*)p + 88) = 0; }

extern "C" unsigned fn_03488464(void* p) { return *(unsigned*)((char*)p + 128); }

namespace {
struct Vtable {
    unsigned char unknown_0[0xC4];
    void (*callback)();
};

struct VtableCallbackTarget {
    unsigned char unknown_0[0xC];
    Vtable* vtable;
};
} // namespace

extern "C" unsigned int fn_03488464(void*);

extern "C" void fn_0348846c(void* self) {
    VtableCallbackTarget* object = reinterpret_cast<VtableCallbackTarget*>(fn_03488464(self));
    object->vtable->callback();
}

extern "C" void fn_0348957c(void*, void*);

extern "C" void fn_0348961c(void*, void*);

extern "C" void fn_034896c4(void* object, void* first, void* second) {
    fn_0348957c(object, first);
    fn_0348961c(object, second);
}

extern "C" const float data_102c9b28;

extern "C" float fn_0348c6b8(void* p) { return data_102c9b28; }

struct Body;

struct BodyOwner {
    unsigned char unknown_00[80];
    unsigned flags;
};

extern "C" const float data_102c9b28;

extern "C" Body* fn_0348cbf8(const BodyOwner* owner);

extern "C" float fn_034a0680(const Body* body);

extern "C" float fn_0348cc80(const BodyOwner* owner) {
    bool uses_default = owner->flags & 1;
    if (uses_default)
        return data_102c9b28;
    return fn_034a0680(fn_0348cbf8(owner));
}

extern "C" float fn_034a07dc(const Body* body);

extern "C" float fn_0348cd20(const BodyOwner* owner) {
    bool uses_default = owner->flags & 1;
    if (uses_default)
        return data_102c9b28;
    return fn_034a07dc(fn_0348cbf8(owner));
}

extern "C" float fn_034a1344(const Body* body);

extern "C" float fn_0348cebc(const BodyOwner* owner) {
    bool uses_default = owner->flags & 1;
    if (uses_default)
        return data_102c9b28;
    return fn_034a1344(fn_0348cbf8(owner));
}

extern "C" float fn_034a14d8(const Body* body);

extern "C" float fn_0348cf5c(const BodyOwner* owner) {
    bool uses_default = owner->flags & 1;
    if (uses_default)
        return data_102c9b28;
    return fn_034a14d8(fn_0348cbf8(owner));
}

struct BodyOwner;

extern "C" Body* fn_0348cbf8(const BodyOwner*);

extern "C" const float data_102c9b24;

namespace {
struct OwnerView {
    char unknown_0[0x50];
    int flags;
    char unknown_54[0x2C];
    int value_80;
};
struct BodyView {
    char unknown_0[0x84];
    float value;
};
} // namespace

extern "C" float fn_0348e4e4(struct BodyOwner* self) {
    const OwnerView* owner = (const OwnerView*)self;
    char flag = owner->flags & 1;
    if ((unsigned char)(flag ^ 1) != 0 && owner->value_80 != 0) {
        return ((BodyView*)fn_0348cbf8(self))->value;
    }
    return data_102c9b24;
}

extern "C" void fn_030bb69c(void*);

extern "C" void fn_0348e6e8(void* object) { fn_030bb69c((char*)object + 20); }

extern "C" float fn_034909d4(float x, float y) { return y; }

extern "C" void fn_03490aac(void* p, unsigned v) { *(unsigned*)((char*)p + 88) = v; }

extern "C" unsigned data_10485e94;

extern "C" RuntimeTag data_10486bf8;

extern "C" const RuntimeVTable data_102c9aec;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102c9aec; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10486bf8;
    if (data_10485e94 == 0) {
        data_10485e94 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03490c50(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_03490c8c() {}

extern "C" bool fn_03490c90(void* p) { return false; }

struct Opaque_03490e00 {
    unsigned char unknown_0[140];
    unsigned int value;
};

extern "C" unsigned int fn_03490e00(const Opaque_03490e00* object) { return object->value + 4u; }

extern "C" void fn_034aae98(int);

extern "C" void fn_03490e78(void* object) { fn_034aae98(*(int*)((char*)object + 140)); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487348, data_10487344, data_102c9cf4, Token,
                            data_10486598, data_10486cb0, data_102c9ce4, Token, data_10485e94,
                            data_10486bf8, data_102c9cd4);

extern "C" bool fn_03490f98(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_034ababc(int);

extern "C" void fn_03491170(void* object) { fn_034ababc(*(int*)((char*)object + 140)); }

extern "C" float fn_034acad8(void* p);

extern "C" float fn_03491480(void* object) { return fn_034acad8(*(char**)((char*)object + 140)); }

extern "C" void fn_034ac844(int);

extern "C" void fn_034914f4(void* object) { fn_034ac844(*(int*)((char*)object + 140)); }

extern "C" float fn_034af4f4(void* p);

extern "C" float fn_03491ac8(void* object) { return fn_034af4f4(*(char**)((char*)object + 140)); }

extern "C" void fn_034af4fc(int);

extern "C" void fn_03491ad0(void* object) { fn_034af4fc(*(int*)((char*)object + 140)); }

extern "C" void fn_034af258(int);

extern "C" void fn_03491b48(void* object) { fn_034af258(*(int*)((char*)object + 140)); }

extern "C" void fn_034afb88(int);

extern "C" void fn_03491e60(void* object) { fn_034afb88(*(int*)((char*)object + 140)); }

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03485a50(void*, void*);

extern "C" s32 data_102ca24c;

namespace {
struct Layout {
    char unknown_0[0x10];
    s32* vtable;
};
} // namespace

extern "C" void fn_03492048(void* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_102ca24c;
        fn_03485a50(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" float fn_034921a4(void* p) { return *(float*)((char*)p + 144); }

extern "C" void fn_0349bd2c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0349db8c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_0349dba0(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

extern "C" void fn_0349dcc0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0349ddb4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0349dea8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0349df30(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0349e05c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0349e130(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0349e208(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0349e284(void* p) { return true; }

extern "C" bool fn_0349e2b4(void* p) { return true; }

extern "C" bool fn_0349e2bc(void* p) { return true; }

extern "C" void fn_0349e5f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034b2654(int);

extern "C" void fn_0349e994(void* object) { fn_034b2654(*(int*)((char*)object + 140)); }

extern "C" void fn_034b21a0(int);

extern "C" void fn_0349e9c8(void* object) { fn_034b21a0(*(int*)((char*)object + 140)); }

extern "C" void fn_034b28c8(int);

extern "C" void fn_0349e9dc(void* object) { fn_034b28c8(*(int*)((char*)object + 140)); }

extern "C" void fn_0349ec08(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_03485d78(void* object);

extern "C" void fn_0349ec2c(void* object, int) { fn_03485d78(*(char**)object); }

extern "C" bool fn_0349ec34(char* self, unsigned mask) {
    return (*(unsigned*)(*(char**)(self + 0) + 84) & mask) != 0;
}

extern "C" unsigned fn_0349eccc(void* p);

extern "C" unsigned fn_0349f364(void* p) { return *(unsigned*)((char*)p + 72); }

extern "C" BufferedSafeString* fn_034a28e8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034a29bc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const float data_102cb090;

extern "C" void fn_034a2a48(char* self) {
    *(float*)(self + 16) = data_102cb090;
    *(float*)(self + 20) = data_102cb090;
    *(float*)(self + 24) = data_102cb090;
    *(float*)(self + 32) = data_102cb090;
    *(float*)(self + 36) = data_102cb090;
    *(float*)(self + 40) = data_102cb090;
}

extern "C" unsigned fn_034a3ffc(void* p) { return *(unsigned*)((char*)p + 84); }

extern "C" float fn_034a4f98(void* p) { return *(float*)((char*)p + 136); }

extern "C" const float data_102cb33c;

extern "C" void fn_034a5150(char* self) {
    *(float*)(self + 16) = data_102cb33c;
    *(float*)(self + 20) = data_102cb33c;
    *(float*)(self + 24) = data_102cb33c;
    *(float*)(self + 28) = data_102cb33c;
    *(float*)(self + 32) = data_102cb33c;
    *(float*)(self + 36) = data_102cb33c;
}

extern "C" bool fn_034a674c(void* p, void* q) {
    return *(unsigned*)((char*)q + 28) == *(unsigned*)((char*)p + 0);
}

extern "C" unsigned* fn_034a6764(unsigned* context, unsigned value1) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = value1;
    }
    return context;
}

extern "C" bool fn_034a67a8(void* p, void* q) {
    return *(unsigned*)((char*)q + 0) == *(unsigned*)((char*)p + 0);
}

extern "C" void fn_034a8c78(int);

extern "C" void fn_034a6bdc(int value) { fn_034a8c78(value + 36); }

extern "C" void fn_034a6e04(void*, void*, int);

extern "C" void fn_037fed84(void*, int, void*, void*, void*);

extern "C" void fn_037fef40(void*, int, int, int, int);

extern "C" char* data_1047c3d8;

extern "C" void fn_034a6f24(void* object, s32 handle) {
    fn_037fed84(data_1047c3d8, handle, 0, 0, 0);
    fn_034a6e04(object, (void*)handle, 0);
    fn_034a6e04(object, (void*)handle, 1);
    fn_037fef40(data_1047c3d8, handle, 0, 0, 0);
}
